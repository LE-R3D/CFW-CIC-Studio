// Two original fixed numeric faces, packed as 4-bit alpha for LVGL. No font files at runtime.
import {strokes} from './studio_digits.mjs';
import {writeFileSync} from 'node:fs';
let body='/* Generated with tools/studio_font.mjs */\n';
body+='typedef struct {unsigned short at;unsigned char adv,w,h;} StudioGlyph;\n';
let bytes=[],metrics=[],fonts=[];
for(const face of [1,2]){
 let row=[];
 for(const [size,h,line,base] of [[14,10,16,3],[20,14,22,4],[28,20,30,5],[40,29,44,8],[48,34,52,9]]){
  const first=metrics.length;
  for(let i=0;i<12;i++){
   const k=h/20, w=Math.ceil(k*(i===11?5:12)),adv=Math.round(k*(i===11?6:15));
   const parts=[];let last=null;
   for(const p of strokes(i,face)){
    if(last&&p)parts.push([...last,p[0]-last[0],p[1]-last[1]]);
    last=p;
   }
   metrics.push([bytes.length,adv,w,h]);
   const pixel=(x,y)=>parts.some(([ax,ay,dx,dy])=>{
    let t=((x-ax)*dx+(y-ay)*dy)/(dx*dx+dy*dy);
    if(face===2&&i!==11){const d=1.07/Math.hypot(dx,dy);if(t< -d||t>1+d)return false}
    else t=Math.max(0,Math.min(1,t));
    return (x-ax-t*dx)**2+(y-ay-t*dy)**2<1.17;
   });
   for(let p=0;p<w*h;p++){
    let n=0;
    for(let i=0;i<5;i++)for(let j=0;j<5;j++)n+=pixel((p%w+(i+.5)/5)/k,(Math.floor(p/w)+(j+.5)/5)/k);
    const v=Math.round(15*n/25);if(p%2)bytes[bytes.length-1]+=v;else bytes.push(16*v);
   }
  }
  row.push('{.get_glyph_dsc=studio_glyph,.get_glyph_bitmap=studio_bitmap,.line_height='+line+',.base_line='+base+',.dsc=studio_metrics+'+first+',.fallback=&lv_font_montserrat_'+size+'}');
 }
 fonts.push(row);
}
if(bytes.length>65535)throw Error('glyph space');
body+='static const unsigned char studio_glyphs[]={\n'+bytes.join(',').replace(/(.{90,110},)/g,'$1\n')+'};\n';
body+='static const StudioGlyph studio_metrics[]={\n'+metrics.map(g=>'{'+g.join(',')+'}').join(',\n')+'};\n';
body+=['static int studio_index(uint32_t c){return c>=48&&c<=57?(int)c-48:c==45?10:c==46?11:-1;}',
'static bool studio_glyph(const lv_font_t *f,lv_font_glyph_dsc_t *d,uint32_t c,uint32_t next){',
' int i=studio_index(c);const StudioGlyph *g=f->dsc;(void)next;if(i<0)return false;g+=i;',
' d->adv_w=g->adv;d->box_w=g->w;d->box_h=g->h;d->ofs_x=(g->adv-g->w)/2;d->ofs_y=0;d->bpp=4;d->is_placeholder=0;return true;}',
'static const uint8_t *studio_bitmap(const lv_font_t *f,uint32_t c){int i=studio_index(c);const StudioGlyph *g=f->dsc;return i<0?NULL:studio_glyphs+g[i].at;}'].join('\n')+'\n';
body+='static const lv_font_t studio_faces[2][5]={\n'+fonts.map(a=>'{'+a.join(',\n')+'}').join(',\n')+'};\n';
writeFileSync('src/studio_font.h',body);
console.log('Packed numeric glyphs:',bytes.length,'bytes');
