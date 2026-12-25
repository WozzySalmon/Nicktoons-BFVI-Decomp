# ra.py ADDR=NAME ...: rename whatever symbol is at ADDR
import re,subprocess,sys,os
os.chdir('/root/projects/Nicktoons_BFVI_Decomp')
for a in sys.argv[1:]:
    ad,n=a.split('=',1); s=open('config/GU6E78/symbols.txt').read()
    m=re.search(r'^(\S+) = \S+:0x%s;'%ad.upper().replace('0X',''),s,re.M)
    if not m: print('no symbol at',ad); continue
    if m[1]==n: continue
    r=subprocess.run(['python3','tools/rename.py',m[1],n],capture_output=True,text=True)
    if r.returncode: print('FAIL',a,(r.stdout+r.stderr).strip()[:200])
