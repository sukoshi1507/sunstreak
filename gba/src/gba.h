#pragma once
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef signed char s8; typedef short s16; typedef int s32; typedef long long s64;
#define R16(a) (*(volatile u16*)(0x04000000 + (a)))
#define R32(a) (*(volatile u32*)(0x04000000 + (a)))
#define VRAM 0x06000000
#define PALRAM 0x05000000
#define OAM 0x07000000
#define IWRAM_CODE __attribute__((section(".iwram.text"), long_call, target("arm"), noinline))
#define EWRAM __attribute__((section(".ewram")))
typedef struct { u32 tile, piece; u16 nt, np; s16 w, h; } Frame;
typedef struct { s16 x, y; u16 a; u16 t; } Piece;
typedef struct { u16 first, n, pal, wm, r, fl, len, pad; } Spr;
#define FX(f) ((int)((f) * 4096.0 + ((f) < 0 ? -.5 : .5)))
static inline int mul(int a, int b) { return (int)(((s64)a * b) >> 12); }
static inline int clampi(int v, int a, int b) { return v < a ? a : v > b ? b : v; }
static inline int absi(int v) { return v < 0 ? -v : v; }
static inline int sgn(int v) { return v < 0 ? -1 : 1; }
#define DTM(v) (((v) * 273) >> 14) /* v / 60 */
