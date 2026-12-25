# survey.py: NonMatching units: size, bad_alloc blocks their code reads, group B bytes, counted/total functions, has .rodata range
import re,json,struct,subprocess,collections,glob
cfg=open('configure.py').read(); nm=set(re.findall(r'Object\(NonMatching, "(game/\w+|toshi/\w+)\.cpp"',cfg))
sp=open('config/GU6E78/splits.txt').read(); U={}
for m in re.finditer(r'^(\S+?)\.cpp:\n((?:\t.*\n)+)',sp,re.M):
    U[m[1]]={k:(int(a,16),int(b,16)) for k,a,b in re.findall(r'\t(\.\w+)\s+start:0x(\w+) end:0x(\w+)',m[2])}
d=open('orig/GU6E78/main_vm.dol','rb').read()
sec=[]
for i in range(18):
    o,=struct.unpack('>I',d[i*4:i*4+4]); ad,=struct.unpack('>I',d[0x48+i*4:0x4c+i*4]); sz,=struct.unpack('>I',d[0x90+i*4:0x94+i*4])
    if sz: sec.append((o,ad,sz))
def at(a):
    for o,ad,sz in sec:
        if ad<=a<ad+sz: return a-ad+o
RO=(0x80042C60,0x8007C140)
o=at(RO[0]); blob=d[o:o+RO[1]-RO[0]]
bl=[RO[0]+m.start() for m in re.finditer(rb'bad_alloc\0',blob) if m.start()%4==0]
B=collections.Counter()
for x in json.load(open('/tmp/bl.json'))['items']:
    if x['group']=='B': B[x['unit']]+=x['size']
rep=json.load(open('build/GU6E78/report.json')); R={u['name'].split('main_vm/')[-1]:u for u in rep['units']}
import bisect
rows=[]
for u in sorted(nm,key=lambda u:U[u]['.vmtext'][0] if u in U and '.vmtext' in U[u] else 0):
    if u not in U or '.vmtext' not in U[u]: continue
    a,b=U[u]['.vmtext']; f=f'build/GU6E78/asm/{u}.s'
    try: t=open(f).read()
    except: continue
    blocks=set()
    for h in set(re.findall(r'\b(?:lbl_)(8004[2-9A-F]\w{3}|800[567]\w{4})\b',t)):
        v=int(h,16)
        if RO[0]<=v<RO[1]:
            i=bisect.bisect_right(bl,v)-1; blocks.add(i)
    if '.rodata' in U[u]:
        for i,v in enumerate(bl):
            if U[u]['.rodata'][0]<=v<U[u]['.rodata'][1]: blocks.add(i)
    src=glob.glob(f'src/{u}.cpp'); m=R.get(u,{}).get('measures',{})
    rows.append((u,b-a,len(blocks),min(blocks,default=0),max(blocks,default=0),B[u],m.get('matched_functions',0),m.get('total_functions',0),'.rodata' in U[u],bool(src)))
json.dump(rows,open('/tmp/survey.json','w'))
print(len(rows),'units; blocks',sum(r[2] for r in rows))
for r in sorted(rows,key=lambda r:-r[5]-(r[1]*0.02 if r[2]>1 else 0))[:45]: print(*r)
