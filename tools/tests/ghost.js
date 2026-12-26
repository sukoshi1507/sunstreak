// Run with tools/page.mjs (isolated Chromium profile).
const check = (v, msg) => { if (!v) throw Error(msg); };
const step = () => { tick(); V.camX = Pl.x * .86; };
const run = () => {
  for (let i = 0; i < 9000 && G.state !== 'result'; i++) step();
  check(G.state === 'result', 'finish');
};
const files = {};
for (let stage = 0; stage < NST; stage++) {
  startSprint(stage);
  G.auto = .8;
  run();
  const best = sprintBest(stage), key = ghostKey(stage), saved = localStorage.getItem(key);
  check(readGhost(stage, best), 'read ' + stage);
  check(!readGhost(stage, best + 1), 'mismatched time');
  startSprint(stage);
  check(G.sprint.ghost && !G.traffic.length, 'replay');
  for (let i = 0; i < 900; i++) step();
  check(Math.abs(G.sprint.delta) < 3, 'identical pace ' + G.sprint.delta);
  const t = G.sprint.frames;
  draw(); pause(); step(); check(t === G.sprint.frames, 'paused'); press.esc = 1; step();
  Pl.pos -= 16;
  step(); draw();
  const items = [];
  addGhost(G.sprint, items);
  check(items.length === 1 && G.sprint.delta > 0 && !G.traffic.length, 'ghost ahead');
  if (stage === 1) files['sd.png'] = DEV.url(2);
  if (stage === 3) { setMode(1); draw(); files['hd.png'] = DEV.url(); setMode(0); }
  Pl.pos += 32;
  step();
  check(G.sprint.delta < 0, 'ghost behind');
  Pl.pos -= 55;
  run();
  check(!G.sprint.record && sprintBest(stage) === best && localStorage.getItem(key) === saved, 'slower retry');
  localStorage.setItem(key, '{');
  check(!readGhost(stage, best), 'malformed');
  localStorage.setItem(key, saved);
}
startSprint(0); G.state = 'race'; Pl.pos = secStart(1) * SEG - CARZ - .1; Pl.v = 70;
crash(); step(); check(G.state === 'result', 'crash through gate');
return { files };
