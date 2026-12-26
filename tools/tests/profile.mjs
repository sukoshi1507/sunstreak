// Test the shipped profile loader with no browser state or player files.
import assert from 'node:assert/strict';
import fs from 'node:fs';
import vm from 'node:vm';
const source = fs.readFileSync(new URL('../../src/10_game.js',import.meta.url),'utf8').split('const G =')[0];
function boot(raw,blocked=false) {
  let saved;
  const localStorage = {
    getItem(){ if(blocked) throw Error('denied'); return raw; },
    setItem(key,value){ if(blocked) throw Error('quota'); assert.equal(key,'sunstreak'); saved=value; }
  };
  const profile = vm.runInNewContext(source+'\nstore;', { NST:8,localStorage });
  assert.equal(saved,undefined);
  profile.save();
  if (blocked) assert.equal(saved,undefined);
  else assert.deepEqual(JSON.parse(saved),JSON.parse(JSON.stringify(profile.d)));
  return JSON.parse(JSON.stringify(profile.d));
}
const defaults=boot(null);
// The credits award ALL CLEAR with a stage marker one beyond the last world.
const cleared=boot(JSON.stringify({scores:[["WIN",9000000,9],["BAD",9999999,10]]}));
assert.deepEqual(cleared.scores[0],["WIN",9000000,9]);
assert.deepEqual(boot(JSON.stringify(cleared)),cleared);
for(const value of ['{','null','false','[]','"wrong"','42']) assert.deepEqual(boot(value),defaults);
assert.deepEqual(boot(null,true),defaults);
const existing={...defaults, reached:7, mus:0, sfx:10, hd:1, crt:0, sprints:{0:3521,7:4190}, arcade:{1:38000}, extra:'preserve'};
assert.deepEqual(boot(JSON.stringify(existing)),existing);
const broken=boot(JSON.stringify({...existing,scores:[null,['AAA',500,2],['DOG',250,3],{},[3,99,1]],
  sprints:{0:3521,2:'800',3:0,7:4190},arcade:'bad',mus:300,reached:8}));
assert.deepEqual(broken.sprints, existing.sprints);
assert.deepEqual(broken.arcade,{});
assert.equal(broken.scores.length,5);
assert.deepEqual(broken.scores.slice(0,2),[['AAA',500,2],['DOG',250,3]]);
assert.equal(broken.mus,8);assert.equal(broken.reached,0);assert.equal(broken.sfx,10);
assert.deepEqual(boot(JSON.stringify(broken)),broken);
console.log('Profile OK: legacy, malformed, partial, round-trip, disabled storage');
// Simulate a full profile store with a writable replay slot, then the reverse.
const ghost='sunstreak.ghost.1.0', disk=new Map([['sunstreak',JSON.stringify(existing)],[ghost,'previous']]);
let fail='sunstreak';
const profile=vm.runInNewContext(source+'\nstore;', { NST:8,localStorage:{
  getItem:key=>disk.get(key), setItem(key,value){if(key===fail) throw Error('full');disk.set(key,value);}
}});
profile.d.sprints[0]=3400;
assert.equal(profile.save(),false);
profile.queueReplay(ghost,'replacement');
assert.equal(profile.warning,'PROGRESS NOT SAVED');
assert.equal(disk.get(ghost),'previous');
assert.equal(profile.replay(ghost),'replacement');
assert.equal(JSON.parse(disk.get('sunstreak')).sprints[0],3521);
fail=ghost;
profile.retry();
assert.equal(profile.warning,'REPLAY NOT SAVED');
assert.equal(JSON.parse(disk.get('sunstreak')).sprints[0],3400);
assert.equal(disk.get(ghost),'previous');
fail=null;
profile.retry();
assert.equal(profile.warning,'');
assert.equal(disk.get(ghost),'replacement');
console.log('Recovery OK: profile, replay and retry');
