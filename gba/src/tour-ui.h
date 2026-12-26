#include "../build/tour-art.h"
// A single transfer per distinct sprite per frame, even in a full volley.
static int artBank, artTiles[14];
static void artBegin(void){
  artBank=npal++;
  palKey[artBank]=65535;
  for(int i=0;i<16;i++)objPal[artBank*16+i]=neon[i];
  for(int i=0;i<14;i++)artTiles[i]=-1;
}
enum {DECK,TAPE,HAND,JET,DRONE,MOTHER,SHOT,ORB,BOAT,PALM,FLAG,FOAM,LUNA,STAR};
static void icon(int i,int x,int y){
  static const u32 *const tiles[]={deck,tape,hand,jet,drone,mother,shot,orb,boat,palm,flag,foam,luna,star};
  static const u8 count[]={32,32,16,4,4,16,1,1,4,16,1,1,4,1}, size[]={3,3,2,1,1,2,0,0,1,2,0,0,1,0};
  if(nobj>=128||njobs>=60||x>=240||y>=160)return;
  if(artTiles[i]<0){
    if(ntile+count[i]>512)return;
    artTiles[i]=(front^1)*512+ntile;ntile+=count[i];
    job(tiles[i],VRAM+0x10000+artTiles[i]*32,count[i]*32);
  }
  u16 *o=oamBuf+4*nobj++;
  o[0]=(y&255)|(i<2?0x4000:0);o[1]=(x&511)|(size[i]<<14);
  o[2]=artTiles[i]|(artBank<<12);
}
static void center(const char *s,int y,int f){text(s,120,y,f,1);}
static void cassette(void){
  int t=G.t,k=clampi(t-30,0,45);
  artBegin();
  center("AZURE BREEZE",19,U_FYEL);
  if(t<82){
    int y=100-k*52/45;
    icon(HAND,133,y+12);icon(TAPE,88,y);
  }else{
    center("PLAY  01",85,U_FCYAN);
    for(int i=0;i<9;i++)text("|",96+i*6,110-((si(t*9+i*27)+4096)>>10),i<6?U_FCYAN:U_FPINK,0);
  }
  icon(DECK,88,44);
  center("A  GRID",141,U_FWHITE);
}
static void openMap(void){G.state=MAP;G.t=preview=0;sfx(SFX_sel);}
static int path(int route,int leg){return leg==4?7:leg?2*leg-1+((route>>(3-leg))&1):0;}
static void tourHud(int tunnel){
  if(slide.night>=7&&!tunnel){artBegin();icon(LUNA,64,26);for(int i=0;i<6;i++)icon(STAR,38+i*30,(i*19)%28+19);}
  if(slide.kick||slide.charge)center(slide.kick?"SLINGSHOT":slide.charge>=12?"GAS!":"DRIFT",107,U_FYEL);
  if(slide.notice)center("SECRET PASS +420 M",46,U_FYEL);
  else if(!slide.used&&slide.left<320&&slide.left>0){
    int d=cutSide();
    text(d<0?"<< ?":"? >>",d<0?32:208,48,P.x*d>=mul(half,FX(.6))?U_FYEL:U_FCYAN,1);
  }
  if(tour.sign){
    for(int i=0;i<2;i++){
      int f=i==tour.side?U_FYEL:U_FWHITE,x=i?179:61;
      text(place[1+2*tour.leg+i],x,39,f,1);
      text(i?"50000 >":"< +5 SEC",x,50,f,1);
    }
    return;
  }
  static const char *const storms[]={"SQUALL","SAND","PETALS","BLIZZARD","RAIN","ASH","CURRENT","IONS"};
  if(tour.front&&!tunnel)text(tour.storm?storms[G.stage]:"MIST",6,32,U_FCYAN,0);
  if(tour.duel==1){
    text(driver[G.stage],234,26,U_FYEL,2);
    int d=(tour.rz-P.pos-CARZ)>>12;
    char *p=cat(buf,d<0?"LEAD ":"GAP ");cat(p,num(absi(d),1));text(buf,234,36,U_FWHITE,2);
  }else if(tour.result)center(tour.duel==2?"WIN +25000":"RIVAL WINS",42,U_FYEL);
  int f=tour.ready?U_FYEL:tour.burn?U_FPINK:U_FCYAN;
  text(tour.ready?"PULL OUT!":tour.burn?"TURBO!":tour.charge?"DRAFT":"TURBO",234,135,f,2);
  int bars=tour.burn?(tour.burn+11)/12:tour.charge/3;
  for(int i=0;i<10;i++)text(i<bars?"|":".",182+5*i,146,f,0);
}
typedef struct {int x,y,vx,vy,live;} Shot;
static struct {
  int x,y,hp,inv,points,boss,bx,bonus,win;
  Shot ships[7],lasers[8],enemy[14];
} raid EWRAM;
static void fire(Shot *s,int n,int x,int y,int vx,int vy){
  for(int i=0;i<n;i++)if(!s[i].live){s[i]=(Shot){x,y,vx,vy,1};return;}
}
static int moveShot(Shot *s){
  if(!s->live)return 0;
  s->x+=s->vx;s->y+=s->vy;
  return s->live=s->x>-10&&s->x<250&&s->y>-10&&s->y<170;
}
static void damage(void){
  if(!raid.inv){raid.hp--;raid.inv=80;sfx(SFX_bump);}
}
#include "hydro.h"
static void raidTick(void){
  int t=G.t,hard=tour.leg==3;
  if(hit&K_START){G.state=RAID_PAUSE;return;}
  raid.x=clampi(raid.x+3*((!!(keys&K_R))-(!!(keys&K_L))),9,231);
  raid.y=clampi(raid.y+2*((!!(keys&K_D))-(!!(keys&K_U))),58,150);
  if(raid.inv)raid.inv--;
  if((keys&K_A)&&t%7==0)fire(raid.lasers,8,raid.x,raid.y-9,0,-5);
  if(t<1600&&t%(hard?32:40)==1){
    int x=22+((t*37)%196);
    fire(raid.ships,7,x,-6,x<120?1:-1,1+hard);
  }
  for(int i=0;i<7;i++){
    Shot *s=&raid.ships[i];if(!moveShot(s))continue;
    if((t+i*13)%42==0)s->vx=-s->vx;
    if((t+i*17)%90==0&&s->y<110)fire(raid.enemy,14,s->x,s->y,sgn(raid.x-s->x),2);
    if(absi(s->x-raid.x)<12&&absi(s->y-raid.y)<11){s->live=0;damage();}
  }
  if(t==1680)raid.boss=18+hard*6;
  if(raid.boss){
    raid.bx=120+(si(t>>1)>>6);
    if(t%(hard?36:50)==0)for(int j=-1;j<2;j++)fire(raid.enemy,14,raid.bx,48,j,2);
  }
  for(int i=0;i<14;i++){
    Shot *s=&raid.enemy[i];if(moveShot(s)&&absi(s->x-raid.x)<7&&absi(s->y-raid.y)<8){damage();s->live=0;}
  }
  for(int i=0;i<8;i++){
    Shot *s=&raid.lasers[i];if(!moveShot(s))continue;
    if(raid.boss&&absi(s->x-raid.bx)<17&&absi(s->y-36)<14){
      s->live=0;raid.points+=200;
      if(!--raid.boss){raid.win=1;raid.points+=8000;sfx(SFX_boom);}
    }
    for(int j=0;j<7&&s->live;j++){
      Shot *e=&raid.ships[j];if(e->live&&absi(s->x-e->x)<10&&absi(s->y-e->y)<10){
        s->live=e->live=0;raid.points+=1200;sfx(SFX_smash);
      }
    }
  }
  if(raid.win||raid.hp<=0||t>=2280){
    raid.bonus=clampi(raid.points/4000,0,10)+2*raid.win;
    G.score+=raid.points;G.time+=60*raid.bonus;G.state=REPORT;G.t=0;
  }
}
static void drawRaid(void){
  artBegin();
  text("HP",5,6,U_FPINK,0);text(num(raid.hp,1),24,6,U_FWHITE,0);
  center(num(raid.points,6),6,U_FYEL);text(num(38-G.t/60,2),234,6,U_FCYAN,2);
  if(!raid.inv||(G.frame&4))icon(JET,raid.x-8,raid.y-8);
  if(raid.boss)icon(MOTHER,raid.bx-16,20);
  for(int i=0;i<7;i++)if(raid.ships[i].live)icon(DRONE,raid.ships[i].x-8,raid.ships[i].y-8);
  for(int i=0;i<8;i++)if(raid.lasers[i].live)icon(SHOT,raid.lasers[i].x-4,raid.lasers[i].y-4);
  for(int i=0;i<14;i++)if(raid.enemy[i].live)icon(ORB,raid.enemy[i].x-4,raid.enemy[i].y-4);
}
static void tourScreen(void){
  if(G.state==RAID){if(tour.leg==2)drawHydro();else drawRaid();return;}
  if(G.state==MAP||G.state==PODIUM){
    int done=G.state==PODIUM,r=done?tour.route:preview;
    center(done?(tour.record?"NEW RECORD":"TOUR CLEAR"):"GRAND TOUR",12,U_FYEL);
    center(num(r+1,2),29,U_FPINK);
    for(int i=0;i<5;i++)center(place[path(r,i)],44+i*12,i%4?U_FWHITE:U_FCYAN);
    if(done){
      text("WINS",40,108,U_FCYAN,0);text(num(tour.wins,1),80,108,U_FWHITE,0);
      text("TURBO",134,108,U_FCYAN,0);text(num(tour.boosts,1),198,108,U_FWHITE,2);
      text("DRIFT",40,119,U_FCYAN,0);text(num(tour.drifts,1),80,119,U_FWHITE,0);
      text("CUTS",134,119,U_FCYAN,0);text(num(tour.cuts,1),198,119,U_FWHITE,2);
      center(num(G.score,8),132,U_FYEL);center("A  TITLE",144,U_FWHITE);
    }else{
      center("< PREVIEW >",109,U_FYEL);
      text("BEST",72,124,U_FCYAN,0);text(num(book.best[r],8),166,124,U_FWHITE,2);
      center("A  DRIVE    B  BACK",144,U_FWHITE);
    }
    return;
  }
  center(tour.leg==2?"HYDRO RUSH":tour.leg==1?"SUNSET RAID":"NEON RAID",28,U_FYEL);
  if(G.state==BRIEF){
    if(tour.leg==2){
      center("STEER BETWEEN FLAGS",57,U_FWHITE);
      center("AVOID BUOYS AND ISLANDS",73,U_FWHITE);
      center("2 GATES  +1 SEC",96,U_FCYAN);
      center("A  RACE    B  SKIP",130,U_FYEL);return;
    }
    center("D PAD  MOVE",61,U_FWHITE);center("HOLD A  FIRE",75,U_FWHITE);
    center("4000 PTS  +1 SEC",99,U_FCYAN);center("A  FLY    B  SKIP",130,U_FYEL);
  }else if(G.state==RAID_PAUSE){
    center("PAUSED",60,U_FWHITE);center("START  RESUME",92,U_FCYAN);center("B  SKIP BONUS",112,U_FPINK);
  }else{
    center(tour.leg==2?(raid.hp?"FINISH":"WASHOUT"):raid.win?"BOSS DOWN":"RAID OVER",56,U_FCYAN);
    center(num(raid.points,6),76,U_FWHITE);
    cat(cat(cat(buf,"+"),num(raid.bonus,1))," SEC");center(buf,93,U_FYEL);center("A  DRIVE",130,U_FWHITE);
  }
}
static void retryLeg(void){
  startRun(G.stage);restoreLeg(tour.entry);captureLeg();
}
static void nextLeg(void){
  int time=G.time;
  Snapshot s={G.score,G.stN,G.stC,G.stP,G.stS,tour.wins,tour.boosts,tour.drifts,tour.cuts};
  resetRun(tour.next,0);restoreLeg(s);tour.leg++;captureLeg();
  G.time=time+TIMES[G.section]*60;G.state=RACE;G.t=120;
  P.v=tour.speed;P.gear=P.v>FX(50)?4:2;
  G.flash=24;G.banner=250;song(G.stage);voice(VOX_s1+G.stage,0);
}
static void tourTick(void){
  int m=((P.pos+CARZ)>>12)-(START+G.stage*3*SEC_LEN)*4;
  duel(m);conditions(m);dayPhase(m);secretPass(m);
  int left=3*SEC_LEN*4-m;
  if(left<=500&&tour.leg<3){
    if(!tour.sign)sfx(SFX_b1);
    tour.sign=1;if(absi(P.x)>FX(.35))tour.side=P.x>0;
  }
  draft();
  if(left>0){
    if(segAt(P.pos+CARZ)>=START+(G.section+1)*SEC_LEN)gate(G.section+1);
    return;
  }
  if(tour.leg==4){
    G.score+=G.time/60*20000+(G.stC?0:500000);
    tour.record=(u32)G.score>book.best[tour.route];
    if(tour.record){book.best[tour.route]=G.score;records(1);}
    G.state=PODIUM;G.t=0;engine(0);song(9);voice(VOX_goal,0);return;
  }
  tour.speed=clampi(P.v,FX(20),VMAX);
  G.score+=G.time/60*2000+20000;
  if(tour.leg<3){
    tour.route=tour.route*2+tour.side;tour.next=1+2*tour.leg+tour.side;
    if(tour.side)G.score+=50000;else G.time+=300;
  }else tour.next=7;
  sfx(SFX_check);
  if(tour.leg>=1&&tour.leg<=3){G.state=BRIEF;G.t=0;G.bannerWait=0;engine(0);}
  else nextLeg();
}
static void tourInput(void){
  switch(G.state){
    case MAP:
      if(hit&(K_L|K_R)){preview=(preview+(hit&K_R?1:7))&7;sfx(SFX_move);}
      if(hit&K_B)toTitle();
      else if(hit&(K_START|K_A)){
        tour.on=1;tour.leg=tour.route=tour.wins=tour.boosts=tour.drifts=tour.cuts=0;
        startRun(0);captureLeg();sfx(SFX_coin);
      }
      break;
    case BRIEF:
      if(hit&K_B)nextLeg();
      else if(hit&(K_START|K_A)){
        for(unsigned i=0;i<sizeof raid;i++)((u8*)&raid)[i]=0;
        if(tour.leg==2)hydroStart();raid.hp=3;raid.x=120;raid.y=132;G.state=RAID;G.t=0;sfx(SFX_coin);
      }
      break;
    case RAID:if(tour.leg==2)hydroTick();else raidTick();break;
    case RAID_PAUSE:
      G.t--;if(hit&K_B)nextLeg();else if(hit&K_START)G.state=RAID;
      break;
    case REPORT:if((hit&(K_A|K_START))||G.t>200)nextLeg();break;
    case PODIUM:if(G.t>30&&(hit&(K_A|K_B|K_START)))toTitle();break;
  }
}
// Recolour the scanline sky, leaving the foreground and HUD intact.
static const u16 *stormSky(const u16 *base,int hidden){
  static u16 changed[96] EWRAM;
  static const u16 *prev;static int last;
  static const u16 tint[]={0x48c6,0x2172,0x59d9,0x7f39,0x30a4,0x1830,0x3901,0x50ac};
  if(!tour.on||hidden||G.state!=RACE)return base;
  int phase=tour.front+32*slide.night+1024*slide.warm+32768*slide.day;
  if(base!=prev||last!=phase){
    prev=base;last=phase;
    for(int i=0;i<96;i++){
      u16 c=skyMix(base[i],slide.day?(i<25?0x37bf:0x7972):(i<25?0x161f:0x58d9),slide.warm*3/4);
      c=skyMix(c,i<12?0x4d49:0x3043,slide.night*7/8);
      changed[i]=skyMix(c,tint[G.stage],tour.sign?0:tour.front/2);
    }
  }
  return changed;
}
