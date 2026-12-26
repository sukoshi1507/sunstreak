// node tools/page.mjs @tools/tests/guide-check.js /tmp/ss-guide 1280x850 guide-sunstreak.html
const check=(v,m)=>{if(!v)throw Error(m)};
check(document.querySelectorAll('article').length===19,'chapters');
check(document.querySelector('header a').getAttribute('href')==='index.html','play');
check(document.querySelectorAll('.goals').length===4 && document.querySelectorAll('.goals strong').length===12,'goals');
for(const a of document.querySelectorAll('nav a')){
 a.click();
 const art=document.querySelector('article:not([hidden])');
 check('#'+art.id===a.hash,'section');
 check(art.querySelector('img').naturalWidth===640,'image');
 check(document.documentElement.scrollWidth<=innerWidth,'overflow '+art.id);
}
for (const [i,b] of [...document.querySelectorAll('button')].entries()){
 b.click();check(!document.querySelectorAll('aside p')[i].hidden,'help');
}
document.querySelector('[href="#sprint"]').click();
return 'Guide OK '+innerWidth
