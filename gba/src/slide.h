// Fixed-point counterpart of src/10_slide.js. A drift has an eight-tick
// throttle grace period and cannot stack with the slipstream boost.
static struct {int charge,dir,kick,lock,grace,used,notice,left,day,night,warm;} slide;
static void slideReset(void){
  slide.charge=slide.dir=slide.kick=slide.lock=slide.grace=0;
  slide.used=slide.notice=slide.day=slide.night=slide.warm=0;slide.left=6200;
}
static void slideCancel(void){
  slide.charge=slide.kick=slide.grace=slide.dir=0;slide.lock=30;
}
static int slideDrive(int ax){
  if(slide.lock)slide.lock--;
  int dir=sgn(ax);
  if(P.off||P.spin||P.crash||P.h>FX(.2)){slideCancel();return ax;}
  if(slide.kick){
    if(!P.gas||P.brake||tour.burn)slideCancel();
    else {P.v=clampi(P.v+FX(25./60),0,FX(86));slide.kick--;}
  }else if(!slide.lock){
    if(P.brake&&dir&&P.v>=FX(40)){
      if(dir!=slide.dir)slide.charge=0;
      slide.dir=dir;slide.grace=8;
      if(++slide.charge==12)sfx(SFX_sel);
    }else if(slide.charge){
      if(!P.brake&&P.gas&&slide.charge>=12&&P.v>=FX(36)){
        slide.kick=48;slide.lock=96;slide.charge=slide.grace=0;
        tour.drifts++;sfx(SFX_near);
      }else if(--slide.grace<=0||P.brake)slideCancel();
    }
  }
  return slide.charge?mul(ax,FX(.78))+slide.dir*FX(.38):ax;
}
static int cutSide(void){
  static const s8 side[]={-1,1,-1,1,1,-1,1,-1};
  return side[G.stage];
}
static void secretPass(int m){
  if(slide.notice)slide.notice--;
  if(P.crash||P.spin)slideCancel();
  int previous=slide.left;
  slide.left=6200-m;
  if(slide.used||slide.left>0||previous<=0)return;
  slide.used=1;
  if(slide.left < -3||P.off||P.spin||P.crash||P.x*cutSide()<mul(half,FX(.6))||absi(P.x)>half)return;
  P.pos+=FX(420);P.x=P.st=P.vy=P.h=P.vh=0;
  ncar=0;for(int i=0;i<28;i++)act[i].live=0;
  while(G.evI<NEV&&((int)EVS[G.evI].seg<<14)<P.pos+FX(60))G.evI++;
  cancelBoost();slideCancel();G.flash=14;G.shake=0;slide.notice=90;
  tour.cuts++;sfx(SFX_coin);
}
// Distance rather than wall clock keeps the lighting deterministic on retries.
static void dayPhase(int m){
  int p=clampi(m*1000/12960,0,1000);
  slide.night=clampi((p-360)*16/150,0,16)-clampi((p-720)*16/150,0,16);
  slide.warm=p<600?clampi(16-absi(p-340)/10,0,16):
    clampi((p-740)*16/140,0,16)-clampi((p-890)*16/110,0,16);
  slide.day=p<500?0:1;
}
static u16 skyMix(u32 c,u32 v,int a){
  u32 p=(c|(c<<16))&0x03e07c1f,q=(v|(v<<16))&0x03e07c1f;
  c=((p*(16-a)+q*a)>>4)&0x03e07c1f;
  return c|(c>>16);
}
