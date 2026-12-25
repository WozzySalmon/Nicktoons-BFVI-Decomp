import sys,re,os,subprocess
sys.path.insert(0,'/dev/shm'); sys.path.insert(0,'tools')
import fncmp; from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
def dis(unit,F,text,tag):
    q=f'/dev/shm/zzy_{tag}.cpp'; ob=q[:-3]+'o'; open(q,'w').write(text)
    ok,_=fncmp.compile_src(Path(q),'3.9.3',[],Path(ob),unit_override=unit,allow_fail=True); t=''
    if ok:
        t=subprocess.run(['build/binutils/powerpc-eabi-objdump','-d','--no-show-raw-insn',ob],capture_output=True,text=True).stdout
        i=t.find(f'<{F}>:'); t=t[i:t.find('\n\n',i)] if i>=0 else ''
    for f in(q,ob):
        try: os.remove(f)
        except OSError: pass
    return re.sub(r'(?m)^\s*[0-9a-f]+:\s*','',t)
def dis_all(unit,F,V,j=14):
    with ThreadPoolExecutor(j) as ex: return dict(ex.map(lambda kv:(kv[0],dis(unit,F,kv[1],kv[0])),V.items()))
