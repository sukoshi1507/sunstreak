const check=(v,m)=>{if(!v) throw Error(m);};
const files={}, frame=(s)=>{draw();files[(HD?'hd-':'sd-')+s+'.png']=DEV.url(HD?1:2);};
const save=JSON.stringify([store.d.reached,store.d.scores]);
const tap=k=>{press[k]=1;tick();};
toTitle(); G.t=2; tap('u'); check(G.menu===6,'bonus menu');frame('bonus');
for (const mode of [0,1,2,3,4]) {
  check((G.arcade||0)===mode,'selection '+mode);
  tap('ok');
  if (mode>=2) G.auto=1;
  let count=0;
  while (!['result','bonusResult'].includes(G.state) && count<6500) {
    tick(); V.camX=Pl.x*.86;
    if (count===500) {
      frame('stage'+mode);tap('pause');check(G.state==='pause','pause '+mode);
      const time=G.flight?.frame??G.sprint.frames;tick();tap('esc');
      check(time===(G.flight?.frame??G.sprint.frames),'pause duration');
    }
    if (count===1800) frame('late'+mode);
    count++;
  }
  check(count<6500,'timeout '+mode);
  frame('finish'+mode);
  const b=G.challenge||G.flight;
  if(mode<4) check(arcadeBest(mode)===b.score,'record '+mode);
  else {
    check(G.sprint.rival && readGhost(G.stage,sprintBest(G.stage)),'rival replay');
    tap('ok');check(G.sprint.rival&&G.sprint.ghost,'rematch');
    for(let i=0;i<600;i++)tick();
    frame('rematch');tap('pause'); tap('d');tap('d');tap('ok');
  }
  if(mode<4)tap('esc');
  check(G.state==='title'&&G.menu===6,'menu '+mode);
  tap('r');
}
check(save===JSON.stringify([store.d.reached,store.d.scores]),'campaign');
console.log('Arcade OK',W,JSON.stringify(store.d.arcade));
return {files};
