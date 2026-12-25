# vt.py ADDR...: slots of a vtable (offset:function, thunk delta if any); -d BASE: only slots differing from BASE's
import sys,struct
a=sys.argv[1:]; sys.argv=['x']; sys.path.insert(0,'/dev/shm/cl_link'); import kit
by={}
for k,x in kit.syms.items():
    if x[0] in ('.vmtext','.text'): by.setdefault(x[1],k)
def addr(s): return kit.syms[s][1] if s in kit.syms else int(s,16)
def slots(s):
    x=addr(s); r=[]; o=8
    while True:
        d,f=struct.unpack('>iI',kit.rd(x+o,8))
        if f not in by: break
        r.append((o,(d>>16) if d else 0,by[f])); o+=8
    return r
if __name__=='__main__':
    base=None
    if '-d' in a: i=a.index('-d'); base={o:n for o,_,n in slots(a[i+1])}; a=a[:i]+a[i+2:]
    for s in a: print(s,' '.join(f'{o:x}:{n}'+(f'({d})' if d else '') for o,d,n in slots(s) if not base or base.get(o)!=n))
