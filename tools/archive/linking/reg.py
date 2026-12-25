# reg.py [--log NOTE] [--save]: compare matched functions by address with the last saved set
import json,re,sys,os,subprocess
def cur(rep='build/GU6E78/report.json',sym=None):
    t=sym or open('config/GU6E78/symbols.txt').read()
    sp=open('config/GU6E78/splits.txt').read()
    A={}
    for m in re.finditer(r'^(\S+) = \.(?:vmtext|text):0x([0-9A-F]+);.*?size:0x([0-9A-F]+)',t,re.M): A.setdefault(m[1],[]).append((int(m[2],16),int(m[3],16)))
    U={}
    for m in re.finditer(r'^(\S+)\.cpp:\n((?:\t.*\n)+)',sp,re.M):
        r=re.search(r'\.(?:vmtext|text)\s+start:0x(\S+) end:0x(\S+)',m[2])
        if r: U[m[1]]=(int(r[1],16),int(r[2],16))
    out={}
    for u in json.load(open(rep))['units']:
        n=u['name'].split('/',1)[-1]
        if n not in U: continue
        a,b=U[n]
        for f in u.get('functions',[]):
            if f.get('fuzzy_match_percent',0)>=100:
                c=[x for x,s in A.get(f['name'],[]) if a<=x<b]
                if len(c)==1: out[f'{c[0]:08X}']=(n,f['name'],int(f['size']))
                else: print('unresolved',n,f['name'],len(c))
    return out
S='/dev/shm/cl_link/matched.json'
c=cur(); 
if os.path.exists(S):
    o=json.load(open(S)); g=[a for a in c if a not in o]; l=[a for a in o if a not in c]
    print(f'{len(c)} matched; gained {len(g)} ({sum(c[a][2] for a in g)} B), lost {len(l)}'); 
    for a in l: print('  LOST',a,o[a])
    if '--log' in sys.argv:
        note=sys.argv[sys.argv.index('--log')+1]
        have={r.split('\t')[2] for r in open('config/GU6E78/attempts.tsv') if '\tclaude\t' in r and '\tmatched\t' in r}
        n=0
        for a in sorted(g):
            if c[a][1].startswith(('__static_init','_GLOBAL_')) or a in have: continue
            r=subprocess.run(['tools/attempts.py','add',c[a][1],'claude','matched',note,'--unit',c[a][0]],capture_output=True,text=True); n+=r.returncode==0
            if r.returncode: print(r.stderr[-200:])
        print(n,'logged')
if '--save' in sys.argv or not os.path.exists(S): json.dump(c,open(S,'w')); print('saved',len(c))
