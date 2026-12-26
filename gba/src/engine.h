#pragma once
#include "gba.h"
#define DRAWN 64
typedef struct { u32 scr[161][2]; u32 pal[161][8]; } Line;
typedef struct { const s8 *d; u32 n, pos, step, ipos; s16 vol; u8 loop; u8 wait; } Chan;
typedef struct { const void *s; void *d; u32 n; } Job;
typedef struct { int X, Y, s, wx, wy; const u16 *pal; s16 clip; u8 tun; } Seg; // X, Y in 1/256 pixel, s = pixels per metre (Q12)
typedef struct { int hor, voids, ceil; u32 camz; const u16 *zlut, *sky; const u8 *fog; u16 fogc; } RoadCtx;
extern Line lines[2]; extern volatile int front, frameReady, vbMax; extern volatile u32 vblanks; extern s8 abuf[]; extern Chan chan[4]; extern int masterMus, masterSfx, njobs, bgPalDirty, roadTop; extern Job jobs[64]; extern u16 regs[8], oamBuf[], objPal[], bgPalBuf[], sceneScroll[4]; extern Seg segs[];
void isr(void) __attribute__((long_call)); void buildLines(const RoadCtx *) __attribute__((long_call));
u32 idiv_(u32 a, u32 b) __attribute__((long_call));
