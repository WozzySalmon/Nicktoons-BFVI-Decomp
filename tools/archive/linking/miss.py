import json,re,sys
rep=json.load(open('build/GU6E78/report.json'))
for l in open('/tmp/cl_fd.txt'):
    p=l.split(); n=p[1]
    u=next(x for x in rep['units'] if x['name']=='main_vm/'+n)
    f=u['functions']
    ms=[x for x in f if x.get('fuzzy_match_percent',0)<100]
    miss=[x for x in ms if not x.get('fuzzy_match_percent')]
    print(int(p[0]),n,'fns',len(f),'bytes',sum(int(x['size']) for x in f),'| unwritten',len(miss),sum(int(x['size']) for x in miss),'| partial',len(ms)-len(miss),'| biggest',max([int(x['size']) for x in miss] or [0]))
