import subprocess,os,re,itertools
def sweep(p,F,V,n=8,T=None,show=True,j=10):
    fs=[]
    for k,v in V.items(): q=f'/dev/shm/zzw_{os.getpid()}_{k}.cpp'; open(q,'w').write(v); fs.append(q)
    o=''.join(subprocess.run(['tools/fncmp.py',p,F,T or F,'--sweep',*fs[k:k+220],'-q','-j',str(j)],capture_output=True,text=True).stdout for k in range(0,len(fs),220))
    for q in fs: os.remove(q)
    L=[]; said=0
    for l in o.splitlines():
        m=re.search(r'zzw_\d+_(\S+)\.cpp\s+(\S+)\s+(\d+) vs (\d+) insns, (\d+) differ',l)
        if m: L.append((0 if m[2]=='VERIFIED' else 0.5 if m[2]=='UNVERIFIED' and m[5]=='0' else int(m[5])+30*abs(int(m[3])-int(m[4])),m[1]))
        elif 'ERROR' in l and not said: said=1; print(l[:220])
    L.sort()
    if show: print(F[:40],len(fs),'forms,',len(L),'compiled:',L[:n])
    return L
