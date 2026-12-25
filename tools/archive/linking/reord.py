# reord.py UNIT...: put function definitions in original address order; anything without an address stays behind the definition before it
import sys,re,subprocess
sys.path.insert(0,'tools'); A=sys.argv[1:]
import splitunit as S
for u in A:
    n=u if '/' in u else 'game/Unk7F'+u
    p=f'src/{n}.cpp'; txt=open(p).read(); L=txt.split('\n')
    fns=S.original_functions(n); addr={}
    for a,m in fns: addr.setdefault(S.class_key(m),[]).append(a)
    g=subprocess.run(['grep','-rhoE',r'(~?\w+)\s*\([^;]*\)[^;]*__asm__\("fn_[0-9A-F]{8}"\)',p,'include'],capture_output=True,text=True).stdout
    lo,hi=min(a for a,_ in fns),max(a for a,_ in fns)
    for h in g.split('\n'):
        m=re.match(r'(~?\w+)\s*\(.*__asm__\("fn_([0-9A-F]{8})"\)',h)
        if m and lo<=int(m[2],16)<=hi: addr.setdefault('ASM:'+m[1],[]).append(int(m[2],16))
    first=max([i for i,l in enumerate(L) if l.startswith('#include')]+[0])+1
    ch=S.chunks(L,first); used=set(); groups=[]; head=[]
    pre=[]
    for c in ch:
        t='\n'.join(L[c['s']-1:c['e']]); a=None
        if not (t.rstrip().endswith(';') and '{' not in t) and not re.match(r'\s*(class|struct|enum|union|extern|typedef|template|static inline|inline)\b',re.sub(r'(//[^\n]*\n)+','',t)):
            m=re.search(r"^(?=[^/\s#])(?:.*?[\s*&])??((?:\w+::)?(?:operator\s*(?:\(\)|\[\]|[^\s(]+)|~?\w+))\s*\(",t,re.M)
            if m:
                k=m[1]; c2=addr.get(k) or addr.get('ASM:'+k.split('::')[-1]) or []
                mu=re.search(r'Unk(7F[0-9A-F]{6})$',k)
                if not c2 and mu: c2=[int(mu[1],16)] if lo<=int(mu[1],16)<=hi else []
                f=[x for x in sorted(set(c2)) if x not in used]
                if f: a=f[0]; used.add(a)
        if a is None: pre.append(t)
        else:
            if groups: groups[-1][1].extend(pre)
            else: head=pre
            pre=[]; groups.append([a,[t]])
    if groups: groups[-1][1].extend(pre)
    o=[g[0] for g in groups]; s=sorted(groups,key=lambda g:g[0])
    print(n,'already in order' if o==sorted(o) else f'reordered {sum(x!=y for x,y in zip(o,sorted(o)))} of {len(o)}')
    if o!=sorted(o):
        body='\n\n'.join('\n\n'.join(x.strip('\n') for x in g[1]) for g in s)
        hd='\n'.join(L[:first]).rstrip('\n')+'\n\n'+('\n\n'.join(x.strip('\n') for x in head)+'\n\n' if head else '')
        open(p,'w').write(hd+body+'\n')
