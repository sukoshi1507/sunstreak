const check=(v,m)=>{if(!v)throw Error(m)};
const files={}, frame=(s)=>{draw();files[(HD?'hd-':'sd-')+s+'.png']=DEV.url(HD?1:2);};
function run(kind) {
  startBonus(2); setState('race'); G.t=2;
  const b=G.challenge, q=b.targets[0];
  const step=(x,dist,brake=false)=>{
    Pl.x=x; Pl.pos=q.z-CARZ-dist; Pl.v=65; Pl.st=0;
    challengeStep({g:1,b:brake});
    V.camX=Pl.x*.86;
  };
  step(0,100);check(!q.draft,'too far');
  for(let i=0;i<15;i++)step(0,80-i);
  check(q.draft===15,'half charge');
  if(kind==='clean')frame('half');
  step(0,60,true);check(!q.draft,'brake');
  for(let i=0;i<30;i++)step(0,55-i);
  check(q.draft===draftFrames,'armed');
  if(kind==='clean'){
    frame('armed');
    press.pause=1;tick();for(let i=0;i<20;i++)tick();press.pause=1;tick();
    check(q.draft===draftFrames,'pause');
  }
  if(kind==='hit') step(0,2);
  if(kind==='off') step(8.5,15);
  step(kind==='close'?2.35:4,1);
  if(kind==='clean')frame('out');
  step(4,-10);
  const expected=kind==='close'?1500:kind==='clean'?1250:1000;
  check(b.score===expected && b.hits===1 && b.drafts===+(expected>1000),kind+' '+b.score);
  step(4,-12);check(b.score===expected,'duplicate');
  if(kind==='close')frame('pass');
}
for(const kind of ['clean','close','hit','off'])run(kind);
console.log('Draft OK',W);
return {files};
