const check=(v,m)=>{if(!v)throw Error(m);};
const files={}, frame=(s)=>{draw();files[(HD?'hd-':'sd-')+s+'.png']=DEV.url(HD?1:2);};
const original=store.d.arcade;
const scores=[0,12500,14250,8400];
const profile=loadProfile(JSON.stringify({arcade:scores,extra:11}));
store.d.arcade={...profile.arcade};
arcadeMenu();G.t=2;
for(let i=0;i<4;i++){
  const goals=medalGoals[i];
  for(let n=0;n<3;n++) {
    check(medalRank(i,goals[n]-1)===n,'below');
    check(medalRank(i,goals[n])===n+1,'threshold');
  }
  G.arcade=i;
  check(medalRank(i,arcadeBest(i))===i,'restored medal');
  frame('medalMenu'+i);
  startBonus(i);
  const b=G.challenge||G.flight;
  b.score=scores[i];b.finished=true;
  finishBonus();
  check(!b.record,'tie');
  frame('medalFinish'+i);
  arcadeMenu();G.t=2;
}
check(JSON.stringify(store.d.arcade)===JSON.stringify(profile.arcade)&&profile.extra===11,'profile');
store.d.arcade=original;
if(!original)delete store.d.arcade;
console.log('Medals OK',W);
return {files};
