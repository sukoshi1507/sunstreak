// node tools/page.mjs @tools/tests/racers.js
const check = (v, label) => { if (!v) throw Error(label); };
const drivers = new Set();
G.tour = {wins: 0};
for (let stage = 0; stage < NST; stage++) {
  resetRun(stage, 0);
  G.state = 'race';
  racerStart();
  const r = G.tour.racer;
  drivers.add(r.name);
  check(r.limit > 60 * (r.finish - r.start) / VMAX, 'attainable pace');
  check(r.finish < secStart(stage * 3 + 3) * SEG - 500, 'clear of route fork');
  Pl.pos = r.start - 200 - CARZ;
  racerTick();
  racerHud();
  check(G.actors.includes(r.car) && !G.traffic.includes(r.car), 'visible non-traffic rival');
  Pl.pos = r.start - CARZ;
  racerTick();
  check(r.frames === 0, 'rolling start');
  G.state = 'pause';
  racerTick();
  check(!r.frames, 'paused clock');
  G.state = 'race';
  for (let i = 1; i <= 2250; i++) {
    Pl.pos = r.start + VMAX * i / 60 - CARZ;
    updActors(DT);
    racerTick();
    if (i === 120) {
      check(G.actors.filter(a => a === r.car).length === 1, 'one moving car');
      const before = r.frames;
      racerHud(); racerHud();
      check(r.frames === before, 'render-independent clock');
    }
  }
  for (let i = 0; i < 10; i++) racerTick();
  check(r.done && r.won && G.score === 25000 && G.tour.wins === stage + 1, 'single award');
  check(!G.actors.includes(r.car), 'winner cleanup');
  fb.fill(0);
  Pl.pos = secStart(stage * 3 + 3) * SEG - 500 - CARZ;
  racerHud();
  check(!fb.some(Boolean), 'no fork overlay');
  resetRun(stage, 0);
  racerStart();
  const retry = G.tour.racer;
  Pl.pos = retry.start - CARZ;
  for (let i = 0; i < r.limit; i++) racerTick();
  check(!retry.done && retry.frames === r.limit - 1, 'same deadline on retry');
  racerTick();
  check(retry.done && !retry.won && !G.score && G.tour.wins === stage + 1, 'loss without penalty');
  check(!G.actors.includes(retry.car), 'loser cleanup');
}
check(drivers.size === NST, 'unique roster');
G.tour = null;
racerStart(); racerTick(); racerHud();
check(!G.tour, 'classic untouched');
return {drivers: [...drivers], width: W};
