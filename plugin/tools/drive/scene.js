import * as T from 'three';
import {RoomEnvironment} from 'three/examples/jsm/environments/RoomEnvironment.js';
import {RoundedBoxGeometry} from 'three/examples/jsm/geometries/RoundedBoxGeometry.js';
const F=1.38,R=-1.38,TR=.77,TY=.32;
const mat=(c,m,r,o={})=>new T.MeshPhysicalMaterial({color:c,metalness:m,roughness:r,...o});
const M={alu:mat(0xb4bcc4,1,.38),cast:mat(0x8b949c,1,.52),dark:mat(0x24282c,.7,.45),cover:mat(0x0d0f11,.1,.55,{specularIntensity:.45}),steel:mat(0xd4d9de,1,.22),rubber:mat(0x0f1113,0,.8),rim:mat(0xc2c9d0,1,.28),sub:mat(0x3a4148,.8,.5),disc:mat(0x9aa2a9,1,.33),boot:mat(0x1a1c1f,0,.6)};
export function build({awd,body,accent=0xff6a1b,floor,part=0,engine=1,mask=0}){ // part : 0 tout, 1 sans moteur, 2 moteur seul
 const S=new T.Scene(),G=new T.Group();S.add(G);
 const on=mat(accent,.35,.4,{emissive:accent,emissiveIntensity:.32,toneMapped:false,envMapIntensity:.5}),off=mat(0x4b535b,1,.42);
 const add=(g,m,x=0,y=0,z=0,rx=0,ry=0,rz=0)=>{const o=new T.Mesh(g,m);o.position.set(x,y,z);o.rotation.set(rx,ry,rz);G.add(o);return o};
 const box=(w,h,d,m,x,y,z,r=.02)=>add(new RoundedBoxGeometry(w,h,d,4,r),m,x,y,z);
 // profil tourné autour de z : [z, rayon]
 const lathe=(pts,m,x,y,sx=1,sy=1)=>{const g=new T.LatheGeometry(pts.map(([z,r])=>new T.Vector2(r,z)),48);g.rotateX(Math.PI/2);g.scale(sx,sy,1);const o=add(g,m,x,y,0);o.material=m.clone();o.material.side=T.DoubleSide;return o};
 const between=(a,b,r,m,r2=r)=>{const A=new T.Vector3(...a),B=new T.Vector3(...b),g=new T.CylinderGeometry(r2,r,A.distanceTo(B),24),o=new T.Mesh(g,m);o.position.copy(A).add(B).multiplyScalar(.5);o.quaternion.setFromUnitVectors(new T.Vector3(0,1,0),B.clone().sub(A).normalize());G.add(o);return o};
 const tube=(pts,r,m)=>add(new T.TubeGeometry(new T.CatmullRomCurve3(pts.map(p=>new T.Vector3(...p))),40,r,14),m);
 const EY=.5;
 // moteurs, calés sur la cloche de boîte : 0 quatre cylindres, 1 six cylindres en ligne, 2 V8
 const pulleys=(z,list)=>{for(const [x,y,r] of list){add(new T.CylinderGeometry(r,r,.03,36),M.dark,x,y,z,Math.PI/2);add(new T.CylinderGeometry(r*.45,r*.45,.04,24),M.steel,x,y,z+.005,Math.PI/2)}};
 const inline=n=>{const P=n===6?.108:.118,L=P*n+.092,E=.76+L,C=.76+L/2,at=i=>E-.10-i*P;
  box(.36,.26,L,M.cast,0,EY-.02,C,.03);box(.40,.13,L-.02,M.alu,0,EY+.15,C,.03);box(.30,.12,L-.12,M.dark,0,EY-.2,C-.03,.04);box(.31,.09,L-.03,M.cover,0,EY+.25,C,.035);
  for(let i=0;i<n;i++){const z=at(i);add(new T.CylinderGeometry(.036,.040,.05,28),M.steel,0,EY+.31,z);add(new T.CylinderGeometry(.020,.020,.03,20),M.dark,0,EY+.345,z);
   for(const s of [1,-1])if(i||n===6)box(.10,.02,.016,M.alu,s*.09,EY+.297,z+P/2,.006);
   tube([[.17,EY+.16,z],[.25,EY+.19,z],[.30,EY+.10,z]],.026,M.alu);tube([[-.18,EY+.12,z],[-.25,EY+.10,z],[-.28,EY+.03,z-.02]],.022,M.sub)}
  between([.31,EY+.09,E-.04],[.31,EY+.09,.82],.052,M.cast);between([-.28,EY+.02,E-.08],[-.28,EY+.02,.86],.036,M.sub);
  add(new T.TorusGeometry(.062,.034,16,36),M.alu,-.31,EY-.02,.98);add(new T.CylinderGeometry(.05,.07,.12,28),M.cast,-.31,EY-.02,1.06,Math.PI/2);add(new T.CylinderGeometry(.06,.045,.14,28),M.sub,-.31,EY-.02,.87,Math.PI/2);
  pulleys(E+.03,[[0,EY-.06,.085],[.13,EY+.1,.05],[-.12,EY+.08,.055],[.12,EY-.12,.045]])};
 const vee=()=>{const P=.128,L=.61,C=.76+L/2,E=.76+L;
  box(.40,.24,L,M.cast,0,EY-.06,C,.03);box(.28,.12,L-.12,M.dark,0,EY-.22,C,.04);
  for(const s of [1,-1]){const q=-s*.62,off=s>0?.012:-.012,ax=s*.235,ay=EY+.15;
   const tilt=(w,h,d,m,u,v,z,r)=>{const o=box(w,h,d,m,ax+u*Math.cos(q)-v*Math.sin(q),ay+u*Math.sin(q)+v*Math.cos(q),z,r);o.rotation.z=q;return o};
   tilt(.24,.16,L-.02,M.alu,0,-.02,C+off,.025);tilt(.20,.07,L-.05,M.cover,0,.085,C+off,.03);
   for(let i=0;i<4;i++){const z=C+off+(1.5-i)*P,o=add(new T.CylinderGeometry(.032,.036,.05,28),M.steel,ax-.13*Math.sin(q),ay+.13*Math.cos(q),z);o.rotation.z=q;const k=add(new T.CylinderGeometry(.018,.018,.03,20),M.dark,ax-.16*Math.sin(q),ay+.16*Math.cos(q),z);k.rotation.z=q;
    if(i)for(const u of [-.062,.062])tilt(.07,.016,.014,M.alu,u,.124,z+P/2,.005);
    tube([[s*.33,EY+.10,z],[s*.39,EY+.06,z],[s*.41,EY-.02,z-.01]],.02,M.sub)}
   between([s*.41,EY-.02,E-.10],[s*.41,EY-.02,.82],.030,M.sub)}
  // les deux turbos et le collecteur entre les bancs
  box(.15,.05,L-.10,M.cast,0,EY+.17,C,.02);
  for(const z of [C+.13,C-.13]){add(new T.TorusGeometry(.046,.026,16,36),M.alu,0,EY+.24,z,Math.PI/2);add(new T.CylinderGeometry(.03,.036,.06,28),M.steel,0,EY+.26,z);tube([[0,EY+.24,z-.05],[.05,EY+.25,z-.09],[.0,EY+.24,z-.12]],.02,M.sub)}
  pulleys(E+.03,[[0,EY-.08,.09],[.15,EY+.04,.055],[-.15,EY+.04,.055],[0,EY+.10,.05]])};
 if(part!==1){if(engine===2)vee();else inline(engine?6:4)}
 if(part!==2){
 // boîte automatique : cloche, nervures, carter, queue
 lathe([[.76,.0],[.76,.225],[.72,.23],[.69,.21],[.60,.175],[.585,.188],[.57,.188],[.555,.17],[.47,.163],[.46,.176],[.445,.176],[.435,.16],[.35,.155],[.34,.168],[.325,.168],[.315,.152],[.24,.148],[.20,.12],[.12,.105],[.115,0]],M.alu,0,EY-.07);
 for(let a=0;a<10;a++){const q=a/10*Math.PI*2+.3;const o=box(.012,.02,.36,M.alu,Math.cos(q)*.163,EY-.07+Math.sin(q)*.163,.42,.005);o.rotation.z=q-Math.PI/2}
 box(.27,.07,.40,M.dark,0,EY-.24,.42,.03);
 const PY=EY-.09;let tail=.115;
 if(awd){ // boîte de transfert : sortie arrière dans l’axe, sortie avant décalée
  const s=new T.Shape();s.absarc(0,0,.125,Math.PI*.5,Math.PI*1.5,false);s.lineTo(.21,-.085);s.absarc(.21,0,.085,-Math.PI/2,Math.PI/2,false);s.lineTo(0,.125);
  const g=new T.ExtrudeGeometry(s,{depth:.13,bevelEnabled:true,bevelSize:.014,bevelThickness:.014,bevelSegments:4,curveSegments:28});add(g,M.cast,0,PY,-.035);
  add(new T.CylinderGeometry(.09,.10,.06,36),M.alu,0,PY,-.07,Math.PI/2);add(new T.CylinderGeometry(.055,.06,.05,30),M.alu,.21,PY,.125,Math.PI/2);
  for(const [x,y] of [[-.1,.06],[-.1,-.06],[.1,.105],[.1,-.105],[.28,.05],[.28,-.05]])add(new T.CylinderGeometry(.011,.011,.02,12),M.steel,x,PY+y,-.055,Math.PI/2);
  tail=-.10;
  between([.21,PY,.15],[.21,.36,F-.16],.027,on);add(new T.CylinderGeometry(.04,.04,.03,24),M.steel,.21,PY-.002,.17,Math.PI/2);add(new T.CylinderGeometry(.045,.045,.03,24),M.steel,.21,.362,F-.17,Math.PI/2);
  // pont avant
  lathe([[F-.15,0],[F-.15,.045],[F-.11,.05],[F-.09,.08],[F-.03,.105],[F+.04,.105],[F+.09,.07],[F+.10,0]],M.alu,.21,.355);
  add(new T.CylinderGeometry(.06,.075,.12,30),M.alu,.29,.35,F,0,0,Math.PI/2);between([.14,.35,F],[-.22,.35,F],.035,M.cast);
 }
 // arbre arrière, flector, palier, soufflet
 add(new T.CylinderGeometry(.068,.068,.035,6),M.boot,0,PY,tail-.03,Math.PI/2);add(new T.CylinderGeometry(.045,.045,.05,28),M.steel,0,PY,tail-.06,Math.PI/2);
 between([0,PY,tail-.05],[0,.38,-.60],.036,on);between([0,.38,-.66],[0,.35,R+.22],.036,on);
 add(new T.TorusGeometry(.05,.018,14,30),M.boot,0,.38,-.60);box(.24,.025,.05,M.sub,0,.345,-.60,.01);add(new T.CylinderGeometry(.042,.042,.06,24),M.steel,0,.38,-.645,Math.PI/2);
 // pont arrière
 lathe([[R+.24,0],[R+.24,.05],[R+.19,.055],[R+.15,.075],[R+.09,.12],[R+.02,.145],[R-.05,.145],[R-.09,.135],[R-.12,.12],[R-.14,.07],[R-.145,0]],M.alu,0,.345,1.1,.95);
 for(let i=-3;i<=3;i++)box(.010,.20-.02*Math.abs(i),.05,M.alu,i*.036,.345,R-.12,.004);
 for(const s of [1,-1])add(new T.CylinderGeometry(.055,.07,.08,30),M.alu,s*.17,.345,R,0,0,Math.PI/2);
 // demi-arbres, soufflets, roues, freins, berceaux
 const half=(z,s,m,x0)=>{between([s*x0,.345,z],[s*(TR-.10),TY,z],.021,m);
  for(const [x,d] of [[x0+.03,1],[TR-.17,-1]])for(let i=0;i<4;i++)add(new T.TorusGeometry(.030+.007*i,.009,10,26),M.boot,s*(x+d*(-.02-i*.014+.05)),.34,z,0,Math.PI/2)};
 for(const s of [1,-1]){if(awd)half(F,s,on,s>0?.33:.22);half(R,s,on,.2)}
 for(const z of [F,R])for(const s of [1,-1]){
  const drive=z===R||awd,x=s*TR,w=z===R?.235:.225;
  const t=new T.LatheGeometry([[-.5,.225],[-.5,.265],[-.47,.300],[-.40,.316],[-.18,.322],[-.17,.313],[-.14,.313],[-.13,.323],[.13,.323],[.14,.313],[.17,.313],[.18,.322],[.40,.316],[.47,.300],[.5,.265],[.5,.225]].map(([a,r])=>new T.Vector2(r,a*w)),72);
  add(t,M.rubber,x,TY,z,0,0,Math.PI/2).material.side=T.DoubleSide;
  for(let i=0;i<44;i++){const q=i/44*Math.PI*2;for(const k of [-1,1]){const o=add(new T.BoxGeometry(w*.25,.004,.006),M.dark,x+k*w*.31,TY+Math.cos(q)*.3215,z+Math.sin(q)*.3215);o.rotation.x=q}}
  const rim=new T.LatheGeometry([[-.48,.232],[-.40,.215],[.38,.205],[.46,.222],[.5,.232]].map(([a,r])=>new T.Vector2(r,a*w)),72);const rm=M.rim.clone();rm.side=T.DoubleSide;add(rim,rm,x,TY,z,0,0,Math.PI/2);
  const face=x+s*w*.40;for(let i=0;i<5;i++)for(const d of [-.12,.12]){const q=i/5*Math.PI*2+d,o=add(new RoundedBoxGeometry(.028,.19,.026,3,.009),M.rim,face,TY+Math.cos(q)*.125,z+Math.sin(q)*.125);o.rotation.x=q+d*.35}
  add(new T.CylinderGeometry(.045,.045,.035,30),M.rim,face,TY,z,0,0,Math.PI/2);
  add(new T.CylinderGeometry(.165,.165,.026,60),M.disc,x-s*.03,TY,z,0,0,Math.PI/2);add(new T.CylinderGeometry(.085,.085,.05,40),M.sub,x-s*.045,TY,z,0,0,Math.PI/2);
  const cq=z===F?1:-1;box(.07,.13,.07,M.sub,x-s*.03,TY+.06,z-cq*.135,.02);
  if(drive&&floor!==0){const ring=add(new T.TorusGeometry(.243,.006,10,80),on,x+s*w*.47,TY,z,0,Math.PI/2)}
  // triangles et amortisseur
  between([s*.30,.24,z+.20],[s*(TR-.12),.24,z],.017,M.sub);between([s*.30,.24,z-.16],[s*(TR-.12),.24,z],.017,M.sub);
  const y1=z===F?.78:.62;between([s*(TR-.14),.30,z+.015],[s*(TR-.21),y1,z-.02],.024,M.sub);
  const n=new T.Vector3(s*(TR-.165),.45,z),p=[];for(let i=0;i<=130;i++){const q=i/130*Math.PI*2*5.5;p.push(new T.Vector3(n.x-s*i/130*.045+Math.cos(q)*.05,n.y+i/130*(y1-.47),n.z+Math.sin(q)*.05))}
  add(new T.TubeGeometry(new T.CatmullRomCurve3(p),260,.0085,8),M.sub);
 }
 for(const [z,a] of [[F,.24],[R,.26]]){const q=.33;tube([[q,.24,z+a],[q-.02,.24,z],[q,.24,z-a]],.026,M.sub);tube([[-q,.24,z+a],[-q+.02,.24,z],[-q,.24,z-a]],.026,M.sub);between([q,.24,z+a],[-q,.24,z+a],.024,M.sub);between([q,.24,z-a],[-q,.24,z-a],.024,M.sub)}
 }
 // carrosserie en verre : sections [z, demi-largeur basse, demi-largeur ceinture, hauteur ceinture, demi-largeur toit, hauteur toit]
 if(body){
  const st=[[2.275,.004,.004,.42,.003,.44],[2.272,.30,.28,.55,.22,.57],[2.265,.55,.50,.60,.42,.62],[2.24,.74,.68,.66,.56,.70],[2.08,.86,.82,.72,.62,.79],[1.7,.90,.88,.80,.66,.88],[1.2,.905,.895,.86,.68,.94],[.78,.905,.90,.90,.68,.985],[.55,.905,.90,.915,.64,1.10],[.25,.905,.90,.925,.60,1.30],[-.1,.905,.90,.935,.585,1.405],[-.6,.905,.90,.945,.58,1.42],[-1.2,.905,.90,.955,.565,1.40],[-1.75,.895,.88,.965,.54,1.355],[-2.02,.87,.84,.96,.52,1.27],[-2.2,.82,.78,.92,.56,1.02],[-2.27,.74,.70,.80,.56,.86],[-2.29,.60,.56,.62,.46,.66],[-2.295,.004,.004,.45,.003,.47]];
  const cv=[0,1,2,3,4].map(k=>new T.CatmullRomCurve3(st.map(a=>new T.Vector3(a[k+1],0,a[0])),false,'centripetal'));
  const N=120,K=56,pos=[],idx=[];
  for(let i=0;i<=N;i++){const u=i/N,[lw,bw,bh,rw,rh]=cv.map(c=>c.getPoint(u).x),z=cv[0].getPoint(u).z,lo=.19;
   const sec=new T.CatmullRomCurve3([[0,lo],[lw*.8,lo],[lw*.98,lo+.08],[lw,(lo+bh)/2],[bw,bh-.05],[bw*.965,bh],[rw+(bw-rw)*.45,bh+(rh-bh)*.55],[rw,rh-.03],[rw*.7,rh],[0,rh+.012]].map(([a,b])=>new T.Vector3(a,b,0)),false,'centripetal');
   for(let j=0;j<=K;j++){const p=sec.getPoint(j/K);pos.push(p.x,p.y,z)}}
  const V=pos.length/3;for(let i=0;i<V;i++)pos.push(-pos[i*3],pos[i*3+1],pos[i*3+2]);
  for(const o of [0,V])for(let i=0;i<N;i++)for(let j=0;j<K;j++){const a=o+i*(K+1)+j,b=a+K+1;o?idx.push(a,a+1,b,b,a+1,b+1):idx.push(a,b,a+1,b,b+1,a+1)}
  const g=new T.BufferGeometry();g.setAttribute('position',new T.Float32BufferAttribute(pos,3));g.setIndex(idx);g.computeVertexNormals();
  const gm=new T.ShaderMaterial({transparent:true,depthWrite:false,side:T.DoubleSide,uniforms:{c:{value:new T.Color(0xb9c8d6)}},vertexShader:'varying vec3 n,v;void main(){vec4 p=modelViewMatrix*vec4(position,1.);n=normalMatrix*normal;v=-p.xyz;gl_Position=projectionMatrix*p;}',fragmentShader:'varying vec3 n,v;uniform vec3 c;void main(){float f=1.-abs(dot(normalize(n),normalize(v)));float h=pow(max(0.,dot(normalize(n),normalize(vec3(-.35,.8,.45)))),18.);gl_FragColor=vec4(c,.045+.62*pow(f,2.6)+.10*h);}'});
  const o=new T.Mesh(g,gm);o.renderOrder=5;G.add(o);
  // arêtes : pare-brise, lunette, vitres, portes
  const lm=new T.MeshBasicMaterial({color:0xc6d3de,transparent:true,opacity:.42,depthWrite:false});
  const at=(z)=>{let lo=0,hi=1;for(let i=0;i<30;i++){const m=(lo+hi)/2;cv[0].getPoint(m).z>z?lo=m:hi=m}return cv.map(c=>c.getPoint(lo).x)};
  const line=p=>{const q=new T.Mesh(new T.TubeGeometry(new T.CatmullRomCurve3(p.map(a=>new T.Vector3(...a)),false,'centripetal'),60,.0055,6),lm);q.renderOrder=6;G.add(q)};
  for(const z of [.80,.02,-1.98,-2.17]){const [,bw,bh,rw,rh]=at(z);line([[rw,rh-.02,z],[rw*.6,rh+.005,z+(z>0?.03:-.02)],[0,rh+.014,z+(z>0?.05:-.03)],[-rw*.6,rh+.005,z+(z>0?.03:-.02)],[-rw,rh-.02,z]])}
  for(const s of [1,-1]){const belt=[],roof=[];for(let z=.76;z>=-2.05;z-=.14){const [,bw,bh,rw,rh]=at(z);belt.push([s*bw*.975,bh,z]);if(z<.62&&z>-1.98)roof.push([s*(rw+.012),rh-.045,z])}line(belt);line(roof);
   for(const z of [-.28,-1.12]){const [lw,bw,bh,rw,rh]=at(z);line([[s*(rw+.012),rh-.05,z-.04],[s*(rw+(bw-rw)*.5),bh+(rh-bh)*.5,z-.02],[s*bw*.975,bh,z],[s*lw,.62,z],[s*lw*.985,.30,z+(z<-1?.12:0)]])}
   const [lw,bw,bh]=at(.62);{const e=[];for(let i=0;i<=24;i++){const q=i/24*Math.PI*2;e.push([s*(.13+.105*Math.cos(q)),.575+.085*Math.sin(q),2.285-.05*Math.abs(.135+.095*Math.cos(q))])}line(e);line([[s*.36,.60,2.255],[s*.56,.66,2.235],[s*.74,.735,2.12],[s*.70,.64,2.20],[s*.50,.565,2.262],[s*.36,.60,2.255]])}line([[s*bw*.97,bh,.62],[s*lw,.6,.60],[s*lw*.98,.28,.50]])}
 }
 if(mask){const w=new T.MeshBasicMaterial({color:0xffffff,toneMapped:false}),k=new T.MeshBasicMaterial({color:0,side:T.DoubleSide});G.traverse(o=>{if(o.isMesh)o.material=o.material===on?w:k})}
 return S}
export function render(S,{cam,look,up,w,h,ortho,fov=24,exposure=.86}){
 const c=document.createElement('canvas'),r=new T.WebGLRenderer({canvas:c,alpha:true,antialias:true,preserveDrawingBuffer:true});r.setSize(w,h,false);r.setClearColor(0,0);r.toneMapping=T.ACESFilmicToneMapping;r.toneMappingExposure=exposure;
 const pm=new T.PMREMGenerator(r);S.environment=pm.fromScene(new RoomEnvironment(),.03).texture;S.environmentIntensity=.75;
 const k=new T.DirectionalLight(0xffffff,2.6);k.position.set(2.5,6,3);const l=new T.DirectionalLight(0xbfd4ff,1.2);l.position.set(-4,3,-3);S.add(k,l);
 const C=ortho?new T.OrthographicCamera(-ortho*w/h/2,ortho*w/h/2,ortho/2,-ortho/2,.1,50):new T.PerspectiveCamera(fov,w/h,.1,60);
 C.up.set(...up);C.position.set(...cam);C.lookAt(...look);r.render(S,C);const o=document.createElement('canvas');o.width=w;o.height=h;o.getContext('2d').drawImage(c,0,0);r.dispose();r.forceContextLoss();return o}
