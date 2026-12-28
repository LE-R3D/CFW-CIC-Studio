"""Write the example screens of the three themes (tests/theme-*.txt). The logo is the one of tests/s2-sport.txt."""
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
FIELDS=('style','weave','bezel','glow','ring','needle','car')
THEMES={
 'carbone':((0,0,1,60,25,0,1),'2c3136 0b0d0f 8f1d0c e8420f ffa23c ff6a2b ffe2b8 7f8c98'),
 'horizon':((1,0,0,45,10,1,1),'1f2a36 080b10 0d3d78 1f86d8 8ad4ff 5cb8f5 e6f6ff 7f8c98'),
 'nuit':((2,0,0,20,5,1,1),'000000 000000 5a2408 b84e12 ff8a3c ff8a3c ffb070 b06a3a')}
def line(name):
    values,colours=THEMES[name];return '#L3T '+''.join('%02x'%v for v in values)+colours.replace(' ','')
def panel(n,x=4,w=4,y=0,h=6):return f'text "{ {1:"Sport",2:"xDrive",3:"Temperatures",5:"Chronos",6:"Acces"}[n]}" {x} {y} {w} {h}\n#L2V {n:02d}\n'
DIALS='gauge power 0 0 4 6 min=0 max=294.1995\ngauge torque 8 0 4 6 min=0 max=800\n'
DETAIL='''page "Turbo"
gauge boost 0 0 4 4 min=0 max=3
number map 4 0 4 2
number boost_target 8 0 4 2
number baro 4 2 4 1
number iat 8 2 4 1
bar rpm 4 3 4 1 min=0 max=5000
bar maf 8 3 4 1
chart map,boost_target,maf 0 4 12 2
page "FAP"
number regen 0 0 4 2
number regen_distance 4 0 4 2
number dpf_diff 8 0 4 2
bar soot 0 2 4 1 min=0 max=40
bar ash 0 3 4 1 min=0 max=100
number egt_dpf 0 4 4 2
chart soot,ash,egt_dpf 4 2 8 4
page "Injection"
number injection 0 0 4 2
number rail 4 0 4 2
number rail_target 8 0 4 2
chart injection,rail,rail_target 0 2 12 2
'''+''.join(f'bar corr{i+1} {i%3*4} {4+i//3} 4 1 min=-5 max=5\n' for i in range(6))
LISTS='list "Affichages sport"\nvalue power\nvalue torque\nvalue boost\nvalue oil\nvalue coolant\n'
def model(name):
    logo=[l for l in (ROOT/'tests/s2-sport.txt').read_text().splitlines() if l.startswith(('#L2A','#L2D'))]
    badge='#L2I 0064e6e6e7ff6a2bffa23cffe2b8\n'
    if name=='carbone':
        body='page "Sport"\n'+DIALS+'text "CIC Sport" 4 0 4 1\n'+badge+'''number oil 4 1 2 2
number coolant 6 1 2 2
number boost 4 3 2 2 min
number rpm 6 3 2 2
shift rpm 4 5 4 1 min=0 max=5000
'''.replace(' min\n','\n')+'page "xDrive"\n'+DIALS+panel(2)+'page "Chronos"\n'+DIALS+panel(5)
    elif name=='horizon':
        body='''page "Sport"
number rpm 0 0 5 3
number boost 5 0 3 3
shift rpm 0 3 8 1 min=0 max=5000
number oil 0 4 2 2
number coolant 2 4 2 2
number iat 4 4 2 2
number power 6 4 2 2
'''+panel(2,8)+'''page "Therm."
number oil 0 0 4 3
number coolant 4 0 4 3
number iat 8 0 4 3
chart oil,coolant,iat 0 3 12 3
page "Chronos"
'''+DIALS+panel(5)
    else:
        logo=[];body='''page "Nuit"
number rpm 3 0 6 3
shift rpm 1 3 10 1 min=0 max=5000
number oil 0 4 3 2
number coolant 3 4 3 2
number boost 6 4 3 2
number power 9 4 3 2
page "Sport"
'''+DIALS+panel(1)+'page "xDrive"\n'+DIALS+panel(2)
    if name=='horizon':logo=[]
    return '\n'.join(['LIVESCREENS 1',line(name),*logo])+'\n'+body+DETAIL+LISTS
if __name__=='__main__':
    for name in THEMES:
        text=model(name);assert len(text)<16384;(ROOT/f'tests/theme-{name}.txt').write_text(text,newline='\n');print(name,len(text))
