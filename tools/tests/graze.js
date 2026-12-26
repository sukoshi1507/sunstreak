const check=(v,m)=>{if(!v)throw Error(m);};
const files={};
for(const mode of [0,1]){
  startBonus(mode);
  const b=G.flight, step=()=>bonusTick(b,{});
  b.frame=450; b.y=136;
  const orb=(x,y)=>({x:b.x+x,y:b.y+y,vx:0,vy:1});
  b.orbs=[orb(9,-1),orb(-9,-1)];
  for(let i=0;i<10;i++) step();
  check(!b.score && !b.grazes,'early reward');
  step();
  check(b.score===300 && b.grazes===2 && b.grazeAward===300,'double graze');
  draw(); files[(HD?'hd':'sd')+'-graze'+mode+'.png']=DEV.url(HD?1:2);
  b.orbs[0].y=b.y+8;step();step();
  check(b.score===300,'repeated graze');
  b.orbs=[orb(14,0),orb(5,-9)]; step();step();step();
  check(b.hits===1 && b.score===0 && b.grazes===2,'direct hit');
  b.shield=2;b.orbs=[orb(9,8)]; step();step();
  check(b.grazes===2,'shield');
  for(const order of [0,1]){
    b.shield=0;b.orbs=[orb(9,8),orb(0,-8)];
    if(order)b.orbs.reverse();
    step();step();
    check(b.grazes===2 && b.score===0,'simultaneous damage');
  }
  startBonus(mode);
  check(!G.flight.grazes && !G.flight.grazeUntil,'retry');
  const run=G.flight;
  while(!bonusTick(run,{ax:Math.floor((run.frame+10)/34)%2?-1:1})){
    check(run.frame<2280,'timeout');
  }
  check(run.grazes===(mode ? 5 : 8),'moving raid');
  finishBonus();
  check(arcadeBest(mode)===run.score,'save graze score');
  draw(); files[(HD?'hd':'sd')+'-grazeResult'+mode+'.png']=DEV.url(HD?1:2);
}
console.log('Graze OK',W);
return {files};
