// Run with node tools/page.mjs @tools/tests/interlude.js. No persistent saves.
const check = (v, msg) => { if (!v) throw Error(msg); };
const tap = key => { press[key] = 1; tick(); };
const records = JSON.stringify(store.d);
const resume = tourResume;
let returns = 0;
const fixture = { next: 3, leg: 1 };
const start = mode => {
  G.demo = 0;
  G.tour = fixture;
  G.score = 123456;
  G.time = 35.25;
  tourBonus(mode);
  check(G.state === 'interlude' && !G.interlude.done, 'briefing');
  draw();
};
const unchanged = () => check(G.time === 35.25 && G.score === 123456, 'tour clock or score changed');
const flown = [];
try {
  // Stop immediately before the road resets. Route progression is a separate test.
  tourResume = () => {
    check(G.tour === fixture && !G.flight && !G.interlude, 'return to tour');
    returns++;
    setState('race');
  };
  for (const mode of [0, 1]) {
    start(mode);
    tap('r'); tap('ok');
    check(G.state === 'race', 'skip choice');
    unchanged();
    start(mode);
    tap('esc');
    check(G.state === 'race', 'skip shortcut');
    unchanged();
    start(mode);
    tap('ok');
    check(G.state === 'flight' && G.flight.variant === mode, 'wrong flight');
    for (let i=0; i<300; i++) tick();
    draw();
    tap('pause');
    const t = G.flight.frame;
    for (let i=0; i<10; i++) tick();
    check(G.state === 'pause' && G.flight.frame === t, 'flight kept moving in pause');
    tap('d'); tap('d'); tap('ok');
    check(G.state === 'race', 'skip from pause');
    unchanged();
    start(mode);
    tap('ok');
    tick(); tap('pause'); tap('esc');
    check(G.state === 'flight', 'resume flight');
    const b = G.flight;
    for (let i=0; i<2280 && G.state === 'flight'; i++) tick();
    check(G.state === 'interlude' && G.interlude.done, 'debrief');
    draw();
    tourBonusFinish(); // A second call must not double the reward.
    const seconds = Math.min(10, Math.floor(b.score / 4000)) + (b.bossDown ? 2 : 0);
    check(G.score === 123456 + b.score && G.time === 35.25 + seconds, 'flight payout');
    flown.push([mode,b.frame,b.score,seconds]);
    tap('ok');
    check(G.state === 'race', 'continue');
  }
  for (const [points, boss, seconds] of [[0,false,0],[3999,false,0],[4000,false,1],[8400,true,4],[62000,true,12]]) {
    start(0); tap('ok');
    G.flight.score = points; G.flight.bossDown = boss;
    tourBonusFinish(); tap('esc');
    check(G.time === 35.25 + seconds && G.score === 123456 + points, 'threshold ' + points);
  }
  check(returns === 13, 'multiple returns');
  check(JSON.stringify(store.d) === records, 'modified records or settings');
} finally { tourResume = resume; G.tour = null; toTitle(); }
return { width: W, returns, flown };
