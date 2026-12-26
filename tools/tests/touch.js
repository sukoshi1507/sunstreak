// Exercise the same handlers as a finger, with real canvas coordinates.
const check=(v,m)=>{if(!v)throw Error(m)};
const input=(type,x,y)=>{
  const b=cv.getBoundingClientRect();
  const pt={clientX:b.left+x*b.width,clientY:b.top+y*b.height};
  screenTouch({type,touches:type==='touchend'?[]:[pt],changedTouches:[pt],preventDefault(){}});
  tick();
};
const tap=(x,y)=>{input('touchstart',x,y);input('touchend',x,y);};
for(const hd of [0,1]) for(const crt of [0,1]){
  store.d.crt=crt;
  setMode(hd); layout(); toTitle(); G.arcade=0;
  const rect=cv.getBoundingClientRect();
  check(rect.width<=innerWidth+1&&rect.height<=innerHeight+1,'canvas fit');
  tap(.8,.86);check(G.menu===6 && G.arcade===1,'bonus right');
  tap(.5,.86);check(G.state==='flight','launch');
  for(let i=0;i<100;i++)tick();
  const a=G.flight.x,b=G.flight.y;
  input('touchstart',.12,.52);check(G.flight.x<a && G.flight.y===b,'flight left');
  input('touchmove',.87,.2);check(G.flight.y<b,'flight up');
  input('touchmove',.5,.87);check(G.flight.y===b,'flight down');
  input('touchend',.5,.87);check(!touch.on&&!touch.g&&!touch.b,'release');
  tap(.5,.06);check(G.state==='pause','pause');
  tap(.5,.56);check(G.state==='flight','resume');
  tap(.5,.06);tap(.5,.7);check(G.state==='title','quit');
  tap(.5,.53);check(G.sprint&&G.state==='ready','sprint');
  input('touchstart',.15,.5);check(touch.l&&touch.on,'steer');
  lose();check(!touch.on&&!touch.l&&G.state==='pause','blur');
  tap(.5,.7);check(G.state==='title','back');
  tap(.5,.805);check(G.state==='routeMap','Grand Tour');
  tap(.84,.45);check(G.preview===1,'route preview');
  tap(.7,.88);check(G.state==='title','map back');
  tap(.5,.805);tap(.31,.88);check(G.tour&&G.tape,'tour start');
  tap(.95,.05);check(!G.tape,'skip tape');
  tap(.5,.06);tap(.5,.7);check(!G.tour&&G.state==='title','tour exit');
  startBonus(0);finishBonus();tap(.7,.8);check(G.state==='title'&&G.menu===6,'results menu');
}
return 'Touch OK';
