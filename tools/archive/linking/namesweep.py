import re,glob,subprocess,sys
from pathlib import Path
SKIP={'fn_7F0A00FC','fn_7F066560'}
rows=[]
for f in sorted(glob.glob('build/GU6E78/fncmp/*.txt')):
    for l in open(f):
        m=re.match(r'\s+(fn_[0-9A-F]{8})\s+(VERIFIED|UNVERIFIED)\s+(\d+) vs .*\[as (\S+)\]',l)
        if m and m[1] not in SKIP: rows.append((m[1],m[4]))
S=Path('config/GU6E78/symbols.txt'); done={}
local=[r for r in rows if r[1].startswith(('__static_init','_GLOBAL_'))]
for a,b in rows:
    if (a,b) in local: continue
    r=subprocess.run(['tools/rename.py',a,b],capture_output=True,text=True)
    if r.returncode: print('refused',a,b,(r.stdout+r.stderr).strip()[:150])
    else: done[a]=b
t=S.read_text()
for a,b in local:
    pat=re.compile(r'^%s( = [^\n]*)$'%a,re.M); assert len(pat.findall(t))==1,a
    t=pat.sub(lambda m:b+m[1]+('' if 'scope:local' in m[1] else ' scope:local'),t); done[a]=b
S.write_text(t)
n=0
for p in list(Path('src').rglob('*.cpp'))+list(Path('include').rglob('*.h')):
    s=p.read_text(errors='surrogateescape'); o=s
    s=re.sub(r'"(fn_[0-9A-F]{8})"',lambda m:'"%s"'%done.get(m[1],m[1]),s)
    if s!=o:
        for i,(x,y) in enumerate(zip(o.splitlines(),s.splitlines())):
            if x!=y: n+=1; print(f'{p}:{i+1}: {y.strip()[:150]}')
        p.write_text(s,errors='surrogateescape')
print(len(done),'renamed',n,'label refs updated')
