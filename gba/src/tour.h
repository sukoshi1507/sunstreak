// Grand Tour is independent of the classic leaderboard. SRAM bytes 0..67
// retain their old layout. The optional block at 256 has a version and check.
enum { MAP=8, BRIEF, RAID, RAID_PAUSE, REPORT, PODIUM };
static const char *const place[]={"COAST","REDROCK","SAKURA","FROSTBITE","NEON CITY","VOLCANO","ABYSS","COSMIC"};
static const char *const driver[]={"LUZ","TEX","MIKI","FINN","VEX","ROXY","NEMO","NOVA"};
static const u8 limits[]={47,45,44,44,43,43,42,41};
static const u8 models[]={TY_beetle,TY_pickup,TY_coupe,TY_hatch,TY_coupe,TY_pickup,TY_sub,TY_ufo};
static struct {u32 tag, best[8], check;} book;
_Static_assert(sizeof(Save)<=256 && 256+sizeof book<=32768,"SRAM overlap");
static void records(int write){
  volatile u8 *ram=(volatile u8*)0x0e000100;
  u8 *b=(u8*)&book;
  if(!write)for(unsigned i=0;i<sizeof book;i++)b[i]=ram[i];
  u32 h=0x53540401;
  for(int i=0;i<8;i++)h=h*33+book.best[i];
  if(write){
    book.tag=0x53540401;book.check=h;
    for(unsigned i=0;i<sizeof book;i++)ram[i]=b[i];
  }else if(book.tag!=0x53540401||book.check!=h){
    for(int i=0;i<8;i++)book.best[i]=0;
  }
}
typedef struct {int score,near,crash,pass,smash,wins,boosts,drifts,cuts;} Snapshot;
static struct {
  int on,leg,route,side,sign,next,speed,wins,boosts,record;
  int duel,clock,result,rx,rz,front,storm,charge,ready,burn,lock,target;
  Snapshot entry;
  int drifts,cuts;
} tour;
static int preview,showTape,serial;
static u32 flakes;
static void slideReset(void);
static void captureLeg(void){
  slideReset();
  tour.entry=(Snapshot){G.score,G.stN,G.stC,G.stP,G.stS,tour.wins,tour.boosts,tour.drifts,tour.cuts};
  tour.side=tour.sign=tour.duel=tour.clock=tour.result=tour.storm=tour.front=0;
  tour.rx=FX(4);tour.rz=0;
  tour.charge=tour.ready=tour.burn=tour.lock=tour.target=0;
  flakes=1309+G.stage;
}
static void restoreLeg(Snapshot s){
  G.score=s.score;G.stN=s.near;G.stC=s.crash;G.stP=s.pass;G.stS=s.smash;
  tour.wins=s.wins;tour.boosts=s.boosts;tour.drifts=s.drifts;tour.cuts=s.cuts;
}
static void cancelBoost(void){
  if(tour.burn||tour.target)tour.lock=18;
  tour.charge=tour.ready=tour.burn=tour.target=0;
}
static int boostSpeed(int v){
  if(P.brake||P.off||P.spin||!P.gas)cancelBoost();
  if(tour.burn)return clampi(v+FX(22./60),0,FX(92));
  return v>VMAX ? clampi(v-FX(16./60),VMAX,FX(92)):clampi(v,0,VMAX);
}
static void draft(void){
  if(P.crash||P.spin||P.brake||P.off||!P.gas){cancelBoost();return;}
  if(tour.burn){if(!--tour.burn)tour.lock=45;return;}
  if(tour.lock){tour.lock--;return;}
  if(P.v<FX(30)||tour.sign){cancelBoost();return;}
  int gap=FX(56),id=0;
  for(int i=0;i<ncar;i++){
    Car *c=car+i;int d=c->z-P.pos-CARZ,x=P.x-c->x;
    if(tour.ready){
      if(c->id!=tour.target)continue;
      if(!--tour.ready||d<-FX(1)||d>FX(65)||c->hit){cancelBoost();return;}
      if(absi(x)>c->w+FX(1.05)&&sgn(x)*P.st>FX(.15)){
        tour.charge=tour.ready=tour.target=0;tour.burn=108;tour.boosts++;sfx(SFX_near);
      }
      return;
    }
    if(!c->hit&&!c->passed&&d>=FX(6)&&d<gap&&absi(x)<=FX(1.35)){gap=d;id=c->id;}
  }
  if(tour.ready){cancelBoost();return;}
  if(id!=tour.target){tour.target=id;tour.charge=0;}
  if(id&&++tour.charge==30){tour.ready=84;sfx(SFX_sel);}
}
// Locations in percent of the 12,960 m leg. Separate RNG for particles.
static void conditions(int m){
  static const u8 peaks[][2]={{20,66},{26,73},{16,69},{23,79},{18,63},{28,76},{19,71},{25,65}};
  int a=absi(m*100-peaks[G.stage][0]*12960)/1215;
  int b=absi(m*100-peaks[G.stage][1]*12960)/1296;
  int d=a<b?a:b;
  tour.front=clampi((160-d)/5,0,16);
  tour.storm=clampi((110-d)/6,0,16);
}
static int wxRandom(int lo,int hi){
  flakes=flakes*1664525u+1013904223u;
  return lo+((flakes>>16)*(hi-lo)>>16);
}
static void duel(int m){
  if(tour.result)tour.result--;
  if(m<1000||tour.duel>1)return;
  int limit=60*limits[G.stage];
  if(!tour.duel)tour.duel=1;else tour.clock++;
  // Two bursts per run, reaching the finish at exactly the driver's limit.
  int phase=tour.clock*512/limit;
  int dist=1048+2952*tour.clock/limit-(si(phase)>>8);
  tour.rz=((START+G.stage*3*SEC_LEN)<<14)+dist*4096;
  int lane=((tour.clock/205+G.stage)%3)-1;
  tour.rx+=clampi(lane*FX(4)-tour.rx,-FX(.085),FX(.085));
  if(m>=4000||tour.clock>=limit){
    tour.result=120;tour.duel=3;
    if(m>=4000&&tour.clock<limit){tour.duel=2;tour.wins++;G.score+=25000;sfx(SFX_coin);}
  }
}
static void tourTick(void);
static void tourScreen(void);
static void tourInput(void);
static void tourHud(int tunnel);
static void cassette(void);
static void retryLeg(void);
static void openMap(void);

#include "slide.h"
