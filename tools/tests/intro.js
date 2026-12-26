const check=(v,m)=>{if(!v)throw Error(m)};
const steps=n=>{while(n-->0)tick()};
const files={};
for(const m of [0,1]){
  setMode(m);
  toTitle(); G.sel=0; G.menu=0; press.ok=1; tick();
  check(G.state==='ready' && G.tape,'campaign');
  const start=[G.time,Pl.pos];
  keys.u=1;
  for(let i=0;i<242 && G.state==='ready';i++){
    if(i===14 || i===82){
      pause(); const t=G.backT; steps(70); press.pause=1; tick();
      check(G.state==='ready'&&G.t===t && G.tapeClicked===(i===82),'pause');
    }
    check(Pl.pos===start[1] && G.time===start[0],'moved during countdown');
    draw();
    if([0,31,60,90,120,145,165,180].includes(i)) files[m+'-'+i+'.png']=DEV.url();
    if(i===180)check(!G.tape && !tapeFrame,'normal HUD');
    tick();
  }
  check(G.state==='race' && Pl.v===6 && G.time===start[0],'launch');
  keys.u=0;
  startRun(0,true); steps(12); press.ok=1; tick();
  check(!G.tape && G.tapeClicked && G.t<.3,'skip');
  startRun(0,true); steps(19); pause(); G.menu=2; press.ok=1; tick(); steps(48);
  check(G.state==='title' && !G.tape,'cancel');
  startRun(1,true); check(!G.tape,'resume');
  startSprint(0); check(!G.tape,'sprint');
  for(let i=0;i<5;i++){startBonus(i);check(!G.tape,'arcade');}
}
const synth=SynthCore(32000), L=new Float32Array(128),R=L.slice();
synth.msg({tape:compile(SONGS.s0)});
let peak=0;
for(let i=0;i<500;i++){
  synth.msg({hold:i>=75 && i<125}); synth.render(L,R);
  if(i>=75 && i<125)check(L.every(x=>x===0),'held');
  if(i>200)peak=Math.max(peak,...L.map(Math.abs));
}
check(peak>.005,'audio');
return {files};
