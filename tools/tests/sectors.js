const check=(v,m)=>{if(!v)throw Error(m)};
const files={}, frame=(s)=>{draw();files[(HD?'hd-':'sd-')+s+'.png']=DEV.url(HD?1:2);};
const run=(name,slow)=>{
  startBonus(4);G.auto=.8;
  const s=G.sprint;
  let seen=0;
  for(let i=0;i<6200 && G.state!=='result';i++){
    if(slow && s.frames===500) Pl.v=30;
    tick();V.camX=Pl.x*.86;
    if(s.sectors.length!==seen){
      seen=s.sectors.length;
      frame(name+seen);
      if(seen===1 && name==='duel'){
        const before=s.frames;
        press.pause=1;tick();for(let j=0;j<20;j++)tick();press.pause=1;tick();
        check(before===s.frames,'pause');
      }
    }
  }
  check(G.state==='result' && seen===3,'three sectors '+name);
  check(s.sectors.reduce((a,v)=>a+v.elapsed,0)===s.frames,'elapsed sum');
  if(s.ghost)check(s.sectors.reduce((a,v)=>a+v.diff,0)===s.frames-s.best,'gap sum');
  return s;
};
G.sprintSel=0;
const first=run('first',false);
check(first.sectors.every(v=>v.diff===null),'qualification');
const duel=run('duel',false);
check(duel.sectors.every(v=>v.diff===0),'identical replay');
const late=run('late',true);
check(late.sectors[0].diff>0,'lost time');
check(sprintBest(0)===first.frames,'best retained');
G.sprintSel=1;
const target=run('slowTarget',true);
const win=run('win',false);
check(win.record && win.sectors[0].diff<0 && win.frames<target.frames,'gain');
check(readGhost(1,win.frames) && sprintBest(0)===first.frames,'independent records');
console.log('Sectors OK',W,JSON.stringify(late.sectors));
return {files};
