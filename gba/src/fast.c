// Time-critical code, run as ARM from internal RAM: road scanlines, sound mixer, vertical blank.
#include "engine.h"
Line lines[2]; volatile int front; volatile u32 vblanks; volatile int frameReady; volatile int vbMax;
s8 abuf[608] __attribute__((aligned(4))); static int apos; static s16 mixb[304];
Chan chan[4]; int masterMus = 48, masterSfx = 60;
Job jobs[64]; int njobs; u16 regs[8]; // DISPCNT WININ WINOUT WIN0H WIN0V BLDCNT BLDALPHA BLDY
u16 oamBuf[512] EWRAM; u16 objPal[256] EWRAM; u16 bgPalBuf[256] EWRAM; int bgPalDirty; u16 sceneScroll[4];
#define DMA3(s, d, n) (R32(0xD4) = (u32)(s), R32(0xD8) = (u32)(d), R32(0xDC) = (n) | 0x84000000)
// Music is longer than 2^20 samples, so channel 0 keeps its position in whole samples.
static void IWRAM_CODE mixMusic(void) { Chan *k = &chan[0]; if (!k->d) return; int v = k->vol * masterMus >> 6; u32 p = k->ipos; int left = 304; s16 *m = mixb; while (left) { int n = (int)(k->n - p); if (n > left) n = left; const s8 *s = k->d + p; for (int i = 0; i < n; i++) *m++ += *s++ * v; p += n; left -= n; if (p >= k->n) p = 0; } k->ipos = p; }
static void IWRAM_CODE mixAll(s8 *out) {
  for (int i = 0; i < 152; i++) ((u32 *)mixb)[i] = 0; mixMusic();
  for (int c = 1; c < 4; c++) { Chan *k = &chan[c]; if (!k->d) continue; if (k->wait) { k->wait--; continue; } const s8 *d = k->d; int v = k->vol * masterSfx >> 6; u32 pos = k->pos, step = k->step, end = k->n << 12; for (int i = 0; i < 304; i++) { mixb[i] += d[pos >> 12] * v; pos += step; if (pos >= end) { if (!k->loop) { k->d = 0; break; } pos -= end; } } k->pos = pos; }
  for (int i = 0; i < 304; i++) { int v = mixb[i] >> 6; out[i] = v > 127 ? 127 : v < -128 ? -128 : v; }
}
void IWRAM_CODE isr(void) {
  u16 f = R16(0x202); if (f & 1) {
    R16(0xBA) = 0; R16(0xDE) = 0; // stop last frame's per-line transfers
    if (apos == 0) { R16(0xC6) = 0; R32(0xBC) = (u32)abuf; R32(0xC0) = 0x040000A0; R16(0xC6) = 0xB640; } apos ^= 1;
    if (frameReady) {
      DMA3(oamBuf, OAM, 256); DMA3(objPal, PALRAM + 0x200, 128); if (bgPalDirty) { DMA3(bgPalBuf + 16, PALRAM + 32, 120); bgPalDirty = 0; }
      for (int i = 0; i < njobs; i++) DMA3(jobs[i].s, jobs[i].d, jobs[i].n);
      njobs = 0; front ^= 1; R16(0) = regs[0]; R16(0x48) = regs[1]; R16(0x4A) = regs[2]; R16(0x40) = regs[3]; R16(0x44) = regs[4]; R16(0x50) = regs[5]; R16(0x52) = regs[6]; R16(0x54) = regs[7]; R32(0x18) = *(u32 *)&sceneScroll[0]; R32(0x1C) = *(u32 *)&sceneScroll[2]; frameReady = 0; int vc = R16(6); if (vc < 160) vc += 228; if (vc > vbMax) vbMax = vc;
    }
    Line *l = &lines[front]; R32(0x10) = l->scr[0][0]; R32(0x14) = l->scr[0][1]; { u32 *p = (u32 *)PALRAM; for (int i = 0; i < 8; i++) p[i] = l->pal[0][i]; }
    R32(0xB0) = (u32)l->scr[1]; R32(0xB4) = 0x04000010; R32(0xB8) = 2 | 0xA6600000; R32(0xD4) = (u32)l->pal[1]; R32(0xD8) = PALRAM; R32(0xDC) = 8 | 0xA6600000;
    mixAll(abuf + (apos ? 304 : 0)); vblanks++;
  }
  *(volatile u16 *)0x03007FF8 |= f; R16(0x202) = f;
}
// One entry per scanline: scroll for the corridor and road layers, plus the road's sixteen colours.
Seg segs[DRAWN + 1]; int roadTop;
// Unrolled restoring division: libgcc's version would run from slow cartridge memory.
u32 __attribute__((naked)) IWRAM_CODE idiv_(u32 a, u32 b) { __asm__ volatile(
  "mov r2,r0\n mov r0,#0\n mov r3,#0\n cmp r1,#0\n bxeq lr\n"
  "cmp r1,r2,lsr #16\n bls 1f\n cmp r1,r2,lsr #8\n bls 2f\n b 3f\n"
  "1:\n .irp n,31,30,29,28,27,26,25,24,23,22,21,20,19,18,17,16\n rsbs r3,r1,r2,lsr #\\n\n subcs r2,r2,r1,lsl #\\n\n adc r0,r0,r0\n .endr\n"
  "2:\n .irp n,15,14,13,12,11,10,9,8\n rsbs r3,r1,r2,lsr #\\n\n subcs r2,r2,r1,lsl #\\n\n adc r0,r0,r0\n .endr\n"
  "3:\n .irp n,7,6,5,4,3,2,1\n rsbs r3,r1,r2,lsr #\\n\n subcs r2,r2,r1,lsl #\\n\n adc r0,r0,r0\n .endr\n cmp r2,r1\n adc r0,r0,r0\n bx lr\n"); }
void IWRAM_CODE buildLines(const RoadCtx *c) {
  Line *l = &lines[front ^ 1]; int miny = 160, hor = c->hor; const u16 *zl = c->zlut;
  for (int n = 0; n < DRAWN; n++) { Seg *a = &segs[n], *b = &segs[n + 1]; a->clip = miny; int y0 = (b->Y + 127) >> 8, y1 = (a->Y + 127) >> 8; if (y0 < 0) y0 = 0; if (y1 > miny) y1 = miny; if (y1 <= y0) continue;
    int dy = a->Y - b->Y, inv = idiv_(1 << 24, dy); int ds = (int)(((s64)(a->s - b->s) * inv) >> 16), dx = (int)(((s64)(a->X - b->X) * inv) >> 16); int k = (y0 << 8) + 128 - b->Y; int s = b->s + (int)(((s64)ds * k) >> 8), x = b->X + (int)(((s64)dx * k) >> 8); const u16 *base = a->pal;
    for (int y = y0; y < y1; y++, s += ds, x += dx) { int row = (s * 2969 >> 22) ; /* s(Q12)*2.9 */ int si = s >> 8; int z = si >= 64 && si < 1712 ? zl[si] : idiv_(157286400, s < 64 ? 64 : s); row = row > 95 ? 95 : row < 0 ? 0 : row; u32 wz = c->camz + z; int va = (wz >> 10 & 1) | ((wz >> 8 & 15) < 6 ? 2 : 0) | (wz >> 9 & 4) | ((0x9A53C6E5u >> (wz >> 7 & 31) & 1) << 3); int fi = z >> 10; const u32 *p = (const u32 *)(base + ((c->fog[fi > 63 ? 63 : fi] << 4 | va) << 4)); u32 *q = l->pal[y]; q[0] = p[0]; q[1] = p[1]; q[2] = p[2]; q[3] = p[3]; q[4] = p[4]; q[5] = p[5]; q[6] = p[6]; q[7] = p[7];
      if (c->voids && !a->tun) { int d = y - hor; if (d < 0) d = -d; *(u16 *)q = c->sky[d > 95 ? 95 : d]; }
      int h = (256 - (x >> 8)) & 511; l->scr[y][1] = h | ((row - y) & 255) << 16; l->scr[y][0] = h | ((72 + row - y) & 255) << 16; }
    miny = y0; }
  segs[DRAWN].clip = miny; roadTop = miny; const Seg *far = segs;
  for (int y = 0; y < miny; y++) { int up = hor - y; u16 col = up >= 0 ? c->sky[up > 95 ? 95 : up] : c->voids ? c->sky[-up > 95 ? 95 : -up] : c->fogc; *(u16 *)l->pal[y] = col; int n = up > 0 ? idiv_(c->ceil, up) : DRAWN; if (n > DRAWN) n = DRAWN; int h = (256 - (far[n].X >> 8)) & 511; int vr = up > 72 ? 0 : 72 - up; if (vr > 72) vr = 72; l->scr[y][0] = h | ((vr - y) & 255) << 16; l->scr[y][1] = ((120 - y) & 255) << 16; }
}
void *memcpy(void *d, const void *s, unsigned n) { if (!(((u32)d | (u32)s) & 3)) { u32 *a = d; const u32 *b = s; for (; n >= 4; n -= 4) *a++ = *b++; u8 *c = (u8 *)a; const u8 *e = (const u8 *)b; while (n--) *c++ = *e++; return d; } u8 *a = d; const u8 *b = s; while (n--) *a++ = *b++; return d; }
void *memset(void *d, int v, unsigned n) { u8 *a = d; while (n--) *a++ = v; return d; }
