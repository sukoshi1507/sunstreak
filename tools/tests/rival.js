// Run in the disposable browser profile created by tools/page.mjs.
const verify = (ok, msg) => { if (!ok) throw Error(msg); };
const step = () => { tick(); V.camX = Pl.x * .86; };
const run = () => {
  for (let i=0;i<6000 && G.state!=='result';i++) step();
  verify(G.state==='result','finish');
};
G.sprintSel=0; G.auto=.8;
startBonus(4); run();
const best=sprintBest(0), key=ghostKey(0);
verify(readGhost(0,best),'qualifying ghost');
localStorage.removeItem(key);
startBonus(4); verify(!G.sprint.ghost && G.sprint.best===best,'time only');
run();
verify(!G.sprint.record && G.sprint.frames===best && readGhost(0,best),'restore on tie');
startBonus(4);
for(let i=0;i<1100;i++)step();
const s=G.sprint, original=Pl.pos, d=ghostDistance(s), files={};
verify(Math.abs(Pl.pos-s.start-d)<1,'matching positions');
const labels=[], originalText=text;
text=(label,...args)=>{labels.push(label);return originalText(label,...args)};
for(const offset of [-24,0,24]) {
  Pl.pos=s.start+d+offset; labels.length=0; draw();
  const expected=offset<0?'24 M BEHIND':offset>0?'24 M AHEAD':'EVEN';
  verify(labels.includes(expected),expected);
  files['rival'+offset+'.png']=DEV.url(HD?1:2);
}
Pl.pos=original;s.frames=s.best;
labels.length=0;draw();
verify(labels.includes('RIVAL FINISHED'),'rival finish');
verify(!G.traffic.length && sprintBest(0)===best,'isolated duel');
console.log('Rival OK',W,best);
return {files};
