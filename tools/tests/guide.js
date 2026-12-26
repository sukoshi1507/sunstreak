// Use only in tools/page.mjs's disposable browser profile.
setMode(1);
const files={};
const capture=name=>{draw();files[name+'.png']=DEV.url(1);};
const steps=n=>{while(n--){tick();V.camX=Pl.x*.86;}};
toTitle();G.t=2;capture('title');
startRun(0,true);steps(12);capture('tape');
G.auto=1;steps(570);capture('coast');
startBonus(0);steps(600);capture('sunset');
startBonus(1);steps(1800);capture('neon');
startBonus(2);setState('race');G.auto=0;Pl.v=63;keys.u=1;
steps(90);capture('convoy');keys.u=0;
startBonus(3);G.auto=1;steps(582);capture('sun');
G.sprintSel=0;startBonus(4);G.auto=.8;
for(let n=0;n<6000&&G.state!=='result';n++)steps(1);
if(!readGhost(0,sprintBest(0)))throw Error('missing ghost');
startBonus(4);G.auto=1;steps(740);Pl.pos-=12;steps(60);capture('rival');
startSprint(3);G.auto=1;steps(1230);capture('sprint');
toTitle();G.menu=7;G.t=2;press.ok=1;steps(1);G.preview=5;capture('tour');
startTour();G.tape=false;setState('race');G.t=25;G.traffic=[];G.actors=[];Pl.v=70;
Pl.pos=G.tour.racer.start+65-CARZ;
G.tour.racer.frames=30;
steps(1);capture('duel');
G.section=2;Pl.pos=secStart(3)*SEG-CARZ-42;Pl.x=-2;G.traffic=[];G.actors=[];
steps(1);capture('fork');
G.tour.next=3;tourBonus(0);capture('flight');
startTour();G.tape=false;setState('race');G.t=18;G.banner=0;
G.traffic.length=0;G.auto=0;
Pl.v=76;Pl.gear=5;Pl.shift=0;Pl.slope=0;
keys.u=1;keys.d=keys.r=0;
spawn(52+CARZ);Object.assign(G.traffic[0],{lane:0,x:0,v:42,wait:60});
function adv(n){while(n--){tick();draw();}}
adv(31);keys.r=1;adv(23);keys.r=0;adv(42);capture('turbo');
for(let st=3;st<4;st++){
  resetRun(st,0);setState('race');G.t=40;G.time=154;G.tour.leg=0;tourBeginLeg();G.banner=0;
  Pl.v=72;Pl.pos=G.tour.climate.start+tourClimates[st][7]*3*SEC_LEN*SEG-CARZ;
  G.evI=T.ev.findIndex(e=>e.seg*SEG>Pl.pos);
  G.auto=1;adv(32);capture('storm'+st);
}
startTour();G.tape=false;setState('race');G.t=30;G.banner=G.auto=0;
G.traffic.length=0;Pl.v=68;Pl.gear=5;Pl.shift=0;Pl.x=Pl.st=0;
keys.u=0;keys.d=keys.r=1;adv(16);capture('drift');
keys.u=1;keys.d=keys.r=0;adv(55);
G.section=1;Pl.pos=G.tour.climate.start+5960-CARZ;Pl.x=-4.8;adv(3);capture('pass');
Pl.pos=G.tour.climate.start+7900-CARZ;Pl.x=0;adv(15);capture('night');
G.tour.leg=2;G.tour.next=5;tourBonus(2);interludeTick({ok:1});adv(135);capture('hydro');
return {files};
