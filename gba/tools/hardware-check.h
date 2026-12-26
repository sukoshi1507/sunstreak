// Diagnostic ROM only. Exercise the real menus, physics, timers and route
// transitions. Shorten straight-line driving by jumping within each leg.
static int qaDino,qaLost;
static int qaTick,qaSide,qaMiss,qaFrames,qaDone,qaMask,qaBoost,qaRaids,qaFail,qaWeather,qaNight,qaSlide,qaCuts,qaHydro;
static u32 qaKeys(void){
  static int lastState=-1,lastLeg=-1;
  if(G.state!=lastState||tour.leg!=lastLeg){qaTick=0;lastState=G.state;lastLeg=tour.leg;}
  int t=++qaTick;
  if(qaDone)return 0;
  if(G.state==TITLE){if(t==50)return K_D;if(t==90)return K_A;}
  if(G.state==MAP && t==50)return K_A;
  if(G.state==READY)return K_A;
  if(G.state==RACE){
    if(t==1){
      qaMask|=1<<G.stage;G.banner=G.bannerWait=0;
      if(G.stage==0){
        ncar=0;spawn(FX(52)+CARZ);
        car[0].lane=car[0].x=0;car[0].v=FX(42);car[0].wait=90;
        P.v=FX(76);P.gear=5;P.st=P.x=0;
      }
    }
    // Sustain full-speed traffic and ash before the normal route checks.
    if(G.stage==5 && t>=2){
      if(t<=3601){
        if(t==2)P.v=VMAX;
        g_auto=1;
        return K_A;
      }
      g_auto=0;t-=3600;
    }
    if(t==100&&G.stage==0&&P.v==FX(92))qaBoost++;
    if(t==120){
      static const int peak[]={20,26,16,23,18,28,19,25};
      g_warp=START+G.stage*3240+peak[G.stage]*3240/100;P.v=FX(74);P.x=P.st=0;
    }
    if(t==128&&tour.storm==16)qaWeather++;
    if(t==134&&G.stage==0){P.x=P.st=0;P.v=FX(67);ncar=0;slide.lock=0;}
    if(G.stage==0&&t>=134&&t<152)return K_B|K_R;
    if(t==155&&G.stage==0&&slide.kick)qaSlide++;
    if(t==160){
      g_warp=START+G.stage*3240+1548;P.v=VMAX;P.x=mul(half,FX(.75))*cutSide();P.st=0;
      slide.used=0;slide.left=8;
    }
    if(t==174&&slide.notice)qaCuts++;
    if(t==180){g_warp=START+G.stage*3240+2000;P.v=VMAX;P.x=P.st=0;}
    if(t==200&&slide.night==16)qaNight++;
    if(t==240){
      g_warp=START+(G.stage+1)*3240-12;P.v=VMAX;P.x=qaSide?FX(3):-FX(3);P.st=0;
    }
    return K_A|((G.stage==0&&t>=32&&t<55)?K_R:0);
  }
  if(G.state==BRIEF&&t==45)return qaSide&&tour.leg==1?K_B:K_A;
  if(G.state==RAID){
    if(tour.leg==2){
      if(qaSide&&t==64)return K_START;
      if(t==200&&river.hits==1)qaHydro++;
      if(t==370)G.t=1799;
      return t>197&&t<225?K_L:0;
    }
    if(qaSide&&t==64)return K_START;
    if(t==110){G.t=1679;raid.hp=3;}
    if(t==260)G.t=2279;
    return K_A;
  }
  if(G.state==RAID_PAUSE&&t==45)return K_B;
  if(G.state==REPORT&&t==50){qaRaids++;return K_A;}
  if(G.state==PODIUM&&t==60){
    if(tour.route!=(qaSide?7:0)||!book.best[tour.route])qaFail++;
    if(!qaSide){qaSide=1;return K_A;}
    records(0);
    if(qaDino!=3600||qaLost||!book.best[0]||!book.best[7]||qaBoost!=2||qaWeather!=10||qaRaids!=3||qaNight!=10||qaCuts!=10||qaSlide!=2||qaHydro!=1||qaMask!=255)qaFail++;
    qaDone=1;
  }
  return 0;
}
static void qaResult(void){
  center(qaFail?"CHECK FAILED":"GBA TEST OK",18,U_FYEL);
  const char *names[]={"DINO","DINO LOST","CUTS","HYDRO","FRAMES","MISSED"};
  int v[]={qaDino,qaLost,qaCuts,qaHydro,qaFrames,qaMiss};
  for(int i=0;i<6;i++){text(names[i],45,42+i*16,U_FCYAN,0);text(num(v[i],1),190,42+i*16,U_FWHITE,2);}
}
