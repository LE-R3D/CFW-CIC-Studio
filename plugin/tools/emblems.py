"""Original emblems of the example screens, as the lines #L2A/#L2D of a screens file: python tools/emblems.py sport|altitude. Needs Pillow.

sport has four colours in #L2I: letters and needle, then the three parts of the dial. altitude has one."""
import sys
from PIL import Image,ImageDraw
K=8
def canvas(w,h):m=Image.new('L',(w*K,h*K),0);return m,ImageDraw.Draw(m)
def skew(m,s):
    w,h=m.size;return m.transform((w,h),Image.AFFINE,(1,s,-s*h,0,1,0),Image.NEAREST)
def letters(w,h,top,left,size,text,gap,t):
    """Straight strokes on a 10 x 14 grid; own drawing, no font."""
    G={'C':[[(10,0),(2,0),(0,2),(0,12),(2,14),(10,14)]],'I':[[(1,0),(1,14)]],'A':[[(0,14),(0,3),(3,0),(7,0),(10,3),(10,14)],[(0,9),(10,9)]],
       'L':[[(0,0),(0,14),(9,14)]],'T':[[(0,0),(10,0)],[(5,0),(5,14)]],'U':[[(0,0),(0,12),(2,14),(8,14),(10,12),(10,0)]],
       'D':[[(0,0),(7,0),(10,3),(10,11),(7,14),(0,14),(0,0)]],'E':[[(10,0),(0,0),(0,14),(10,14)],[(0,7),(8,7)]]}
    W={'I':2,'L':9}
    m,d=canvas(w,h);x=left;u=size/14
    for c in text:
        for line in G[c]:
            q=[((x+a*u)*K,(top+b*u)*K) for a,b in line]
            d.line(q,fill=255,width=int(t*K),joint='curve')
            for p in q:
                r=t*K/2;d.rectangle((p[0]-r,p[1]-r,p[0]+r,p[1]+r),fill=255)
        x+=W.get(c,10)*u+gap
    return m
def sport():
    w,h=224,80;out=Image.new('L',(w*K,h*K),0)
    def put(m,c):out.paste(c,mask=m)
    # a dial of blocks: colours 2, 3 and 4 along the scale
    cx,cy=42,43
    for i in range(9):
        a=150+i*27;m,d=canvas(w,h)
        d.arc([(cx-37)*K,(cy-37)*K,(cx+37)*K,(cy+37)*K],a,a+22,fill=255,width=11*K);put(m,2+i//3)
    m,d=canvas(w,h);d.polygon([(p*K,q*K) for p,q in ((36,38),(64,19),(46,49))],fill=255);d.ellipse([(cx-8)*K,(cy-7)*K,(cx+8)*K,(cy+9)*K],fill=255);put(m,1)
    put(skew(letters(w,h,13,87,34,'CIC',15,11),.22),1)
    for i,(a,b) in enumerate(((84,122),(127,165),(170,208))):
        m,d=canvas(w,h);d.rectangle([a*K,66*K,b*K,73*K],fill=255);put(skew(m,.22),2+i)
    return out,w,h
def altitude():
    w,h=240,40;m,d=canvas(w,h)
    d.polygon([(p*K,q*K) for p,q in ((0,39),(20,5),(28,18),(34,10),(52,39))],fill=255)
    d.polygon([(p*K,q*K) for p,q in ((14,22),(20,12),(26,22),(22,20),(19,25),(17,20))],fill=0)
    m.paste(255,mask=letters(w,h,11,66,20,'ALTITUDE',8.5,4));return m.point(lambda v:1 if v else 0),w,h
def lines(im,w,h):
    px=im.load();out=''
    for y in range(h):
        row=[]
        for x in range(w):
            v=[px[x*K+i,y*K+j] for i in (1,3,5,7) for j in (1,3,5,7)];z=v.count(0)
            row.append(0 if z>8 else max({c for c in v if c},key=v.count))
        last,n=row[0],0
        for c in row+[-1]:
            if c!=last or n==32:out+='%02x'%((last<<5)+n-1);last,n=c,0
            n+=1
    return ['#L2A %02x%02x'%(w,h)]+['#L2D '+out[i:i+200] for i in range(0,len(out),200)]
EMBLEMS={'sport':lines(*sport()),'altitude':lines(*altitude())}
if __name__=='__main__':print('\n'.join(EMBLEMS[sys.argv[1]]))
