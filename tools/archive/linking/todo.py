import json,re,sys
rep=json.load(open('build/GU6E78/report.json')); M=set(re.findall(r'Object\(Matching, "(game/\S+?)\.cpp"',open('configure.py').read())); r=[]
for u in rep['units']:
    n=u['name'].split('/',1)[-1]
    if not n.startswith('game/') or n in M: continue
    f=u['functions']; bad=[x for x in f if x.get('fuzzy_match_percent',0)<100 and not x['name'].startswith(('__static','_GLOBAL_'))]
    r.append((sum(int(x['size']) for x in bad),n[9:],len(bad),max([int(x['size']) for x in bad] or [0]),sum(int(x['size']) for x in f),next((x['name'].split('__C')[-1].lstrip('0123456789') for x in f if x['name'].startswith('GetClass__C')),'')))
r.sort(); print(len(r)); print('\n'.join(' '.join(map(str,x)) for x in r[:int(sys.argv[1]) if len(sys.argv)>1 else 60]))
