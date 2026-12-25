# sib.py BASE UNIT...: functions of UNIT whose normalised code equals one of BASE's are named; others printed compactly
import sys,re
a=sys.argv[1:]; sys.argv=['x']; sys.path.insert(0,'/dev/shm/cl_link'); import kit
N=lambda s:re.sub(r'(lbl|fn)_[0-9A-F]{8}|= [^|]*','X',s)
def T(u): return {f:kit.compact(l) for f,l in kit.asm('game/Unk7F'+u).items()}
B=T(a[0]); K={}
for f,t in B.items(): K.setdefault(N(t),f)
for u in a[1:]:
    print('=====',u)
    for f,t in T(u).items():
        if f.startswith(('_GLOBAL','__static','CreateT','Init','Deinit','GetClass')): continue
        k=K.get(N(t))
        d=''
        if k:
            x,y=B[k].split(' | '),t.split(' | '); d=' | '.join(q for p,q in zip(x,y) if p!=q and 'la r9' not in q and 'la r11' not in q)
        print('--',f,('same as '+k+'  '+d) if k else t[:1800])
