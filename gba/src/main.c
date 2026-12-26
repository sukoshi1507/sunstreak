// SUNSTREAK for Game Boy Advance: game rules, scenery, HUD and menus.
#include "engine.h"
#include "../build/data.h"
#define SEGL 4
#define CARZ FX(4.95)
#define VMAX FX(80)
#define STEERF FX(9.6)
enum { K_A = 1, K_B = 2, K_SEL = 4, K_START = 8, K_R = 16, K_L = 32, K_U = 64, K_D = 128, K_RS = 256, K_LS = 512 };
enum { TITLE, READY, RACE, OVER, GOAL, CREDITS_, ENTRY, PAUSE };
static u32 keys, hit; static u32 rs = 0x1234567;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static int rr(int a, int b) { return a + (int)(((unsigned long long)rnd() * (u32)(b - a)) >> 32); }
static int si(int a) { return SIN[a & 255]; } static int co(int a) { return SIN[(a + 64) & 255]; }
// ---------------------------------------------------------------- state
typedef struct { int z, x, v, wait, hit, tx, w, id; s8 lane; u8 type, col, passed; } Car;
typedef struct { int z, x, y, vx, vz; short t; s16 spr; u8 kind, i, flip, hide, hit, r, live; } Actor;
typedef struct { int x, y, vx, vy, g; s16 t, life; u8 f, live; } Part;
static Car car[16]; static int ncar; static Actor act[28]; static Part part[24];
static struct { int pos, x, v, st, gear, rpm, crash, spin, h, vh, vy, air, slope, shift, cv, cx, ph; u8 gas, brake, off, skid; } P;
static struct { int state, back, t, time, score, combo, nearT, stage, section, shake, flash, evI, demo, hor, head, banner, menu, sel, page, tA, hurry, goalT, left, fire, meteor, frame, msgT, msgKind, msgV, tal, ini[3], inp, dimmed, fly, bannerWait, stN, stC, stP, stS, stT, rep, autoOn, cd; } G;
volatile int g_busy, g_auto, g_warp = -1, g_state, g_time, g_sec, g_v, g_crash, g_score, g_load, g_pos, g_objs, g_tiles; // read and poked by the test harness
static u8 gone[NSEG / 8 + 4] EWRAM; static u16 zlut[1712] EWRAM;
// ---------------------------------------------------------------- save
typedef struct { u32 magic; u8 reached, mus, sfx, pad; struct { char n[4]; u32 s; u32 st; } hs[5]; } Save; static Save sv;
extern const char save_id[]; static void saveIO(int w) { volatile u8 *m = (u8 *)0x0E000000; u8 *p = (u8 *)&sv; for (u32 i = 0; i < sizeof sv; i++) if (w) m[i] = p[i]; else p[i] = m[i]; }
static void loadSave(void) { *(volatile char *)save_id; saveIO(0); if (sv.magic != 0x53554E31 || sv.reached > 7) { static const struct { char n[4]; u32 s, st; } d[5] = { { "ACE", 5000000, 8 }, { "SHI", 3500000, 6 }, { "BA!", 2200000, 4 }, { "DOG", 1200000, 3 }, { "CAR", 500000, 1 } }; sv.magic = 0x53554E31; sv.reached = 0; sv.mus = 8; sv.sfx = 9; for (int i = 0; i < 5; i++) { for (int k = 0; k < 4; k++) sv.hs[i].n[k] = d[i].n[k]; sv.hs[i].s = d[i].s; sv.hs[i].st = d[i].st; } saveIO(1); } }
// ---------------------------------------------------------------- sound
static int curSong = -1; static void song(int i) { if (i == curSong) return; curSong = i; chan[0].d = 0; chan[0].n = MUS[i].n; chan[0].ipos = 0; chan[0].vol = 64; chan[0].loop = 1; chan[0].d = MUS[i].d; }
static void vols(void) { masterMus = sv.mus * 6; masterSfx = sv.sfx * 7; }
static void play(int c, const Snd *s, int step, int vol, int wait) { chan[c].d = 0; chan[c].n = s->n; chan[c].pos = 0; chan[c].step = step; chan[c].vol = vol; chan[c].loop = 0; chan[c].wait = wait; chan[c].d = s->d; }
static int voxBusy; static void sfx(int i) { if (G.demo && G.state != TITLE && G.state != ENTRY) return; int prio = i == SFX_scrape || i == SFX_tick || i == SFX_skid; if (prio && chan[2].d) return; play(2, &SFX[i], 4096, 46, 0); }
static int vq = -1, vqT; static void voice(int i, int wait) { if (wait) { vq = i; vqT = wait; return; } play(3, &VOX[i], 2487, 64, 0); voxBusy = 60; }
static void engine(int on) { Chan *c = &chan[1]; if (!on) { c->d = 0; return; } c->n = 2048; c->loop = 1; c->vol = P.gas ? 17 : 11; c->step = 1700 + (P.rpm * 5 >> 2) + (P.v >> 9); if (!c->d) { c->pos = 0; c->d = engineWav; } if (P.off) c->step += (rnd() & 511); }
// ---------------------------------------------------------------- sprites: frames are streamed to video memory as they are used
static int nobj, ntile, npal; static u16 palKey[16]; static struct { u16 f, t; } used_[64]; static int nused;
// The OAM stream reuses glyphs and particle frames many times per picture.
// A bucket points to an exact-match chain, never to a tile from a prior frame.
// One-based links leave zero as the empty bucket. No change to DMA ordering.
static union { u32 word[32]; u8 head[128]; } lookup;
static u8 links[64];
static u8 recentBank[256] EWRAM;
static void sprBegin(void) {
  nobj = ntile = npal = nused = 0;
  for (int i=0;i<32;i++) lookup.word[i]=0;
}
static void sprEnd(void) { for (int i = nobj; i < 128; i++) oamBuf[i * 4] = 0x200; g_objs = nobj; g_tiles = ntile; }
static int IWRAM_CODE palBank(int p) { int old=recentBank[p&255];
  if(old<npal && palKey[old]==p)return old;
  for (int i=0;i<npal;i++) if (palKey[i]==p) return i;
   if (npal >= 16) return -1; recentBank[p&255]=npal;palKey[npal] = p; u32 *d = (u32 *)(objPal + npal * 16); const u32 *s = (const u32 *)(sprPals + p * 16); for (int i = 0; i < 8; i++) d[i] = s[i]; return npal++; }
static int IWRAM_CODE emit(int f, int x, int y, int bank, int flip, int prio, int mode) {
  const Frame *F = &sprFrames[f]; if (!F->nt || y > 235 || y < -130 || x < -200 || x > 440) return 0; int t = -1; unsigned bucket=(f^(f>>7))&127;
  for(int j=lookup.head[bucket];j;j=links[j-1]){
    if(used_[j-1].f==f){t=used_[j-1].t;break;}
  }
  if (t < 0) { if (ntile + F->nt > 512 || njobs >= 60 || nobj + F->np > 128) return 0; t = ntile; ntile += F->nt; jobs[njobs].s = sprTiles + F->tile * 8; jobs[njobs].d = (void *)(VRAM + 0x10000 + (((front ^ 1) * 512 + t) << 5)); jobs[njobs++].n = F->nt * 8; if (nused < 64) { links[nused]=lookup.head[bucket];lookup.head[bucket]=nused+1;
    used_[nused].f=f;used_[nused++].t=t; } } else if (nobj + F->np > 128) return 0;
  const Piece *p = &sprPieces[F->piece]; int base = (front ^ 1) * 512 + t; for (int i = 0; i < F->np; i++, p++) { int w = (p->a >> 4 & 15) * 8, h = (p->a & 15) * 8, X = flip ? x - p->x - w : x + p->x, Y = y + p->y; if (X <= -w || X >= 240 || Y <= -h || Y >= 160) continue; u16 *o = oamBuf + nobj++ * 4; o[0] = (Y & 255) | (p->a & 0xC000) | mode << 10; o[1] = (X & 511) | (flip ? 0x1000 : 0) | (p->a & 0x3000) << 2; o[2] = (base + p->t) | prio << 10 | bank << 12; } return 1;
}
static int IWRAM_CODE put(int s, int f, int x, int y, int flip, int prio) { int b = palBank(sprs[s].pal); return b < 0 ? 0 : emit(sprs[s].first + f, x, y, b, flip, prio, 0); }
static void putShadow(int x, int y, int w) { static const u8 W[7] = { 6, 10, 16, 24, 34, 46, 66 }; int k = 0; while (k < 6 && W[k + 1] <= w) k++; int b = palBank(sprs[U_SHADOW].pal); if (b >= 0) emit(sprs[U_SHADOW].first + k, x, y, b, 0, 1, 1); }
static inline __attribute__((always_inline, target("arm"))) int frameFor(const Spr *S, int w) { int lo = 0, hi = S->n - 1; const Frame *F = sprFrames + S->first; while (lo < hi) { int m = (lo + hi + 1) >> 1; if (F[m].w <= w) lo = m; else hi = m - 1; } return lo; }
static int IWRAM_CODE world(int s, int pal, int X, int Y, int sc, int flip, int prio) { const Spr *S = &sprs[s]; int w = (S->wm * (sc >> 4)) >> 16; if (w < 2) return 0; int b = palBank(pal); if (b < 0) { return 0; } return emit(S->first + frameFor(S, w), X, Y, b, flip, prio, 0); }
// ---------------------------------------------------------------- text
static int glyph(char c) { if (c >= 'a' && c <= 'z') c -= 32; return c == '|' ? 59 : c < 32 || c > 'Z' ? 0 : c - 32; }
static int textW(const char *s) { int w = 0; while (*s) w += fontw[glyph(*s++)]; return w; }
static void text(const char *s, int x, int y, int font, int al) { if (al) x -= al == 1 ? textW(s) >> 1 : textW(s); for (; *s; s++) { int g = glyph(*s); if (g) put(font, g, x, y, 0, 0); x += fontw[g]; } }
static char nb[16]; static char *num(int v, int pad) { char *p = nb + 15; *p = 0; do { *--p = '0' + v % 10; v /= 10; pad--; } while (v || pad > 0); return p; }
static void bigNum(int v, int x, int y, int s, int right) { char *q = num(v, 1); int n = 0; for (char *p = q; *p; p++) n++; int adv = s == U_BIGNUM ? 30 : 13; if (right) x -= (n - 1) * adv; for (; *q; q++, x += adv) put(s, *q - '0', x, y, 0, 0); }
// ---------------------------------------------------------------- track helpers
static inline int segAt(int z) { return clampi(z >> 14, 0, NSEG - 1); }
static inline int secOf(int s) { return s < START ? 0 : clampi((s - START) / SEC_LEN, 0, 23); }
static int curSec, curSt; // section and stage at the car
static inline int curveAt(int s) { return curveT[s > NSEG ? NSEG : s] << 2; } // Q12
static inline int hillAt(int s) { return hillT[s > NSEG ? NSEG : s] << 5; }
static int half; static int pushF(int v, int s) { int k = mul(v, FX(1 / 80.)); return mul(mul(mul(curveAt(s), k), k), FX(1.45)); }
#define isTun(s) (corr[s] && wallArt[corr[s] - 1].tun)
// ---------------------------------------------------------------- particles
static void puff(int x, int y, int vx, int vy, int g, int life, int f) { for (int i = 0; i < 24; i++) if (!part[i].live) { Part *p = &part[i]; p->live = 1; p->x = x << 8; p->y = y << 8; p->vx = vx; p->vy = vy; p->g = g; p->t = 0; p->life = life; p->f = f; return; } }
static void sparks(int x, int y, int n) { while (n--) puff(x, y, rr(-500, 500), rr(-640, -80), 28, rr(12, 30), rr(4, 7)); }
static void smoke(int x, int y) { puff(x, y, rr(-90, 90), rr(-150, -30), 0, rr(20, 40), 0); }
static void updParts(void) { for (int i = 0; i < 24; i++) { Part *p = &part[i]; if (!p->live) continue; if (++p->t > p->life) { p->live = 0; continue; } p->vy += p->g; p->x += p->vx; p->y += p->vy; } }
static void drawParts(void) { for (int i = 0; i < 24; i++) { Part *p = &part[i]; if (!p->live) continue; int f = p->f; if (f == 0) f = p->t * 4 / (p->life + 1); put(U_FX, f, p->x >> 8, p->y >> 8, 0, 0); } }
// ---------------------------------------------------------------- traffic
#include "tour.h"
static void spawn(int d) { int z = P.pos + d, s = segAt(z); if (ncar >= 14 || s > TOTAL - 40) return; for (int i = 0; i < ncar; i++) if (absi(car[i].z - z) < FX(16)) return; const Stage *S = &STG[secOf(s) / 3]; Car *c = &car[ncar++]; c->id=++serial; int ty = S->ty[rr(0, S->nty)]; c->z = z; c->lane = rr(-1, 2); c->x = c->lane * mul(S->half, FX(.64)); c->type = ty; c->v = (ty == TY_truck || ty == TY_bus ? FX(29) : rr(FX(33), FX(46))) + G.section * FX(.28); c->col = rr(0, 4) * 2 + (curSt & 1); c->w = sprs[typeSpr[ty * 4]].r << 4; c->wait = rr(60, 300); c->hit = c->tx = c->passed = 0; }
static void crash(void) { if (P.crash || G.demo) return; P.crash = 1; P.cv = P.v; P.cx = P.x; G.shake = 48; G.combo = 0; G.stC++; sfx(SFX_crash); sparks(120, 130, 14); G.fly = rr(40, 70); }
static void updTraffic(void) {
  int want = STG[curSt].traf * (13 + (G.section % 3) * 2) >> 4; if (ncar < want && rr(0, 100) < 6) spawn(rr(FX(250), FX(330)));
  for (int i = 1; i < ncar; i++) { Car t = car[i]; int j = i; while (j && car[j - 1].z > t.z) { car[j] = car[j - 1]; j--; } car[j] = t; }
  for (int i = ncar - 1; i >= 0; i--) { Car *c = &car[i]; int hf = STG[secOf(segAt(c->z)) / 3].half; c->z += DTM(c->v); int seen = 1 << (c->lane + 1), last = 1; for (int k = i + 1; k < ncar && car[k].z < c->z + FX(26); k++) { if (car[k].z - c->z < FX(20)) { seen |= 1 << (car[k].lane + 1); last = 0; } if (absi(car[k].x - c->x) < FX(2.4) && car[k].v < c->v && car[k].z - c->z < FX(16)) { c->v -= FX(14 / 60.); if (c->v < car[k].v) c->v = car[k].v; } } for (int k = i - 1; k >= 0 && car[k].z > c->z - FX(20); k--) seen |= 1 << (car[k].lane + 1); if (last && seen == 7 && c->v < FX(60)) c->v += FX(22 / 60.);
    if (--c->wait < 0) { c->wait = rr(150, 420) - G.section * 4; int nl = clampi(c->lane + (rnd() & 1 ? 1 : -1), -1, 1), rel = c->z - P.pos, ok = nl != c->lane && (rel > FX(58) || rel < -FX(4)) && rr(0, 100) < 30 + G.section * 2; for (int k = 0; ok && k < ncar; k++) if (k != i && car[k].lane == nl && absi(car[k].z - c->z) < FX(22)) ok = 0; if (ok) c->lane = nl; }
    c->x += clampi(c->lane * mul(hf, FX(.64)) - c->x, -FX(2.6 / 60), FX(2.6 / 60)); if (c->hit > 0) { c->hit--; c->x += DTM(c->tx); }
    int rel = c->z - P.pos - CARZ; if (rel < -FX(20) || rel > FX(420)) { *c = car[--ncar]; if (i < ncar) { Car t = car[i]; for (int j = i; j < ncar - 1; j++) car[j] = car[j + 1]; car[ncar - 1] = t; } continue; }
    if (!c->passed && rel < -FX(1) && !G.demo && !P.crash) { c->passed = 1; G.stP++; int gap = absi(c->x - P.x) - c->w - FX(1); if (gap < FX(.55) && P.v > FX(45)) { G.combo = G.nearT > 0 ? (G.combo < 9 ? G.combo + 1 : 9) : 1; G.nearT = 240; G.score += 1000 * G.combo; G.stN++; G.msgT = 60; G.msgKind = 1; G.msgV = G.combo; sfx(SFX_near); if (G.combo == 3) voice(VOX_nice, 0); } else G.score += 200; }
    if (!P.crash && !P.spin && rel < FX(2.9) && rel > -FX(2.8) && absi(c->x - P.x) < c->w + FX(.86) && P.h < FX(.9)) { if(tour.on){cancelBoost();slideCancel();} int sd = sgn(P.x - c->x);
      if (rel > FX(.4)) { int dv = P.v - c->v; if (dv > 0) { P.v = mul(c->v, FX(.72)); if (P.v < FX(10)) P.v = FX(10); c->v += mul(dv, FX(.3)); if (c->v > FX(66)) c->v = FX(66); P.x += sd * FX(.4); c->hit = 24; c->tx = -sd * FX(2.2); G.shake = 24; G.combo = 0; sfx(SFX_bump); sparks(120 + (P.x * 9 >> 12), 132, 8); if (dv > FX(34)) { P.spin = 1; sfx(SFX_skid); } } }
      else { P.x += sd * FX(.12); P.v = mul(P.v, FX(.997)); c->hit = 21; c->tx = -sd * FX(2.4); if (c->v > FX(18)) c->v -= FX(.2); if (G.frame % 5 == 0) { sparks(120 + (P.x * 9 >> 12) - sd * 30, 138, 2); sfx(SFX_scrape); } } } }
}
// ---------------------------------------------------------------- set pieces
static Actor *A(int kind, int spr, int i, int z, int x, int y, int vx, int vz) { for (int k = 0; k < 28; k++) if (!act[k].live) { Actor *a = &act[k]; a->live = 1; a->kind = kind; a->spr = spr; a->i = i; a->z = z; a->x = x; a->y = y; a->vx = vx; a->vz = vz; a->t = 0; a->flip = a->hide = a->hit = a->r = 0; return a; } static Actor dummy; return &dummy; }
enum { A_NONE, A_DOLPHIN, A_DUCK, A_BALLOON, A_TUMBLE, A_COW, A_UFO, A_PENGUIN, A_YETI, A_DRONE, A_PTERO, A_TREX, A_METEOR, A_FISH, A_WHALE, A_JELLY, A_SCOW };
static void event(int k, int z) { int i; switch (k) {
  case EV_dolphins: for (i = 0; i < 6; i++) A(A_DOLPHIN, P_dolphin, i, z + i * FX(16), -FX(22) - (i * 3 % 9) * FX(1), 0, 0, FX(34)); break; case EV_duck: A(A_DUCK, P_duck, 0, z + FX(60), -FX(40), 0, 0, FX(12)); break;
  case EV_plane: A(0, P_ptero, 0, P.pos - FX(10), -FX(12), FX(11), 0, FX(125)); break; case EV_balloons: case EV_koiballoon: for (i = 0; i < 6; i++) A(A_BALLOON, P_balloon, i, z + i * FX(60) - FX(150), (i & 1 ? 1 : -1) * (FX(22) + i * FX(7)), FX(8) + (i * 3 % 14) * FX(.8), 0, 0); break;
  case EV_tumble: for (i = 0; i < 7; i++) A(A_TUMBLE, P_tumble, i, z + i * FX(34) - FX(150), -FX(26) - i * FX(5), 0, FX(7.5), 0)->hit = 1; break;
  case EV_abduct: for (i = 0; i < 3; i++) { static const int d[3] = { 0, FX(130), FX(240) }, x[3] = { -FX(13), FX(15), -FX(18) }; int q = z + d[i] - FX(170); A(A_UFO, P_ufo, i, q - FX(.5), x[i], 0, 0, 0); A(A_COW, P_cow, i, q, x[i], 0, 0, 0); A(0, P_beam, i, q + FX(.5), x[i], 0, 0, 0); } break;
  case EV_penguins: for (i = 0; i < 8; i++) A(A_PENGUIN, P_penguin, i, z + i * FX(5) - FX(150), FX(24) + i * FX(2.6), 0, 0, 0)->hit = 1; break; case EV_yetirun: A(A_YETI, P_yeti, 0, P.pos + FX(3), FX(10.5), 0, 0, FX(86)); break;
  case EV_drones: for (i = 0; i < 6; i++) A(A_DRONE, P_drone, i, z + i * FX(26) - FX(150), 0, FX(6) + (i % 3) * FX(1), 0, FX(40)); break; case EV_fireworks: G.fire = 840; break;
  case EV_ptero: for (i = 0; i < 4; i++) A(A_PTERO, P_ptero, i, P.pos - i * FX(12), (i * 2 - 3) * FX(4), FX(8) + (i & 1) * FX(3), 0, FX(108) + i * FX(4)); break; case EV_dinocross: for (i = 0; i < 2; i++) A(A_TREX, P_trex, i, z + i * FX(110) - FX(130), i ? -FX(34) : FX(34), 0, 0, 0)->flip = i; break;
  case EV_meteors: G.meteor = 540; break; case EV_fish: for (i = 0; i < 9; i++) A(A_FISH, P_school, i, z + i * FX(22) - FX(150), (i & 1 ? 1 : -1) * (FX(9) + i * FX(2)), FX(1.5) + (i % 3) * FX(2), 0, FX(26)); break; case EV_spacewhale: case EV_whale: A(A_WHALE, P_whale, 0, z - FX(130), FX(42), FX(9), -FX(7), FX(38)); break;
  case EV_jellies: for (i = 0; i < 10; i++) A(A_JELLY, P_jelly, i, z + i * FX(20) - FX(150), ((i * 7) % 5 - 2) * FX(8) + (i & 1 ? FX(9) : -FX(9)), FX(3), 0, 0); break; case EV_cows: for (i = 0; i < 6; i++) A(A_SCOW, P_spacecow, i, z + i * FX(32) - FX(150), (i & 1 ? 1 : -1) * (FX(10) + i * FX(2)), FX(3), 0, 0); break; case EV_sats: for (i = 0; i < 5; i++) A(0, P_satellite, i, z + i * FX(54) - FX(150), (i & 1 ? 1 : -1) * (FX(12) + i * FX(2)), FX(6) + i * FX(1), 0, FX(8)); break; } }
static void updActors(void) {
  while (G.evI < NEV && (int)EVS[G.evI].seg < (P.pos >> 14) + 107) { event(EVS[G.evI].k, EVS[G.evI].seg << 14); G.evI++; }
  for (int k = 0; k < 28; k++) { Actor *a = &act[k]; if (!a->live) continue; int t = ++a->t, i = a->i, d = a->z - P.pos, c; switch (a->kind) {
      case A_DOLPHIN: c = (t * 3 / 4 * 4 / 3 + i * 14) % 96; a->hide = c > 60; a->y = mul(si(c * 128 / 60), FX(5)) - FX(.8); break; case A_DUCK: a->y = si(t * 81 >> 6) >> 1; break; case A_TUMBLE: a->y = mul(absi(si(t * 3 + i * 40)), FX(1.3)); break; case A_COW: a->y = (t * FX(1.6 / 60)) % FX(8); a->flip = t / 20 & 1; break; case A_UFO: a->y = FX(8.4) + mul(si(t * 2), FX(.3)); break;
      case A_PENGUIN: if (d < FX(150)) { a->vx = -FX(6.5); a->y = mul(absi(si(t * 6 + i * 30)), FX(.3)); } break; case A_YETI: a->vz = P.v + (t < 240 ? FX(9) : -FX(10)); if (a->vz < FX(20)) a->vz = FX(20); a->y = mul(absi(si(t * 6)), FX(.9)); a->flip = t >> 4 & 1; break; case A_DRONE: a->x = mul(si(t + i * 81), FX(6.5)); break; case A_PTERO: a->y += si(t * 4 + i * 40) >> 7; break;
      case A_TREX: if (d < FX(200)) { a->vx = i ? FX(10) : -FX(10); a->y = mul(absi(si(t * 5)), FX(.5)); if (t % 25 == 0 && d < FX(150)) { if (G.shake < 12) G.shake = 12; sfx(SFX_stomp); } if (!a->r) { a->r = 1; sfx(SFX_roar); } } break;
      case A_METEOR: if (a->y > 0) { a->y -= FX(44 / 60.); if (a->y <= 0) { a->y = 0; if (G.shake < 15) G.shake = 15; sfx(SFX_boom); } } break; case A_FISH: a->x += si(t * 2 + i * 40) >> 7; break; case A_WHALE: a->y = FX(9.5) + mul(si(t * 51 >> 6), FX(1.2)); if (!a->r) { a->r = 1; sfx(SFX_whale); } break; case A_JELLY: a->y = FX(3) + (i % 3) * FX(2) + mul(si((t * 72 >> 6) + i * 40), FX(1.2)); break; case A_SCOW: a->y = FX(3) + mul(si((t * 43 >> 6) + i * 40), FX(1.6)); a->flip = (t / 100 + i) & 1; break; }
    a->z += DTM(a->vz); a->x += DTM(a->vx); if (d < -FX(60) || d > FX(560) || (d < 0 && a->vz < P.v / 2 && t > 60)) { a->live = 0; continue; }
    if (a->hit && !P.crash && absi(d - CARZ) < FX(1.6) && absi(a->x - P.x) < FX(1.5) && P.h < FX(1)) { a->live = 0; sparks(120 + (P.x * 9 >> 12), 125, 10); P.v = mul(P.v, FX(.9)); sfx(a->kind == A_PENGUIN ? SFX_squeak : SFX_smash); } }
  if (G.fire > 0) { G.fire--; if (rr(0, 100) < 4) { int x = rr(20, 220), y = rr(12, 50); sfx(SFX_firework); for (int i = 0; i < 12; i++) puff(x, y, co(i * 21) >> 4, si(i * 21) >> 4, 3, rr(34, 60), 4 + i % 9); } }
  if (G.meteor > 0) { G.meteor--; if (rr(0, 100) < 6) A(A_METEOR, P_lavarock, 0, P.pos + rr(FX(90), FX(230)), (rnd() & 1 ? 1 : -1) * rr(FX(10), FX(30)), FX(40), 0, 0); }
}
// ---------------------------------------------------------------- the car
typedef struct { int ax; u8 g, b; } Ctl;
static void gate(int i) { if (G.demo) return; int left = G.time / 60; if (i >= 24) { G.state = GOAL; G.t = G.goalT = 0; G.left = left; voice(VOX_goal, 0); song(9); G.flash = 60; sv.reached = 7; saveIO(1); return; }
  G.section = i; G.time += TIMES[i] * 60; G.score += left * 2000 + 20000; G.flash = 30; G.hurry = 0; sfx(SFX_check); voice(VOX_check, 0); voice(VOX_extend, 50); G.msgT = 144; G.msgKind = 2; G.msgV = TIMES[i]; int st = i / 3; if (st != G.stage) { G.stage = st; if (st > sv.reached) { sv.reached = st; saveIO(1); } G.bannerWait = 150; song(st); } }
static void updCar(const Ctl *c) {
  int seg = segAt(P.pos + CARZ); half = STG[curSt].half;
  if (P.crash) { P.crash++; int k = P.crash > 90 ? 90 : P.crash; P.v = mul(P.cv, FX(.62)) * (90 - k) / 90; P.pos += DTM(P.v); P.x -= mul(P.cx, FX(.015)); if (P.crash < 90) { if (!(G.frame & 3)) smoke(rr(85, 155), 150); if (P.crash % 20 == 0) { sfx(SFX_bump); G.shake = 24; } } if (P.crash > 186) { P.crash = 0; P.v = 0; P.x = mul(clampi(P.x, -FX(2.5), FX(2.5)), FX(.3)); P.h = P.vh = 0; for (int i = 0; i < ncar; i++) if (car[i].z < P.pos + FX(40)) { car[i] = car[--ncar]; i--; } } return; }
  if (P.spin) { P.spin++; P.v = mul(P.v, FX(.985)); if (G.frame % 3 == 0) smoke(rr(85, 155), 152); if (P.spin > 60) P.spin = 0; }
  int vk = mul(P.v, FX(1 / 80.)); P.gas = c->g && !P.spin; P.brake = c->b; static const int g[6] = { 0, FX(.2), FX(.4), FX(.6), FX(.8), FX(1.02) }; int gr = P.gear; while (gr < 5 && vk > g[gr]) gr++; while (gr > 1 && vk < g[gr - 1] - FX(.05)) gr--; if (gr != P.gear) { if (gr > P.gear) { sfx(SFX_shift); P.shift = 7; } P.gear = gr; } if (P.shift) P.shift--;
  int rt = (vk - g[P.gear - 1]) * 5; P.rpm += (mul(clampi(FX(.32) + mul(rt, FX(.66)), 0, 4096), P.gas ? 4096 : FX(.86)) - P.rpm) * 3 >> 4;
  P.off = absi(P.x) > half + FX(.6) && P.h <= 0; int p = POW125[clampi(vk >> 6, 0, 64)];
  if (P.gas && !P.shift) P.v += DTM(mul(FX(15), 4096 - p) + FX(.7) - P.slope * 7); else if (!P.gas) P.v -= FX(7.5 / 60); if (P.brake) P.v -= tour.on&&slide.charge?FX(19./60):FX(40./60); if (P.off && P.v > FX(26)) P.v -= DTM(FX(30) + mul(P.v - FX(26), FX(.7))); P.v = tour.on ? boostSpeed(P.v) : clampi(P.v, 0, VMAX);
  P.st += clampi(clampi(c->ax, -4096, 4096) - P.st, -FX(.125), FX(.125)); int steer=tour.on&&G.state==RACE?slideDrive(P.st):P.st; int f = pushF(P.v, seg), grip = clampi(P.v / 22, 0, 4096); P.x += DTM(mul(mul(steer, STEERF), P.h > 0 ? grip >> 1 : grip) - f);
  int co_ = corr[seg], wl = 0; if (co_) { const Wall *w = &wallArt[co_ - 1]; wl = P.x < 0 ? w->l : w->r; } int lim = half + FX(1.45); if (absi(P.x) > lim) { int s = sgn(P.x); P.x = s * lim; if (wl && P.v > FX(20)) { P.v -= FX(26 / 60.); if (!(G.frame & 3)) { sparks(120 + s * 60, 140, 3); sfx(SFX_scrape); } if (G.shake < 7) G.shake = 7; } }
  P.skid = P.h <= 0 && ((P.v > FX(40) && absi(f) > FX(4.4) && absi(P.st) > FX(.6)) || (P.brake && P.v > FX(25))); int hx = 120 + (P.x * 9 >> 12); if (P.skid) { if (G.frame % 5 == 0) { smoke(hx - 28, 152); smoke(hx + 28, 152); sfx(SFX_skid); } if (!P.brake) P.v -= FX(2.2 / 60); } if (P.off && P.v > FX(8) && !(G.frame & 3)) smoke(hx + rr(-30, 30), 152);
  int sl = (hillAt(seg + 1) - hillAt(seg)) >> 2, vy = mul(sl, P.v), dv = (vy - P.vy) * 60; P.slope += (sl - P.slope) * 5 >> 5; if (P.h <= 0) { if (dv < -FX(46) && P.v > FX(50)) { P.vh = DTM(mul(-(dv + FX(46)), FX(2.4))) + FX(.6); if (P.vh > FX(5)) P.vh = FX(5); P.h = 40; } } else { P.vh -= DTM(FX(24) + mul(dv < 0 ? dv : 0, FX(.32))); P.h += DTM(P.vh); if (P.h > FX(1.7)) { P.h = FX(1.7); if (P.vh > 0) P.vh = 0; } P.air++; if (P.h <= 0) { if (P.air > 13) { sfx(SFX_land); G.shake = 15; sparks(100, 152, 3); sparks(140, 152, 3); if (P.air > 30 && !G.demo) { G.score += 1500; G.msgT = 60; G.msgKind = 3; } } P.h = P.vh = P.air = 0; } } P.vy = vy;
  int z0 = P.pos + CARZ; P.pos += DTM(P.v); G.head += mul(curveAt(seg), P.v) >> 5; P.ph += P.v >> 9;
  for (int s = segAt(z0) + 1; s <= segAt(P.pos + CARZ); s++) { if (!P.crash) for (int i = pidx[s]; i < pidx[s + 1]; i++) { const Spr *S = &sprs[plist[i * 2] & 0x7fff]; if (!(S->fl & 1) || S->fl & 4 || (gone[s >> 3] >> (s & 7) & 1)) continue; int x = plist[i * 2 + 1] << 4; if (absi(x - P.x) < (S->r << 4) + FX(.85) && P.h < FX(1.2)) { if(tour.on){cancelBoost();slideCancel();} if (S->fl & 2) { gone[s >> 3] |= 1 << (s & 7); sparks(120 + (P.x * 9 >> 12), 128, 12); P.v = mul(P.v, FX(.86)); G.shake = 15; sfx(SFX_smash); if (!G.demo) { G.score += 500; G.stS++; } } else if (P.v > FX(30)) { crash(); break; } else { if (P.v > FX(5)) P.v = FX(5); P.x -= sgn(x) * FX(.4); } } }
    if (!tour.on && s > START && (s - START) % SEC_LEN == 0) gate((s - START) / SEC_LEN); }
  if (!G.demo && G.state == RACE) { G.score += P.v >> 13; if (P.v > G.stT) G.stT = P.v; }
}
static Ctl botC; static Ctl IWRAM_CODE bot(void) { if (G.frame % 3) return botC; int seg = segAt(P.pos + CARZ), best = 0, bs = 0x7fffffff, f = pushF(P.v, seg), ahead = curveAt(segAt(P.pos + FX(90))), sg = ahead > 0 ? 1 : ahead < 0 ? -1 : 0; for (int i = -6; i <= 6; i++) { int x = i * (half - FX(1.1)) / 6, c = mul(absi(x - P.x), FX(.55)) + (absi(x) >> 3) - sg * (x >> 3); for (int k = 0; k < ncar; k++) { Car *q = &car[k]; int d = q->z - P.pos - CARZ; if (d < -FX(4) || d > FX(130)) continue; int rv = P.v - q->v; if (rv > -FX(3)) { if (rv < FX(4)) rv = FX(4); int tt = d < 0 ? 0 : (int)idiv_(d << 4, rv >> 8); if (tt < FX(3)) { int gp = absi(q->x - x); if (d > FX(40)) { int g2 = absi(q->lane * mul(half, FX(.64)) - x); if (g2 < gp) gp = g2; } gp -= q->w + FX(.92); if (gp < FX(.25)) c += gp < 0 ? 16 * (FX(3.2) - tt) : FX(2); } } if (d > -FX(5) && d < FX(4.5) && ((q->x > P.x) != (q->x > x))) c += FX(60); } if (c < bs) { bs = c; best = x; } }
  int mx = 0; for (int k = 2; k < 22; k += 2) { int c = absi(curveAt(seg + k)); if (c > mx) mx = c; } mx = mul(mx, FX(1.45)); int vm = mx > FX(7) ? VMAX - mul(mx - FX(7), FX(4.2)) : FX(90), front_ = 0; for (int k = 0; k < ncar; k++) { Car *q = &car[k]; int d = q->z - P.pos - CARZ; if (d > 0 && d < FX(7) + mul(P.v - q->v, FX(.62)) && absi(q->x - P.x) < q->w + FX(.9) && absi(q->x - best) < q->w + FX(1.6) && P.v > q->v) front_ = 1; }
  Ctl c = { clampi((mul(best - P.x, FX(3.2)) + f) * 10 / 96, -4096, 4096), P.v < vm - FX(.5) && !front_, P.v > vm + FX(5) || (front_ && P.v > FX(24)) }; return botC = c; }
// ---------------------------------------------------------------- art loading: swapped behind the checkpoint flash
static int artSec = -1, artSky = -1, wallSet, bgState = -1, wallShift = -1, wallOn; static int loadStep;
static void job(const void *s, u32 d, int bytes) { jobs[njobs].s = s; jobs[njobs].d = (void *)d; jobs[njobs++].n = bytes >> 2; }
static int loadArt(int sec) { // at most one big transfer per frame
  if (artSec != sec) { if (artSky != sec / 3) { const Art *f = &skyArt[sec / 3 * 2], *n = f + 1; job(f->t, VRAM + f->base * 32, f->n * 32); job(f->m, VRAM + 0xF000, 4096); job(n->t, VRAM + n->base * 32, n->n * 32); job(n->m, VRAM + 0xE000, 4096); artSky = sec / 3; return 1; } const Art *r = &roadArt[sec]; job(r->t, VRAM, r->n * 32); job(r->m, VRAM + 0xC000, 4096); artSec = sec; return 1; } return 0; }
static void wallPalettes(int set, int st, int shift) { const u16 *s = wallpal + ((set * 8 + st) * 4) * 14; for (int z = 0; z < 4; z++) for (int p = 0; p < 7; p++) { int q = p + shift; while (q >= 7) q -= 7; bgPalBuf[(z + 1) * 16 + 1 + p * 2] = s[z * 14 + q * 2]; bgPalBuf[(z + 1) * 16 + 2 + p * 2] = s[z * 14 + q * 2 + 1]; } bgPalDirty = 1; }
// ---------------------------------------------------------------- drawing
static struct { int x, y, z; u8 on; } wx[14];
static int wxPick(int a,int b){return tour.on?wxRandom(a,b):rr(a,b);}
static void weather(int tun) { int k = STG[curSt].fx;
  if(tour.on && (tour.sign || G.state!=RACE))return;
  if(tour.on && curSt==0)k=4; if (!k || tun) return; int sp = P.v >> 11, n = k == 1 ? 7 : 14, cv = curveAt(segAt(P.pos)) >> 7; if(tour.on)n=(n*tour.storm+8)>>4; for (int i = 0; i < n; i++) { int z = 160 + i * 7, dx = ((wx[i].x >> 8) - 120) * sp * z >> 13, dy = 0; dx -= cv * sp >> 7; switch (k) { case 1: dx -= 200; dy = sp >> 1; break; case 2: dx += (si(G.frame * 2 + i * 30) >> 5) + 60; dy = 90 + sp * 2; break; case 3: dx += si(G.frame + i * 40) >> 6; dy = 110 + sp * 3; break; case 4: dx -= 130; dy = 1300 + i * 20; break; case 5: dx += si(G.frame * 2 + i * 30) >> 5; dy = -150 + sp; break; case 6: dx += si(G.frame * 2 + i * 30) >> 6; dy = -170; break; case 7: dx *= 2; dy = ((wx[i].y >> 8) - 64) * sp >> 5; break; }
    wx[i].x += dx; wx[i].y += dy; if (wx[i].x < 0 || wx[i].x > 240 << 8 || wx[i].y < 0 || wx[i].y > 158 << 8) { wx[i].x = wxPick(4, 236) << 8; wx[i].y = (k == 5 || k == 6 ? wxPick(70, 156) : k == 4 ? 1 : wxPick(1, 90)) << 8; if (k == 7) { wx[i].x = wxPick(80, 160) << 8; wx[i].y = wxPick(40, 90) << 8; } } static const u8 fr[8] = { 0, 13, 8, 6, 9, 10, 11, 12 }; put(U_FX, k == 3 && i & 1 ? 7 : fr[k], wx[i].x >> 8, wx[i].y >> 8, 0, 0); } }
static void drawHero(void) {
  int X = 120 + (P.x * 9 >> 12), base = 156; if (P.crash) { int t = P.crash, k = t > 90 ? 90 : t, hop = mul(absi(si(k * 320 / 90)), (90 - k) * 40 * 4096 / 90) >> 12; if (t > 8) for (int q = 0; q < 2; q++) { int u = clampi((t - q * 7) * 256 / 81, 0, 256), y = 150 - (si(u >> 1) * 70 >> 12), x = X + ((q ? G.fly : -G.fly) * u >> 8); world(q ? P_dog : P_driver, sprs[q ? P_dog : P_driver].pal, x, y, FX(17), u < 256 && (u >> 5 & 1), 1); } put(HERO, t < 90 ? 84 + 16 + ((t * 13 / 60) & 15) : 84 + 32, X, base + (t < 90 ? 16 - hop : 2), t < 90 && P.cx > 0, 1); putShadow(X, 151, 66 - hop); return; }
  int by = base - (P.h * 19 >> 12); if (P.v > FX(4) && !P.h && (P.off ? G.frame >> 1 : G.frame >> 3) & 1) by -= P.off ? 2 : P.v > FX(60) ? 1 : 0;
  if (P.spin) put(HERO, 84 + ((P.spin * 17 / 60) & 15), X, by, 0, 1); else { int y = clampi((P.st * 2 + (P.skid ? sgn(P.st) * 2400 : 0) + 2048) >> 12, -3, 3), pt = P.slope > FX(.12) ? -1 : P.slope < -FX(.12) ? 1 : 0; put(HERO, (P.brake ? 42 : 0) + (pt + 1) * 14 + (y + 3) * 2 + (P.ph >> 9 & 1), X, by + 2, 0, 1); if (P.shift > 2 && P.gear > 2) { put(U_FX, 4, X - 12, by - 6, 0, 0); put(U_FX, 4, X + 12, by - 6, 0, 0); } } putShadow(X, 152, 66 - (P.h * 10 >> 12)); }
static void hud(void) {
  int t = G.time / 60; put(U_LYEL, 0, 6, 3, 0, 0); if (t < 10 && G.state == RACE && G.frame & 16) bigNum(t, 14, 13, U_RED, 0); else bigNum(t, 14, 13, U_NUM, 0); put(U_LCYAN, 0, 106, 3, 0, 0); text(num(G.score, 8), 120, 12, U_FWHITE, 1); put(U_LPINK, curSt, 194, 3, 0, 0);
  int pr = clampi(segAt(P.pos + CARZ) - START - curSt * 3 * SEC_LEN, 0, 3 * SEC_LEN); put(U_BAR, 1, 188 + pr * 46 / (3 * SEC_LEN), 16, 0, 0); put(U_BAR, 0, 188, 13, 0, 0);
  bigNum(((P.v >> 6) * 293 + (tour.on ? 2560 : 0)) / (80 * 64), 40, 139, U_SPD, 1); put(U_LCYAN, 1, 50, 149, 0, 0); put(U_LYEL, P.gear, 50, 140, 0, 0); put(U_BAR, 2 + clampi(P.rpm * 9 >> 12, 0, 8), 6, 128, 0, 0);
}
static void stageBanner(void) { if (G.banner <= 0) return; G.banner--; int t = 250 - G.banner, x = t < 20 ? (20 - t) * (20 - t) : G.banner < 16 ? -(16 - G.banner) * (16 - G.banner) : 0; put(U_STAGE, curSt, 120 + x, 46, 0, 0); }
static void msgs(void) { if (G.msgT <= 0) return; G.msgT--; if (G.msgKind == 2) { int t = 144 - G.msgT; put(U_WORD, 0, 120 + (t < 10 ? (10 - t) * 14 : 0), 40, 0, 0); char *q = num(G.msgV, 1); if (G.msgT < 124) { text("EXTENDED TIME", 112, 64, U_FCYAN, 1); text("+", 154, 64, U_FYEL, 0); text(q, 161, 64, U_FYEL, 0); } } else { static const char *const w[5] = { "CLOSE!", "NICE!", "SLICK!", "WILD!", "INSANE!" }; int air = G.msgKind == 3, y = 74 - (60 - G.msgT) / 6; text(air ? "AIR!" : w[clampi(G.msgV - 1, 0, 4)], 116, y, G.frame & 8 ? U_FYEL : U_FWHITE, 2); text("+", 120, y, U_FYEL, 0); text(num(air ? 1500 : G.msgV * 1000, 1), 127, y, U_FYEL, 0); } }
static void menuLine(const char *s, int y, int on) { text(s, 120, y, on ? (G.frame & 8 ? U_FYEL : U_FWHITE) : U_FCYAN, 1); if (on) { int w = textW(s) / 2 + 10 + (G.frame >> 3 & 1); text(">", 120 - w, y, U_FYEL, 0); text("<", 115 + w, y, U_FYEL, 0); } }
static char buf[40]; static char *cat(char *d, const char *s) { while (*s) *d++ = *s++; *d = 0; return d; } static void bar(const char *n, int v) { char *d = cat(buf, n); for (int i = 0; i < 10; i++) *d++ = i < v ? '|' : '.'; *d = 0; }
static void overlays(void) {
  int t = G.t; switch (G.state) {
    case TITLE: { int y = t < 48 ? -46 + mul(si(t * 64 / 48), FX(64)) / 4096 : 18; put(U_LOGO, 0, 120, y, 0, 0); if (G.page) { text("BEST DRIVERS", 120, 66, U_FYEL, 1); for (int i = 0; i < 5; i++) { int yy = 80 + i * 12; text(num(i + 1, 1), 48, yy, U_FPINK, 0); text(sv.hs[i].n, 64, yy, U_FWHITE, 0); text(num(sv.hs[i].s, 8), 152, yy, i ? U_FWHITE : U_FYEL, 2); if (sv.hs[i].st > 8) text("CLEAR", 196, yy, U_FCYAN, 2); else { text("ST", 172, yy, U_FCYAN, 0); text(num(sv.hs[i].st, 1), 190, yy, U_FCYAN, 0); } } }
      else if (t > 40) { if (sv.reached) { char *d = cat(buf, "START STAGE "); cat(d, num(G.sel + 1, 1)); } else cat(buf, "START GAME"); menuLine(buf, 72, G.menu == 0); menuLine("GRAND TOUR",87,G.menu==3); bar("MUSIC ", sv.mus); menuLine(buf, 102, G.menu == 1); bar("SOUND ", sv.sfx); menuLine(buf, 117, G.menu == 2); text("EIGHT WORLDS. ONE ROAD.", 120, 144, U_FWHITE, 1); } } break;
    case READY: { int n = t / 60; put(U_LIGHT, clampi(n, 0, 3), 120, 30, 0, 0); if (n == 1) put(U_WORD, 1, 120, 66, 0, 0); else if (n > 1) bigNum(4 - n, 120, 62, U_BIGNUM, 0); } break;
    case RACE: if (t < 50) { put(U_LIGHT, 4, 120, 30, 0, 0); put(U_WORD, 2, 120, 66, 0, 0); } break;
    case OVER: if (t < 150) put(U_WORD, 3, 120, 60, 0, 0); else { put(U_WORD, 7, 120, 40, 0, 0); bigNum(clampi(9 - (t - 150) / 66, 0, 9), 120, 66, U_BIGNUM, 0); text("START  YES     B  NO", 120, 114, U_FCYAN, 1); } break;
    case GOAL: if (G.goalT > 50) put(U_WORD, 4, 120, 20, 0, 0); { static const char *const n[5] = { "TIME LEFT", "CLOSE CALLS", "CARS PASSED", "THINGS SMASHED", "CRASHES" }; int v[5] = { G.left, G.stN, G.stP, G.stS, G.stC }; for (int i = 0; i < 5; i++) if (G.goalT > 120 + i * 30) { text(n[i], 60, 50 + i * 12, U_FCYAN, 0); text(num(v[i], 1), 180, 50 + i * 12, U_FWHITE, 2); } if (G.goalT > 310) { text("TOTAL", 60, 114, U_FYEL, 0); text(num(G.score, 8), 180, 114, U_FYEL, 2); } } break;
    case CREDITS_: for (int i = 0; i < NCRED; i++) { int y = 164 + i * 13 - t / 4; if (i == NCRED - 1 && y < 74) y = 74; if (y < -10 || y > 160 || !CREDITS[i][0]) continue; if (!i) put(U_LOGO, 0, 120, y - 20, 0, 0); else text(CREDITS[i], 120, y, i > 1 && !CREDITS[i - 1][0] ? U_FYEL : U_FWHITE, 1); } break;
    case ENTRY: put(U_WORD, 5, 120, 20, 0, 0); text("SCORE", 78, 48, U_FCYAN, 0); text(num(G.score, 8), 116, 48, U_FYEL, 0); text("ENTER YOUR INITIALS", 120, 64, U_FWHITE, 1); { static const char L[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!.-"; for (int i = 0; i < 3; i++) { char s[2] = { L[G.ini[i]], 0 }; int x = 104 + i * 16; text(s, x, 86, i == G.inp ? U_FYEL : U_FWHITE, 1); if (i == G.inp && G.frame & 16) text("-", x, 96, U_FYEL, 1); } } text("UP DOWN  LETTER    A  NEXT", 120, 122, U_FCYAN, 1); break;
    case PAUSE: put(U_WORD, 6, 120, 44, 0, 0); menuLine("RESUME", 84, G.menu == 0); menuLine("QUIT TO TITLE", 100, G.menu == 1); break; } }
typedef struct { int sg, fr, hor, camx, camy, dx, k0; const u16 *rp, *tp, *np; } Proj;
static void IWRAM_CODE project(const Proj *c) { int x = 0, dx = c->dx, sg = c->sg, fr = c->fr, camx = c->camx, camy = c->camy; const s16 *cv = curveT + sg, *hl = hillT + sg; const u8 *co = corr + sg; int lim = NSEG - sg;
  for (int n = 0; n <= DRAWN; n++) { Seg *s = &segs[n]; int q = n < lim ? n : lim, z = n * 16384 - fr; if (z < FX(1.4)) z = FX(1.4); int sc = idiv_(614400u << 10, z >> 2), wy = hl[q] << 5; if (!n) { int k = fr + FX(1.4); if (k > 16384) k = 16384; wy += (int)(((s64)((hl[1] - hl[0]) << 5) * k) >> 14); } s->s = sc; s->wx = x; s->wy = wy; s->X = (120 << 8) + (int)(((s64)(x - camx) * sc) >> 16); s->Y = (c->hor << 8) + (int)(((s64)(camy - wy) * sc) >> 16); int w = co[q]; s->tun = w && wallArt[w - 1].tun; s->pal = s->tun ? c->tp : sg + n >= c->k0 ? c->np : c->rp; x += dx; dx += (cv[q] << 2) * 45 >> 13; } }
volatile int g_p[8];
#ifdef PROF
#define PR(i) { u32 t_ = R16(0x108) | R16(0x10C) << 16; u32 u_ = R16(0x108) | R16(0x10C) << 16; g_p[i] = u_ - pt; pt = u_; }
static u32 pt;
#else
#define PR(i)
#endif
typedef struct { int sg, fr, hor, camx, camy, inside, mouth; const Wall *w; } Obj;
static void IWRAM_CODE objects(const Obj *c_) { int pos = P.pos, sg = c_->sg, fr = c_->fr, hor = c_->hor, camx = c_->camx, camy = c_->camy, inside = c_->inside, mouth = c_->mouth; const Wall *w = c_->w; int menu = G.state == TITLE || G.state == ENTRY || G.state == CREDITS_ || G.state == GOAL; int heroDone = 0, ci = 0; while (ci < ncar && car[ci].z < pos + FX(3.6)) ci++; Actor *al[28]; int na = 0, ai = 0; for (int i = 0; i < 28; i++) if (act[i].live && !act[i].hide && act[i].z > pos + FX(3.6)) { int j = na++; while (j && al[j - 1]->z > act[i].z) { al[j] = al[j - 1]; j--; } al[j] = &act[i]; }
  Actor rival;
  if(tour.on && tour.duel==1 && tour.rz>pos+FX(3.6) && na<28){
    rival.x=tour.rx;rival.z=tour.rz;rival.y=rival.flip=0;rival.spr=typeSpr[models[G.stage]*4];
    int j=na++;while(j&&al[j-1]->z>rival.z){al[j]=al[j-1];j--;}al[j]=&rival;
  }
  int limObj = menu ? 124 : 122; for (int n = 0; n < DRAWN - 4 && nobj < limObj; n++) { Seg *s = &segs[n]; int q = sg + n; if (q >= NSEG) break; int zend = (n + 1) * 16384 - fr; if (!heroDone && zend > CARZ) { heroDone = 1; drawHero(); }
    if (w && w->tun && !inside && q == mouth && s->s < FX(30)) world(P_portal, sprs[P_portal].pal, s->X >> 8, (s->Y >> 8) + 1, s->s, 0, (s->Y >> 8) > s->clip + 1 ? 2 : 1);
    while (1) { int zc = ci < ncar ? car[ci].z - (q << 14) : 1 << 30, za = ai < na ? al[ai]->z - (q << 14) : 1 << 30; if (zc >= 16384 && za >= 16384) break; int isC = zc <= za, zz = isC ? zc : za, k = zz < 0 ? 0 : zz, z = n * 16384 - fr + zz; if (z < FX(3)) z = FX(3); int sc = idiv_(614400u << 10, z >> 2); Seg *e = s + 1; int wxx = s->wx + (int)(((s64)(e->wx - s->wx) * k) >> 14), wy = s->wy + (int)(((s64)(e->wy - s->wy) * k) >> 14); int ox = isC ? car[ci].x : al[ai]->x, oy = isC ? 0 : al[ai]->y; int X = 120 + (int)(((s64)(wxx + ox - camx) * sc) >> 24), Y = hor + (int)(((s64)(camy - wy - oy) * sc) >> 24), gy = hor + (int)(((s64)(camy - wy) * sc) >> 24), pri = gy > s->clip + 1 && n > 2 ? 2 : 1;
      if (isC) { Car *c = &car[ci++]; int vw = clampi(((int)(((s64)(ox - camx) * sc) >> 24) * 238 + 4096) >> 13, -3, 3); int sp = typeSpr[c->type * 4 + absi(vw)]; world(sp, sprs[sp].pal + c->col, X, Y, sc, vw < 0, pri); } else { Actor *a = al[ai++]; world(a->spr, sprs[a->spr].pal+(a==&rival?2:0), X, Y, sc, a->flip, pri); } }
    if (n * 16384 - fr > FX(3.6) && !(gone[q >> 3] >> (q & 7) & 1)) for (int i = pidx[q]; i < pidx[q + 1]; i++) { int id = plist[i * 2] & 0x7fff, ox = plist[i * 2 + 1] << 4; int X = (s->X >> 8) + (int)(((s64)ox * s->s) >> 24); if (X < -90 || X > 330) continue; world(id, sprs[id].pal, X, s->Y >> 8, s->s, plist[i * 2] < 0, (s->Y >> 8) > s->clip + 1 ? 2 : 1); } }
}
static const u16 *stormSky(const u16*,int);
static void drawFrame(void) {
  int pos = P.pos, sg = pos >> 14, fr = pos & 16383, cs = segAt(pos + CARZ); int pr = clampi(cs - START - curSec * SEC_LEN, 0, SEC_LEN - 1), st = curSec * 8 + pr * 8 / SEC_LEN; static int loading; sprBegin(); int ld = loadArt(curSec); if (ld) loading = 2; else if (loading) loading--;
  // project the road
  int hor = G.hor >> 12, camx = mul(P.x, FX(.7)), camy = hillAt(sg) + (int)(((s64)(hillAt(sg + 1) - hillAt(sg)) * fr) >> 14) + FX(2.9) + mul(P.h, FX(.3)); int dx = -(int)(((s64)curveAt(sg) * fr >> 14) * 45 >> 14); const u16 *rp = roadpal + st * 2048, *tp = tunpal + curSec * 2048; int k0 = START + (curSec + 1) * SEC_LEN; const u16 *np = curSec < 23 ? roadpal + (curSec + 1) * 8 * 2048 : rp;
  Proj pj = { sg, fr, hor, camx, camy, dx, k0, rp, tp, np }; project(&pj);
  PR(1)
  // corridor layer: a window reveals it from its near end, or hides it past its far end
  int c0 = corr[cs], set = 0, dst = 0, inside = 0; if (c0) { set = c0; inside = 1; int e = 1; while (e < DRAWN && corr[cs + e] == c0) e++; dst = e < DRAWN ? e : 0; } else for (int n = 1; n < 56 && cs + n < NSEG; n++) if (corr[cs + n]) { set = corr[cs + n]; dst = n; break; }
  if (set && wallArt[set - 1].sec != curSec && !inside) set = 0; if (set && set != wallSet && !ld && !loading) { const Wall *w = &wallArt[set - 1]; job(w->t, VRAM + 1131 * 32, w->n * 32); job(w->m, VRAM + 0xD000, 4096); wallSet = set; wallOn = 0; wallShift = -1; } else if (set == wallSet) wallOn = 1; int show = set && set == wallSet && wallOn && !loading; const Wall *w = set ? &wallArt[set - 1] : 0;
  if (st != bgState) { bgState = st; const u32 *s = (const u32 *)(bgpal + st * 128); u32 *d = (u32 *)(bgPalBuf + 80); for (int i = 0; i < 32; i++) d[i] = s[i]; for (int b = 0; b < 4; b++) for (int i = 0; i < 16; i++) { bgPalBuf[80 + b * 16 + i] = bgpal[st * 128 + b * 16 + i]; bgPalBuf[144 + b * 16 + i] = bgpal[st * 128 + 64 + b * 16 + i]; } bgPalDirty = 1; wallShift = -1; } if (show) { int sh = (pos >> 13) % 7; if (sh != wallShift) { wallShift = sh; wallPalettes(set - 1, pr * 8 / SEC_LEN, sh); } }
  int void_ = STG[curSt].voids, cY = w && w->tun ? FX(3.5) : FX(8); RoadCtx rc = { hor, void_, (cY * 150 >> 14) , (u32)(pos >> 4), zlut, stormSky(skyg+st*96,inside && w->tun), FOGL, (inside && w->tun ? tp : rp)[0] }; PR(2) buildLines(&rc); PR(3)
  regs[0] = 0x1000 | 0x40 | (0x0E00) | (show ? 0x100 : 0) | (show && dst ? 0x2000 : 0); regs[1] = 0x3F; regs[2] = 0x3F; if (show && dst) { int d = cs - sg + dst; if (d > DRAWN) d = DRAWN; Seg *q = &segs[d]; int hw = STG[curSt].half + FX(2.2), wd = (int)(((s64)hw * q->s) >> 24), cx = q->X >> 8, by = clampi(q->Y >> 8, 0, 160), ty = w->tun ? clampi((q->Y >> 8) - (int)(((s64)FX(6.4) * q->s) >> 24), 0, 160) : 0; int l = clampi(cx - wd, 0, 240), r = clampi(cx + wd, 0, 240); if (by < 160 && !w->tun) by = 160; if (w->tun && !inside) by = 160; if (r <= l) { l = r = 0; if (cx > 120) l = r = 240; } regs[3] = l << 8 | r; regs[4] = ty << 8 | by; if (inside) regs[1] = 0x3E; else regs[2] = 0x3E; }
  sceneScroll[0] = (G.head >> 11) * 3 / 4; sceneScroll[1] = (void_ ? 96 : 80) - hor; sceneScroll[2] = (G.head >> 12) * 3 / 4 + (G.frame >> 6); sceneScroll[3] = sceneScroll[1]; if (P.crash || G.shake) { }
  int dim = G.state == PAUSE || G.state == ENTRY || (G.state == TITLE && G.t > 40) || G.state == OVER ? 6 : 0; int fl = clampi(G.flash, 0, 30) / 2; if(G.state>=MAP || (showTape && G.state==READY && G.t<120))dim=G.state==RAID?7:10; if (loading) fl = 16; if (G.goalT > 110 && G.state == GOAL) dim = 6; regs[5] = fl ? 0x3FBF : dim ? 0x3FEF : 0x3F40; regs[6] = 0x080A; regs[7] = fl ? fl : dim;
  PR(4)
  if(G.state>=MAP){tourScreen();sprEnd();return;}
  if(showTape&&G.state==READY&&G.t<120){cassette();sprEnd();return;}
  if(tour.on&&G.state==RACE)tourHud(inside&&w->tun);
  // objects, front to back
  if (G.state == READY || G.state == RACE || G.state == OVER || G.state == PAUSE) { overlays(); if (G.state != PAUSE) { stageBanner(); msgs(); } hud(); } else overlays(); PR(5) if(tour.on)weather(inside && w->tun);drawParts(); Obj ob = { sg, fr, hor, camx, camy, inside, cs + dst, w }; objects(&ob);
  if(!tour.on)weather(inside && w->tun); { const s16 *su = sun + st * 20; if (su[2] && !(tour.on&&(tour.storm||slide.night))) { int X = ((96 - (G.head >> 13)) & 511) - 100, Y = hor - su[0]; if (X > -40 && X < 280 && npal < 16) { u16 *d = objPal + npal * 16; d[0] = 0; for (int i = 0; i < 13; i++) d[i + 1] = su[4 + i]; palKey[npal] = 9999; emit(sprs[U_SUN].first + (su[2] - 1) * 14 + su[1], X, Y, npal, 0, 3, 0); npal++; } } }
  sprEnd(); PR(6)
}
// ---------------------------------------------------------------- flow
static void resetRun(int stage, int demo) { int sec = stage * 3; ncar = 0; for (int i = 0; i < 28; i++) act[i].live = 0; for (int i = 0; i < 24; i++) part[i].live = 0; for (u32 i = 0; i < sizeof gone; i++) gone[i] = 0; P.pos = (stage ? (START + sec * SEC_LEN + 3) << 14 : (START << 14) - FX(16.8)) - CARZ; P.x = P.v = P.st = P.crash = P.spin = P.h = P.vh = P.vy = P.air = P.slope = P.shift = P.rpm = 0; P.gear = 1; P.skid = P.off = P.gas = P.brake = 0; G.combo = G.nearT = G.shake = G.flash = G.fire = G.meteor = G.tA = G.hurry = G.goalT = G.msgT = G.banner = G.bannerWait = G.tal = 0; G.stage = stage; G.section = sec; curSec = sec; curSt = stage; half = STG[stage].half; G.time = (TIMES[sec] + (stage ? 4 : 0)) * 60; G.t = 0; G.demo = demo; G.evI = 0; while (G.evI < NEV && (int)EVS[G.evI].seg << 14 < P.pos + FX(40)) G.evI++; if (!demo) { G.score = G.stN = G.stC = G.stP = G.stS = G.stT = 0; } for (int i = 0; i < STG[stage].traf; i++) spawn(FX(110) + i * FX(24)); G.hor = 64 << 12; }
static void demoAt(int n) { static const u16 d[8] = { 60, 5000, 9200, 14200, 1900, 17500, 8000, 23400 }; int s = d[n & 7], sec = secOf(s); int sc = G.score; resetRun(sec / 3, 1); G.score = sc; P.pos = s << 14; curSec = G.section = sec; P.v = FX(60); ncar = 0; for (int i = 0; i < 8; i++) spawn(FX(50) + i * FX(40)); G.evI = 0; while (G.evI < NEV && EVS[G.evI].seg < s) G.evI++; G.flash = 30; }
static int demoN; static void toTitle(void) { tour.on=showTape=0; G.state = TITLE; G.menu = G.page = 0; G.sel = sv.reached; engine(0); demoN = 0; demoAt(0); song(8); voice(VOX_title, 30); G.t = 0; }
static void startRun(int st) { showTape=st==0; resetRun(st, 0); G.state = READY; song(st); chan[0].vol = 64; voice(VOX_ready, 54); }
static void finishRun(void) { engine(0); chan[0].vol = 64; if ((u32)G.score > sv.hs[4].s) { G.state = ENTRY; G.t = 0; G.demo = 1; G.ini[0] = G.ini[1] = G.ini[2] = G.inp = 0; } else toTitle(); }
static void worldTick(const Ctl *c) { curSec = secOf(segAt(P.pos + CARZ)); curSt = curSec / 3; updCar(c); updTraffic(); updActors(); updParts(); }
#include "tour-ui.h"
static int pausedAt;
static void tick(void) {
  G.frame++; G.t++; if (G.shake) G.shake--; if (G.flash) G.flash--; if (G.nearT) G.nearT--; if (vq >= 0 && --vqT <= 0) { int v = vq; vq = -1; voice(v, 0); } if (voxBusy) voxBusy--; chan[0].vol = voxBusy && chan[3].d ? 40 : G.state == PAUSE || G.state == OVER ? 26 : 64; if (G.bannerWait && !--G.bannerWait && G.state == RACE) { G.banner = 250; voice(VOX_s1 + G.stage, 0); }
  Ctl c = { (keys & K_R ? 4096 : 0) - (keys & K_L ? 4096 : 0), (keys & K_A) != 0, (keys & (K_B | K_LS)) != 0 }; if (keys & K_U) c.g = 1; if (keys & K_D) c.b = 1; Ctl b;
  if(G.state>=MAP){tourInput();return;}
  switch (G.state) {
    case TITLE: b = bot(); worldTick(&b); if (P.v < FX(40)) P.v = FX(60); if (G.frame % 780 == 0) { int t = G.t; demoAt(++demoN); G.t = t; } G.cd++; if (hit) G.cd = 0; if (G.page) { if (hit) G.page = 0; else if (G.cd > 480) { G.page = 0; G.cd = 0; } } else { if (G.cd > 840) { G.page = 1; G.cd = 0; } if (hit & (K_U | K_D)) { static const u8 down[]={3,2,0,1},up[]={2,3,1,0};G.menu=(hit&K_D?down:up)[G.menu]; sfx(SFX_move); } int d = (hit & K_R ? 1 : 0) - (hit & K_L ? 1 : 0); if (G.menu == 0) { if (d) { G.sel = clampi(G.sel + d, 0, sv.reached); sfx(SFX_move); } if (hit & (K_A | K_START)) { sfx(SFX_coin); startRun(G.sel); G.flash = 30; } } else if(G.menu==3){if(hit&(K_START|K_A))openMap();} else { u8 *v = G.menu == 1 ? &sv.mus : &sv.sfx; if (hit & (K_A | K_START)) d = *v == 10 ? -10 : 1; if (d) { *v = clampi(*v + d, 0, 10); vols(); saveIO(1); sfx(SFX_sel); } } } break;
    case READY: case RACE: if (hit & K_START) { pausedAt=G.t-1;G.back = G.state; G.state = PAUSE; G.menu = 0; engine(0); break; } if (g_auto == 2) { g_auto = 0; if (G.state == RACE) crash(); } if (g_auto) c = bot();
      if (G.state == READY) { if(showTape&&(hit&K_A))showTape=0;if(showTape&&G.t==82)sfx(SFX_sel); if (G.t % 60 == 0 && G.t < 240) sfx(SFX_b1); P.gas = c.g; P.rpm += ((c.g ? FX(.75) + (si(G.t * 20) >> 4) : FX(.12)) - P.rpm) / 10; for (int i = 0; i < ncar; i++) { if (car[i].z < P.pos + FX(100)) car[i].z = P.pos + FX(100) + i * FX(17); } updParts(); if (G.t >= 240) { G.state = RACE; G.t = 0; sfx(SFX_b2); voice(VOX_go, 0); if (c.g) P.v = FX(6); G.bannerWait = 80; } }
      else { if (g_warp >= 0) { P.pos = g_warp << 14; curSec = secOf(g_warp); G.section = curSec; G.stage = curSec / 3; g_warp = -1; ncar = 0; G.evI = 0; while (G.evI < NEV && (int)EVS[G.evI].seg << 14 < P.pos) G.evI++; } worldTick(&c); if(tour.on)tourTick(); if (G.state != RACE) break; G.time--; if (G.time < 600 && G.time > 0 && G.time % 60 == 0) { sfx(SFX_tick); if (!G.hurry) { G.hurry = 1; voice(VOX_hurry, 0); } } if (G.time <= 0) { G.time = 0; if (P.v < FX(6) || ++G.tA > 1) { G.state = OVER; G.t = 0; voice(VOX_over, 30); } } } engine(1); break;
    case OVER: b.ax = 0; b.g = 0; b.b = P.v > FX(1); worldTick(&b); engine(P.v > FX(2)); if (G.t > 150) { if ((G.t - 150) % 66 == 0) sfx(SFX_tick); if (hit & (K_START | K_A)) { sfx(SFX_coin); if(tour.on)retryLeg();else startRun(G.stage); } else if (G.t > 150 + 660 || hit & K_B) {if(tour.on)toTitle();else finishRun();} } break;
    case GOAL: G.goalT++; b = bot(); b.g = P.v < FX(14) && G.goalT < 180; b.b = P.v > FX(16) || G.goalT > 180; worldTick(&b); G.fire = 60; engine(P.v > FX(2)); if (G.goalT == 324) { G.score += G.left * 20000 + (G.stC ? 0 : 500000); sfx(SFX_coin); voice(VOX_congrats, 0); } if ((G.goalT > 480 && hit & (K_A | K_START)) || G.goalT > 1560) { engine(0); int s = G.score; demoAt(4); G.score = s; G.state = CREDITS_; G.t = 0; } break;
    case CREDITS_: b = bot(); worldTick(&b); if (P.pos > (START + SEC_LEN * 3 - 200) << 14) demoAt(4), G.state = CREDITS_; if ((G.t > 300 && hit & (K_A | K_START)) || G.t > 3200) { G.stage = 8; finishRun(); } break;
    case ENTRY: b = bot(); worldTick(&b); { int d = (hit & K_U ? 1 : 0) - (hit & K_D ? 1 : 0); if (d) { G.rep = 20; sfx(SFX_move); } else if (keys & (K_U | K_D) && --G.rep < 0) { G.rep = 4; d = keys & K_U ? 1 : -1; } G.ini[G.inp] = (G.ini[G.inp] + d + 39) % 39; if (hit & K_L && G.inp) G.inp--; if (hit & (K_A | K_START | K_R)) { sfx(SFX_sel); if (++G.inp > 2) { static const char L[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!.-"; int i = 4; while (i && (u32)G.score > sv.hs[i - 1].s) { sv.hs[i] = sv.hs[i - 1]; i--; } for (int k = 0; k < 3; k++) sv.hs[i].n[k] = L[G.ini[k]]; sv.hs[i].n[3] = 0; sv.hs[i].s = G.score; sv.hs[i].st = G.stage + 1; saveIO(1); toTitle(); G.page = 1; } } } break;
    case PAUSE: if (hit & (K_U | K_D)) { G.menu ^= 1; sfx(SFX_move); } if (hit & K_START || (hit & K_A && !G.menu)) {G.state = G.back;G.t=pausedAt;} else if (hit & K_A) toTitle(); break; }
  int cs = segAt(P.pos), sl = (hillAt(cs + 13) - hillAt(cs)) / 52, want = clampi((66 << 12) + sl * 46, 61 << 12, 72 << 12); G.hor += (want - G.hor) * 23 >> 8; if (G.shake) { int a = (G.shake >> 4) + 1; G.hor += (G.shake & 2 ? a : -a) << 11; G.hor = clampi(G.hor, 59 << 12, 72 << 12); }
}
int main(void) {
  R16(0) = 0x80; R16(8) = 1 | 1 << 2 | 26 << 8 | 1 << 14; R16(10) = 1 | 0 << 2 | 24 << 8 | 1 << 14; R16(12) = 2 | 1 << 2 | 28 << 8 | 1 << 14; R16(14) = 3 | 1 << 2 | 30 << 8 | 1 << 14; for (int i = 0; i < 1712; i++) zlut[i] = i ? (u16)(614400 / i > 65535 ? 65535 : 614400 / i) : 65535;
  R16(0x84) = 0x80; R16(0x82) = 0x0B04; R16(0x88) = 0x200; R16(0x100) = 65536 - 924; R16(0x102) = 0x80; loadSave(); records(0); vols(); for (int i = 0; i < 14; i++) { wx[i].x = rr(0, 240) << 8; wx[i].y = rr(0, 160) << 8; }
  toTitle(); *(volatile u32 *)0x03007FFC = (u32)isr; R16(4) = 8; R16(0x200) = 1; R16(0x208) = 1; u32 last = 0; R16(0x10A) = 0x80; R16(0x10E) = 0x84;
  for (;;) { while (frameReady) { } u32 k = ~R16(0x130) & 0x3FF; hit = k & ~keys; keys = k; PR(7) tick(); PR(0) curSec = secOf(segAt(P.pos + CARZ)); curSt = curSec / 3; drawFrame(); g_state = G.state; g_time = G.time; g_sec = G.section; g_v = P.v; g_crash = G.stC; g_score = G.score; g_pos = P.pos >> 14; g_load = vblanks - last; last = vblanks; frameReady = 1; }
}
