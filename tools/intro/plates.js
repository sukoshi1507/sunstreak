// Expose the game's actual palette keys, car, driver, passenger and launch lights.
const files = {}, normal = palFor, hero = drawHero;
startRun(0); G.hor=86; V.head=0; G.clock=0;
drawHero=()=>{};
for(let i=0;i<=12;i++){
  palFor=()=>{const p=normal(0,1-i/12);return {...p,sun:{...p.sun,y:42+28*i/12}};};
  drawScene(); files['coast'+i+'.png']=DEV.url();
}
palFor=normal; drawHero=hero;
fb.fill(0); drawHero(); files['car.png']=DEV.url();
for(const n of [1,2,3,4]){
  fb.fill(0); lights(n); files['light'+n+'.png']=DEV.url();
}
fb.fill(0); hud(); files['hud.png']=DEV.url();
G.t=3.98; keys.u=1;
for(let i=0;i<=84;i++){
  tick(); draw();
  if(i>=2 && !(i%3)) files['race'+i+'.png']=DEV.url();
}
return {files};
