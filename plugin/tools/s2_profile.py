"""Turn profiles/s2/xdrive.profile and xdrive-e.profile into xdrive.inc and xdrive-e.inc, the tables that src/s2_vehicle.h reads with.

  python tools/s2_profile.py           write it
  python tools/s2_profile.py --check   only tell whether it belongs to the present profile

The profiles are the only place with requests to the car. Anything but service 22, and for the E series 1A 80 and 21, is
refused here, and once more by n57_request_allowed() when the app sends it.
"""
import argparse
import re
import sys
from pathlib import Path

ROOT=Path(__file__).resolve().parents[1]
PROFILE=ROOT/'profiles/s2/xdrive.profile'
OUTPUT=ROOT/'profiles/s2/xdrive.inc'
PROFILE_E=ROOT/'profiles/s2/xdrive-e.profile'
OUTPUT_E=ROOT/'profiles/s2/xdrive-e.inc'

def octets(text,size):
    if not re.fullmatch('[0-9A-F]{%d}'%(size*2),text):raise ValueError('Wrong bytes: '+text)
    return list(bytes.fromhex(text))

def pair(request,prefix):
    """A read by identifier and the start of its reply."""
    q,p=octets(request,3),octets(prefix,3)
    if q[0]!=0x22 or p!=[0x62]+q[1:]:raise ValueError('Not a read by identifier: '+request)
    return q,p

def parse(text):
    lines=[l for l in text.splitlines() if l and not l.startswith('#')]
    if lines.pop(0)!='S2PROFILE 1':raise ValueError('Unknown profile version')
    fields,ecus,reads={},[],[]
    for line in lines:
        word,_,rest=line.partition(' ');a=rest.split()
        if word in ('name','tester','verified','evidence','source'):
            if word in fields:raise ValueError('Repeated: '+word)
            fields[word]=rest
        elif word=='ecu':
            if int(a[0])!=len(ecus) or not re.fullmatch('[A-Z]{1,8}',a[2]):raise ValueError(line)
            if a[5:]==['*']:a[5:]=[]
            ids=[int(x,16) for x in a[5:] if re.fullmatch('[0-9A-F]{6}',x)]
            if not (0<len(ids)==len(a)-5<=6 or (line.endswith(' *') and not ids)):raise ValueError(line)
            ecus.append((octets(a[1],1)[0],a[2],*pair(a[3],a[4]),ids))
        elif word=='read':
            if int(a[0])!=len(reads) or not 0<=int(a[1])<len(ecus) or not 4<=int(a[5])<=64:raise ValueError(line)
            q,p=pair(a[3],a[4])
            reads.append({'ecu':int(a[1]),'name':a[2],'q':q,'p':p,'size':int(a[5]),'value':None,'quality':(0,0)})
        elif word=='value':
            r=reads[int(a[0])];offset,width,mask,add=int(a[1]),int(a[2]),int(a[3],16),int(a[4])
            top=0 if a[5]=='-' else int(a[5])
            if r['value'] or not 3<=offset<=r['size']-width or width not in (1,2) or not 0<mask<1<<8*width:raise ValueError(line)
            r['value']=(offset,width,mask,add,top)
        elif word=='quality':
            r=reads[int(a[0])]
            if not 3<=int(a[1])<r['size'] or r['quality'][0]:raise ValueError(line)
            r['quality']=(int(a[1]),octets(a[2],1)[0])
        else:raise ValueError('Unknown line: '+line)
    if fields.get('verified')!='1' or fields.get('evidence')!='offline-bench-only' or len(ecus)!=2 or len(reads)!=3 or \
       any(r['value'] is None for r in reads):raise ValueError('Incomplete profile')
    return fields,ecus,reads

def generate():
    fields,ecus,reads=parse(PROFILE.read_text(encoding='ascii'))
    b=lambda v:'{'+','.join('0x%02x'%x for x in v)+'}'
    out=['/* Made by tools/s2_profile.py from profiles/s2/xdrive.profile. Do not edit. */',
         '/* %s. Source: %s. Evidence: %s. */'%(fields['name'],fields['source'],fields['evidence']),
         'static const S2Unit s2_unit[%d]={'%len(ecus)]
    for target,name,q,p,ids in ecus:
        out.append(' {0x%02x,%s,%s,%d,{%s}}, /* %s */'%(target,b(q),b(p),len(ids),','.join('0x%06x'%i for i in ids) or '0',name))
    out+=['};','static const S2Read s2_read[%d]={'%len(reads)]
    for r in reads:
        offset,width,mask,add,top=r['value']
        out.append(' {%d,%s,%s,%d,%d,%d,0x%x,%d,%d,%d,0x%02x}, /* %s */'%(r['ecu'],b(r['q']),b(r['p']),r['size'],
                   offset,width,mask,add,top,*r['quality'],r['name']))
    return '\n'.join(out+['};',''])

def parse_e(text):
    lines=[l for l in text.splitlines() if l and not l.startswith('#')]
    if lines.pop(0)!='S2PROFILE 2':raise ValueError('Unknown profile version')
    fields,ecu,units,reads={},None,[],[]
    for line in lines:
        word,_,rest=line.partition(' ');a=rest.split()
        if word in ('name','verified','evidence','source'):
            if word in fields:raise ValueError('Repeated: '+word)
            fields[word]=rest
        elif word=='ecu':
            if ecu or a[2:]!=['1A80','5A80']:raise ValueError(line)
            ecu=octets(a[0],1)[0]
        elif word=='unit':
            ids=[int(x,16) for x in a[2:] if re.fullmatch('[0-9A-F]{4}',x)]
            if int(a[0])!=len(units) or not 0<len(ids)==len(a)-2<=2:raise ValueError(line)
            units.append((a[1],ids))
        elif word=='read':
            unit,name,ask,prefix,low,high=a;n=len(ask)//2;q,p=octets(ask,n),octets(prefix,n)
            if name!=('TORQUE','TARGET','CLUTCH')[len(reads)%3] or int(unit)!=len(reads)//3 or p!=[q[0]+0x40]+q[1:] or \
               not ((n==2 and q[0]==0x21 and q[1] in (1,8,9)) or (n==3 and q[0]==0x22)) or \
               not n+(1 if name=='CLUTCH' else 2)<=int(low)<=int(high)<=64:raise ValueError(line)
            reads.append((name,q,p,int(low),int(high)))
        else:raise ValueError('Unknown line: '+line)
    if fields.get('verified')!='1' or fields.get('evidence')!='offline-bench-only' or ecu is None or len(units)!=2 or len(reads)!=6:
        raise ValueError('Incomplete profile')
    return fields,ecu,units,reads

def generate_e():
    fields,ecu,units,reads=parse_e(PROFILE_E.read_text(encoding='ascii'))
    b=lambda v:'{'+','.join('0x%02x'%x for x in v)+'}'
    out=['/* Made by tools/s2_profile.py from profiles/s2/xdrive-e.profile. Do not edit. */',
         '/* %s. Source: %s. Evidence: %s. */'%(fields['name'],fields['source'],fields['evidence']),
         '#define S2_E_TARGET 0x%02xu'%ecu,
         'static const unsigned s2_e_index[%d][2]={'%len(units)]
    out+=[' {%s}, /* %s */'%(','.join('0x%04x'%i for i in (ids+[0])[:2]),name) for name,ids in units]
    out+=['};','static const S2ReadE s2_e_read[%d][3]={'%len(units)]
    for u in range(len(units)):
        out.append(' {'+',\n  '.join('{%s,%s,%d,%d,%d}'%(b((q+[0])[:3]),b((p+[0])[:3]),len(q),low,high) for _,q,p,low,high in reads[3*u:3*u+3])+'},')
    return '\n'.join(out+['};',''])

def main():
    p=argparse.ArgumentParser(description=__doc__,formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--check',action='store_true')
    check=p.parse_args().check
    for output,text in ((OUTPUT,generate()),(OUTPUT_E,generate_e())):
        if not check:output.write_text(text,encoding='ascii',newline='\n')
        elif output.read_text(encoding='ascii')!=text:sys.exit(output.name+' is old: run python tools/s2_profile.py')

if __name__=='__main__':main()
