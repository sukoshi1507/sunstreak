// Q8 steering. Same gate locations and crossing ticks as the SD/HD course.
static const int lanes[12]={160,88,212,255,120,62,184,246,105,166,68,210};
static struct {int x,vx,next,hits,shield,note,flash,trail[32];} river EWRAM;
static void hydroStart(void){
  river.x=160<<8;river.vx=river.next=river.hits=river.shield=river.flash=0;
  for(int j=0;j<32;j++)river.trail[j]=120;
}
static void buoy(int dx,int dy,int island){
  if(river.shield||absi(dx)>25||absi(dy)>19)return;
  int w=island?25:11,h=island?19:14;
  if(dx*dx*h*h+dy*dy*w*w<w*w*h*h){
    river.shield=72;raid.hp--;river.note=-1;river.flash=36;sfx(SFX_bump);
  }
}
static void hydroTick(void){
  if(hit&K_START){G.state=RAID_PAUSE;G.t--;return;}
  int dir=!!(keys&K_R)-!!(keys&K_L);
  river.vx+=(dir*653-river.vx)*(dir?51:82)/256;
  river.x=clampi(river.x+river.vx,27<<8,293<<8);
  int x=river.x>>8;river.trail[G.t&31]=river.x*3>>10;
  if(river.shield)river.shield--;
  if(river.flash)river.flash--;
  for(int j=1;j<12;j++){
    int d=G.t-(180+j*142);
    buoy(x-lanes[j-1],d+73,j%3==2);
    if(j>=5)buoy(x-(lanes[j]<160?260:54),d+57,0);
  }
  int j=river.next;
  if(j<12&&G.t==180+142*j){
    river.next++;river.flash=45;
    river.note=absi(x-lanes[j])<=36-3*(j>>2);
    if(river.note){river.hits++;raid.points+=1000;sfx(river.hits&1?SFX_near:SFX_coin);}
    else sfx(SFX_move);
  }
  if(!raid.hp||G.t>=1800){
    raid.bonus=river.hits/2;G.score+=raid.points;G.time+=60*raid.bonus;
    G.state=REPORT;G.t=0;
  }
}
static void drawHydro(void){
  // Use the HBlank backdrop palette for animated water, with no road layers.
  regs[0]=0x1040;regs[5]=regs[7]=0;
  Line *l=&lines[front^1];
  for(int y=0;y<160;y++){
    int a=(si(y*6-G.t*5)>>10)+4;
    *(u16*)l->pal[y]=skyMix(0x71a1,0x6ea1,a);
  }
  artBegin();
  text("HP",5,6,U_FPINK,0);text(num(raid.hp,1),24,6,U_FWHITE,0);
  center(num(raid.points,5),6,U_FYEL);text(num(30-G.t/60,2),234,6,U_FWHITE,2);
  if(!river.shield||(G.frame&4))icon(BOAT,(river.x*3>>10)-8,118);
  for(int k=1;k<24;k+=3){
    int x=river.trail[(G.t-k)&31],y=127+k+(G.t%3);
    icon(FOAM,x-9-k/2,y);icon(FOAM,x+2+k/2,y);
  }
  for(int j=0;j<12;j++){
    int d=G.t-180-j*142,y=126+d,x=lanes[j]*3/4,r=(36-3*(j>>2))*3/4;
    if(y>=-8&&y<168){
      icon(FLAG,x-r-4,y-4);icon(FLAG,x+r-4,y-4);
      if(j>=river.next)for(int u=x-r+6;u<x+r-4;u+=10)icon(FOAM,u,y-3);
    }
    if(j&&y>=-95&&y<105){
      int a=lanes[j-1]*3/4;
      if(j%3==2)icon(PALM,a-16,y+57);else icon(ORB,a-4,y+69);
      if(j>=5)icon(ORB,(lanes[j]<160?195:40)-4,y+53);
    }
  }
  for(int k=0;k<6;k++){
    int y=((k*39+G.t)%230)-32;
    icon(PALM,-19,y);icon(PALM,227,y-12);
  }
  for(int i=0;i<21;i++)icon(FOAM,(i*109)%220+8,(i*47+G.t)%160);
  if(river.flash)center(river.note<0?"OUCH!":river.note?(river.hits&1?"+1000":"+1000  +1 S"):"MISSED",24,U_FYEL);
}
