# strip.py HEADER CLASS: move a class's inline member bodies out (TSTRIPPED + inline after), so they aren't emitted by the vtable's file
import re,sys
p,c=sys.argv[1:3]; s=open(p).read()
m=re.search(r'(class|struct) %s\b[^;{]*\{'%c,s); i=m.end(); d=1; j=i
while d: d+= {'{':1,'}':-1}.get(s[j],0); j+=1
body=s[i:j-1]; out=[]
def f(m):
    ind,ret,name,args,cst,b=m.groups()
    if ret.strip().split()[0] in('virtual','static','return','typedef'): return m[0]
    r=ret.strip()
    if r.split()[0] in nested: r=c+'::'+r
    out.append(f"inline {r}{'' if r[-1] in '*&' else ' '}{c}::{name}({args}){cst}\n{{\n    {b.strip()}\n}}\n")
    return f"{ind}{ret}{name}({args}){cst} TSTRIPPED;\n"
nested=re.findall(r'\n    (?:struct|enum|class) (\w+)',body)
body=re.sub(r'^(    )((?:const )?\w[\w:]* [*&]?)(\w+)\(([^)\n]*)\)( const)? \{ (.*) \}\n',f,body.replace(' const) {',' const) {') ,flags=re.M) if False else re.sub(r'^(    )((?:const )?\w[\w:]* [*&]?)(\w+)\(([^)\n]*)\)((?: const)?) \{ (.*) \}\n',f,body,flags=re.M)
s=s[:i]+body+s[j-1:]
k=s.index(';',s.index(body)+len(body))+1; k=s.index('\n',k)+1
s=s[:k]+'\n'+'\n'.join(out)+s[k:]
open(p,'w').write(s); print(len(out),'moved')
