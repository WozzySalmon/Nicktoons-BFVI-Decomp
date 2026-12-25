import subprocess,sys,re,glob,json,os
from concurrent.futures import ThreadPoolExecutor
root=sys.argv[1]; out=sys.argv[2]; extra=sys.argv[3:]
os.chdir(root); srcs=sorted(glob.glob('src/game/*.cpp'))
def one(s):
    o=subprocess.run(['python3','tools/fncmp.py',s,'--all','-q',*(['--']+extra if extra else [])],capture_output=True,text=True)
    r={}
    for l in o.stdout.splitlines():
        m=re.match(r'\s+(\S+)\s+(VERIFIED|UNVERIFIED|differs|MISSING)\s+(?:(\d+) vs (\d+) insns, (\d+) differ)?',l)
        if m: r[m[1]]=0 if m[2]!='differs' and m[2]!='MISSING' else (999 if m[2]=='MISSING' else 1+int(m[5])+20*abs(int(m[3])-int(m[4])))
    return s,r or (o.stdout+o.stderr)[-200:]
with ThreadPoolExecutor(20) as ex: res=dict(ex.map(one,srcs))
json.dump(res,open(out,'w')); print(sum(isinstance(v,dict) for v in res.values()),'files',sum(x==0 for v in res.values() if isinstance(v,dict) for x in v.values()),'match')
