# stale.py: fn_/lbl_ labels in src and include that no symbol has any more, with the symbol now at that address
import re,glob,os
os.chdir('/root/projects/Nicktoons_BFVI_Decomp')
s=open('config/GU6E78/symbols.txt').read(); names=set(re.findall(r'^(\S+) = ',s,re.M)); at={m[2]:m[1] for m in re.finditer(r'^(\S+) = \S+:0x(\w+);',s,re.M)}
for f in glob.glob('src/**/*.cpp',recursive=True)+glob.glob('include/**/*.h',recursive=True):
    t=open(f).read(); t2=re.sub(r'//.*','',t)
    for n in sorted(set(re.findall(r'\b(?:fn|lbl)_[0-9A-F]{8}\b',t2))):
        if n not in names: print(f,n,'->',at.get(n.split('_')[1]))
