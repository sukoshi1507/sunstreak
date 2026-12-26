const check=(v,m)=>{if(!v)throw Error(m)};
const files={}, frame=(s)=>{draw();files[(HD?'hd-':'sd-')+s+'.png']=DEV.url(HD?1:2);};
const original=Storage.prototype.setItem;
let denied='sunstreak';
Storage.prototype.setItem=function(k,v){if(k===denied)throw Error('full');return original.call(this,k,v);};
try {
  startSprint(0);G.auto=1;
  for(let i=0;i<6500 && G.state!=='result';i++)tick();
  check(G.state==='result' && store.warning==='PROGRESS NOT SAVED','warning');
  check(readGhost(0,sprintBest(0)),'pending replay');
  frame('notSaved');
  denied=ghostKey(0);
  toTitle();G.t=2;
  check(store.warning==='REPLAY NOT SAVED','replay warning');
  frame('notRecorded');
  denied=null;
  toTitle();
  check(!store.warning && readGhost(0,sprintBest(0)) && localStorage.getItem(ghostKey(0)),'retry');
} finally {Storage.prototype.setItem=original;}
console.log('Recovery OK',W);
return {files};
