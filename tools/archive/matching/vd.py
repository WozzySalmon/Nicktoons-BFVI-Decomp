import json,sys
a,b=[json.load(open(x)) for x in sys.argv[1:3]]
for s in a:
    if not isinstance(b.get(s),dict):
        if isinstance(a[s],dict) and a[s]: print('NOCOMPILE',s,str(b.get(s)).strip()[-120:].replace('\n',' '))
        continue
    for f in a[s]:
        x,y=a[s][f],b[s].get(f,999)
        if x!=y: print('FIXED ' if y==0 else 'BROKEN' if x==0 else 'closer' if y<x else 'worse ',s,f[:60],x,'->',y)
