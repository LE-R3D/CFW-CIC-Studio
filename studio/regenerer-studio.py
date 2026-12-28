"""CIC-Studio.html = the edited page with a copy of itself inside, for « Version hors ligne ».

  python3 regenerer-studio.py CIC-Studio-source-sans-copie-hors-ligne.html CIC-Studio.html
"""
import base64,sys
MARK="const OFFLINE_COPY='';"
page=open(sys.argv[1],encoding='utf8').read()
assert page.count(MARK)==1
open(sys.argv[2],'w',encoding='utf8').write(page.replace(MARK,"const OFFLINE_COPY='"+base64.b64encode(page.encode()).decode()+"';"))
