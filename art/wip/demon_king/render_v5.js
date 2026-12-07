// node render5.js taller.html recipe.json outdir  -> ataque/especial/herido/derrota PNGs
const {chromium}=require('playwright');const fs=require('fs');const path=require('path');
(async()=>{const [,,html,recipe,out]=process.argv;fs.mkdirSync(out,{recursive:true});
const b=await chromium.launch();const p=await b.newPage();
p.on('pageerror',e=>console.log('PAGEERR',e.message));
await p.route('**',r=>r.request().url().startsWith('file:')||r.request().url().startsWith('data:')?r.continue():r.abort());
await p.goto('file://'+path.resolve(html));
const res=await p.evaluate(async(txt)=>{
  const T=globalThis.TallerPersonaje;const r=T.validate(T.parse(txt));const out={};
  for(const k of T.kinds){const [f]=T.frames(r,k,1);
    const c=document.createElement('canvas');c.width=r.w;c.height=r.h;const g=c.getContext('2d');
    g.putImageData(new ImageData(new Uint8ClampedArray(f.rgba),r.w,r.h),0,0);
    out[k]={png:c.toDataURL('image/png'),bounds:f.bounds,margin:f.margin,clipped:f.clipped};}
  return out;},fs.readFileSync(recipe,'utf8'));
for(const [k,v] of Object.entries(res)){fs.writeFileSync(path.join(out,k+'.png'),Buffer.from(v.png.split(',')[1],'base64'));console.log(k,JSON.stringify(v.bounds),v.margin,v.clipped.join(','))}
await b.close();})().catch(e=>{console.error(e.message);process.exit(1)});
