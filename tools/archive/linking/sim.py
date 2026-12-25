# sim.py UNIT: unmatched functions with their nearest sister-project functions (from /tmp/fz.json, /tmp/sim.json)
import json,sys
F=json.load(open('/tmp/fz.json')); S=json.load(open('/tmp/sim.json'))
r=json.load(open('build/GU6E78/report.json'))
for a in sys.argv[1:]:
    for x in r['units']:
        if not x['name'].endswith('Unk7F'+a): continue
        fz={q[0]:q[2] for q in F.get(x['name'],[])}; ex={q[0]:q for q in S.get(x['name'],[])}
        print('==',x['name'])
        for f in x.get('functions',[]):
            if f.get('fuzzy_match_percent',0)>=100: continue
            n=f['name']; e=ex.get(n)
            print(n[:60],f['size'],fz.get(n,''),(e[2]+str(e[3])+' '+e[4][0]+' '+e[4][1]) if e else '')
