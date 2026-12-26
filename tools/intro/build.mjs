import fs from 'node:fs';
const dir=process.argv[2],data={};
for(const f of fs.readdirSync(dir))if(f.endsWith('.png'))data[f.slice(0,-4)]='data:image/png;base64,'+fs.readFileSync(dir+'/'+f,'base64');
const page=fs.readFileSync(new URL('board.html',import.meta.url),'utf8').replace('PLATES',()=>JSON.stringify(data));
fs.writeFileSync(new URL('../../intro-sunstreak.html',import.meta.url),page);
