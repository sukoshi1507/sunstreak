// Headless test bench on libmgba.  emu rom script...   see tools/run.sh
#include <mgba/core/core.h>
#include <mgba/core/log.h>
#include <mgba/gba/core.h>
#include <mgba-util/vfs.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void nolog(struct mLogger *l, int c, enum mLogLevel v, const char *f, va_list a) { if (v & (mLOG_FATAL | mLOG_ERROR | mLOG_GAME_ERROR)) { vprintf(f, a); puts(""); } }
static struct mLogger L = { .log = nolog };
static color_t fb[240 * 160]; static unsigned sym(const char *map, const char *n) { static char *t; if (!t) { FILE *f = fopen(map, "r"); t = calloc(1, 1 << 22); fread(t, 1, (1 << 22) - 1, f); fclose(f); } char k[64]; snprintf(k, 64, " %s\n", n); char *p = strstr(t, k); if (!p) { printf("no symbol %s\n", n); exit(1); } while (p > t && p[-1] != '\n') p--; return strtoul(p, 0, 16); }
int main(int c, char **v) { // args: rom symfile cmd...
  mLogSetDefaultLogger(&L); struct mCore *k = GBACoreCreate(); k->init(k); mCoreInitConfig(k, 0); k->setVideoBuffer(k, fb, 240); k->setAudioBufferSize(k, 1024); if (!mCoreLoadFile(k, v[1])) return puts("load failed"), 1; k->reset(k); const char *S = v[2]; int maxl = 0, slow = 0, tot = 0, mxvb = 0, mo = 0, mt = 0;
  for (int i = 3; i < c; i++) { char *a = v[i]; if (!strncmp(a, "run:", 4)) { int n = atoi(a + 4), keys = 0; char *p = strchr(a + 4, ':'); if (p) keys = atoi(p + 1); k->setKeys(k, keys); for (int f = 0; f < n; f++) { k->runFrame(k); int l = k->busRead32(k, sym(S, "g_load")); if (l > 1) slow++; if (l > maxl) maxl = l; tot++; int o = k->busRead32(k, sym(S, "g_objs")); if (o > mo) mo = o; o = k->busRead32(k, sym(S, "g_tiles")); if (o > mt) mt = o; } k->setKeys(k, 0); }
    else if (!strncmp(a,"flips:",6)) {
      int n=atoi(a+6), done=0, retraces=0;
      unsigned addr=sym(S,"front"), prev=k->busRead32(k,addr);
      while(done<n && retraces<2*n){
        k->runFrame(k); retraces++;
        unsigned cur=k->busRead32(k,addr);
        if(cur!=prev)done++;
        prev=cur;
      }
      printf("flips %d repeats %d\n",done,retraces-done);
      if(done!=n)return 2;
    }
    else if (!strncmp(a,"read:",5)||!strncmp(a,"poke:",5)) {
      char name[64]; int off=0,value=0;
      int count=sscanf(a+5,"%63[^:]:%d:%d",name,&off,&value);
      if(count<2 || off<0 || (off&3))return 2;
      unsigned addr=sym(S,name)+off;
      if(*a=='p'){if(count!=3)return 2;k->busWrite32(k,addr,value);}
      else printf("%s+%d=%d ",name,off,(int)k->busRead32(k,addr));
    }
    else if (!strncmp(a,"import:",7)||!strncmp(a,"export:",7)) {
      unsigned char data[32768]; int input=(*a=='i');
      FILE *file=fopen(a+7,input?"rb":"wb"); if(!file)return 3;
      if(input&&fread(data,1,sizeof data,file)!=sizeof data)return 4;
      for(unsigned j=0;j<sizeof data;j++){
        if(input)k->busWrite8(k,0x0e000000+j,data[j]);
        else data[j]=k->busRead8(k,0x0e000000+j);
      }
      if(!input&&fwrite(data,1,sizeof data,file)!=sizeof data)return 5;
      fclose(file);
    }
    else if (!strncmp(a, "shot:", 5)) { FILE *f = fopen(a + 5, "wb"); fprintf(f, "P6 240 160 255\n"); for (int q = 0; q < 240 * 160; q++) { unsigned x = fb[q]; fputc(x & 255, f); fputc(x >> 8 & 255, f); fputc(x >> 16 & 255, f); } fclose(f); }
    else if (!strncmp(a, "set:", 4)) { char *e = strchr(a + 4, '='); *e = 0; k->busWrite32(k, sym(S, a + 4), atoi(e + 1)); }
    else if (!strncmp(a, "secs:", 5)) { int n = atoi(a + 5); for (int q = 0; q < n; q++) { int s0 = k->busRead32(k, sym(S, "g_sec")), f = 0, st = 2, sl = 0; while (f < 9000) { k->runFrame(k); f++; st = k->busRead32(k, sym(S, "g_state")); if ((int)k->busRead32(k, sym(S, "g_load")) > 1) sl++; if ((int)k->busRead32(k, sym(S, "g_sec")) != s0 || st != 2) break; } printf("[sec %d: %.1fs left %d crash %d state %d slow %d] ", s0, f / 60., (int)k->busRead32(k, sym(S, "g_time")) / 60, (int)k->busRead32(k, sym(S, "g_crash")), st, sl); if (st != 2) break; } puts(""); }
    else if (!strncmp(a, "wait:", 5)) { int st = atoi(a + 5), n = 0; while (k->busRead32(k, sym(S, "g_state")) != st && n < 120000) k->runFrame(k), n++; printf("state %d after %d frames\n", st, n); }
    else if (!strncmp(a, "get:", 4)) printf("%s=%d ", a + 4, (int)k->busRead32(k, sym(S, a + 4))); else if (!strcmp(a, "prof")) { unsigned p = sym(S, "g_p"); static const char *N[] = { "tick", "project", "walls", "lines", "regs", "hud", "objects", "wait" }; for (int q = 0; q < 8; q++) printf("%s %d  ", N[q], (int)k->busRead32(k, p + q * 4)); puts(""); } else if (!strncmp(a, "until:", 6)) { int lim = atoi(a + 6), n = 0; for (; n < 5000; n++) { k->runFrame(k); int vb = k->busRead32(k, sym(S, "vbMax")); if (vb > lim) break; } printf("vb over %d after %d frames, pos %d\n", lim, n, (int)k->busRead32(k, sym(S, "g_pos"))); unsigned j = sym(S, "jobs"); for (int q = 0; q < 64; q++) { unsigned nn = k->busRead32(k, j + q * 12 + 8); printf("%x>%x:%u ", (unsigned)k->busRead32(k, j + q * 12), (unsigned)k->busRead32(k, j + q * 12 + 4), nn); } puts(""); }
    else if (!strcmp(a, "reset")) k->reset(k); else if (!strncmp(a, "wav:", 4)) { extern int blip_samples_avail(void *); extern int blip_read_samples(void *, short *, int, int); extern void blip_set_rates(void *, double, double); void *bl = k->getAudioChannel(k, 0), *br = k->getAudioChannel(k, 1); blip_set_rates(bl, 16777216, 18157); blip_set_rates(br, 16777216, 18157); static short sb[4096]; FILE *f = fopen(a + 4, "wb"); for (int q = 0; q < 1200; q++) { k->runFrame(k); int n = blip_samples_avail(bl); if (n > 4096) n = 4096; blip_read_samples(br, sb, n, 0); n = blip_read_samples(bl, sb, n, 0); fwrite(sb, 2, n, f); } fclose(f); }
    else if (!strcmp(a, "nl")) puts(""); else if (!strcmp(a, "stat")) { printf("frames %d slow %d worst %d vblank-end line %d objs %d tiles %d\n", tot, slow, maxl, (int)k->busRead32(k, sym(S, "vbMax")), mo, mt); tot = slow = maxl = mo = mt = 0; } }
  return 0; }
