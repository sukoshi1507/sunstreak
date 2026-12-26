const check=(v,m)=>{if(!v)throw Error(m);};
const files={};
startBonus(3);setState('race');G.t=3;
const b=G.challenge;
for(const i of [0,1,4,7,17]){
  b.next=i;
  const q=b.targets[i];
  Pl.pos=q.z-CARZ-82;Pl.v=55;
  challengeStep({g:1});
  for(const [x,col] of [[q.sun.x,YEL],[q.blue.x,CYAN],[8,PINK]]){
    Pl.x=x;
    gateGuide(q,b.targets[i+1]);
    const cx=clamp(Math.round(UX(160+6*x)),UX(118),UX(202));
    check(fb[U(32)*W+cx]===col,'alignment '+i+' '+x);
  }
  Pl.x=q.sun.x;Pl.crash=1;
  check(!inChallengeGate(q.sun),'crash');
  Pl.crash=0;Pl.x=i===1 ? q.blue.x : q.sun.x; V.camX=Pl.x*.86;
  draw();files[(HD?'hd-':'sd-')+'gate'+i+'.png']=DEV.url(HD?1:2);
}
check(!b.score && b.next===17,'read only');
console.log('Gates OK',W);
return {files};
