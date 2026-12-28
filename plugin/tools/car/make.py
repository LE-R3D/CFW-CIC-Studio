"""Make src/s2_theme_car.h from touring.svg; the saloon is the same drawing with another roof.
Needs Pillow and a Chrome or Chromium: CHROME=/path/to/chrome python3 tools/car/make.py"""
import os,subprocess,tempfile
from pathlib import Path
from PIL import Image
HERE=Path(__file__).resolve().parent;TMP=tempfile.mkdtemp()
s=(HERE/'touring.svg').read_text()
# grille/lamps neutral, tail lamps pure white = marked red in code
s=s.replace('fill="#d7231d" stroke="#ff7a6b"','fill="#fff" stroke="#fff"')
sal=s.replace('M47 164 C62 156 108 156 123 164 L122.500 300 C122 314 121 320 119 327 C106 322 64 322 51 327 C49 320 48 314 47.500 300Z','M47 164 C62 156 108 156 123 164 L121 262 C108 256 62 256 49 262Z')
sal=sal.replace('M33.500 134 L43 166 L43.500 300 C40 318 37 326 34.500 330 L33 262Z M136.500 134 L127 166 L126.500 300 C130 318 133 326 135.500 330 L137 262Z','M33.500 134 L43 166 L45 262 L35 294Z M136.500 134 L127 166 L125 262 L135 294Z')
sal=sal.replace('M50 330 C64 325 106 325 120 330 L127 348 C108 354 62 354 43 348Z','M49 266 C62 260 108 260 121 266 L130 300 C108 308 62 308 40 300Z')
sal=sal.replace('<path d="M50 168 V318 M120 168 V318" stroke="#dce5ed" stroke-width="1.700"/>','<path d="M38 306 C60 314 110 314 132 306 M46 352 C66 357 104 357 124 352" fill="none" stroke="#3a444d" stroke-width="1.300"/>').replace('M85 306 l-2.500 10 h5z','M85 250 l-2.500 9 h5z').replace('M33 208 H44 M33 264 H44 M126 208 H137 M126 264 H137','M33 208 H44 M126 208 H137')
H=os.environ.get('CHROME','chromium')
out='/* Generated from the drawings in tools/car: left half, light and coverage. */\n#define TH_CAR_W 60\n#define TH_CAR_H 268\n'
for n,t in (('touring',s),('saloon',sal)):
    t=t.replace('width="170" height="380"','width="680" height="1520"')
    open(f'{TMP}/{n}.svg','w').write(t)
    subprocess.run([H,'--headless','--no-sandbox','--default-background-color=00000000','--window-size=680,1520',f'--screenshot={TMP}/{n}.png',f'file://{TMP}/{n}.svg'],stderr=subprocess.DEVNULL,check=True)
    im=Image.open(f'{TMP}/{n}.png').convert('RGBA').crop((0,0,340,1520)).resize((60,268),Image.LANCZOS)
    o=[]
    for r,g,b,a in im.get_flattened_data():
        l=(r*77+g*150+b*29)>>8; o+= [min(255,int(l/152*140)) if l<152 else min(255,int(140+(l-152)/103*115)),a]
    out+=f'static const unsigned char th_car_{n}[]={{'+','.join(map(str,o))+'};\n'
(HERE.parents[1]/'src/s2_theme_car.h').open('w').write(out)
