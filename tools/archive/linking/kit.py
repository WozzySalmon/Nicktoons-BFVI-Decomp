# print a unit's source and the asm of its unwritten/unmatched functions, literals resolved
import sys,re,json,subprocess,struct
rep=json.load(open('build/GU6E78/report.json'))
from pathlib import Path
import functools
dol=Path('orig/GU6E78/main_vm.dol').read_bytes()
off=struct.unpack('>18I',dol[0:72]);adr=struct.unpack('>18I',dol[72:144]);siz=struct.unpack('>18I',dol[144:216])
def rd(a,n):
    for o,b,s in zip(off,adr,siz):
        if b<=a<b+s: return dol[o+a-b:o+a-b+n]
    return b''
def lit(a,sec):
    d=rd(a,96)
    if not d: return ''
    if sec in('.rodata','.sdata2','.data','.sdata'):
        w=struct.unpack('>I',d[:4])[0]
        z=d.split(b'\0')[0]
        if len(z)>=2 and all(32<=c<127 or c in(9,10) for c in z): return repr(z.decode())
        if d[0]==0 and 32<=d[1]<127:
            s=''
            for i in range(0,96,2):
                c=d[i]<<8|d[i+1]
                if not c: break
                s+=chr(c)
            if len(s)>1: return 'u'+repr(s)
        f=struct.unpack('>f',d[:4])[0]
        return f'{w:#x}/{f:.7g}f'
    return ''
syms={}
for l in open('config/GU6E78/symbols.txt'):
    m=re.match(r'(\S+) = (\S+):0x([0-9A-F]+);',l)
    if m: syms[m[1]]=(m[2],int(m[3],16))
def asm(n):
    t=subprocess.run(['build/binutils/powerpc-eabi-objdump','-dr','--no-show-raw-insn',f'build/GU6E78/obj/{n}.o'],capture_output=True,text=True).stdout
    f={};cur=None
    for l in t.splitlines():
        m=re.match(r'([0-9a-f]+) <(.+)>:$',l)
        if m: cur=f.setdefault(m[2],[]);base=int(m[1],16);continue
        if cur is None: continue
        m=re.match(r'\s+([0-9a-f]+):\s+(R_PPC\S+)\s+(\S+)',l)
        if m:
            s=m[3]; b=s.split('+')[0]
            x=syms.get(b); 
            if x and cur:
                add=int(s.split('+0x')[1],16) if '+0x' in s else 0
                v=lit(x[1]+add,x[0]) if '_vt' not in b else ''
                if 'HA' in m[2]: v=''
                if m[2]=='R_PPC_REL24' : cur[-1]=re.sub(r'\s[0-9a-f]+ <.*','',cur[-1])
                cur[-1]+=f'  ; {s}'+(f' = {v}' if v else '')
            elif cur and not s.startswith('.'): cur[-1]+=f'  ; {s}'
            continue
        m=re.match(r'\s+([0-9a-f]+):\s+(.*)',l)
        if m:
            i=re.sub(r'\s+',' ',m[2]); i=re.sub(r'\b([0-9a-f]+) <(.+?)(\+0x([0-9a-f]+))?>',lambda k:'.'+(k[4] or '0'),i)
            cur.append(f'{int(m[1],16)-base:3x} {i}')
    return f
def compact(ls):
    tg=set(re.findall(r'\.([0-9a-f]+)\b',' '.join(re.sub(r';.*','',l) for l in ls if re.match(r'\s*\w+ b(?!l)',l))))
    if not ls: return ''
    fr=re.search(r'stwu r1,-(\d+)\(r1\)',' '.join(ls[:3])); fr=int(fr[1]) if fr else 0
    out=[]
    for l in ls:
        o,i=l.strip().split(' ',1)
        lab='.'+o+': ' if o in tg else ''
        if re.match(r'(stwu r1,|mflr r0$|mtlr r0$|addi r1,r1,|lis r\d+,0 +; )',i) and not lab and not re.search(r'mtlr',i) or (fr and re.match(r'(lwz|stw) r0,%d\(r1\)$'%(fr+4),i)) or re.match(r'[ls]mw r\d+,\d+\(r1\)$',i):
            if i.startswith('stwu'): out.append(i)
            elif lab: out.append(lab)
            continue
        i=re.sub(r'^bl \S+\s+; ','CALL ',i)
        i=re.sub(r'^addi (r\d+),\1,0\s+; ',r'la \1 = ',i)
        i=re.sub(r'^(l\w+|st\w+) (\w+),0\(\w+\)\s+; (\S+)',r'\1 \2,[\3]',i)
        i=i.replace(' = 0x0/0f',' = 0f')
        i=re.sub(r'(\[lbl_801[^\]]*\]) = .*',r'\1',i)
        out.append(lab+i)
    t=' | '.join(out)
    return t.replace(' | mtlr r0 | blr',' | blr')
if __name__=='__main__':
    full='-a' in sys.argv; nos='-n' in sys.argv
    for n in [a for a in sys.argv[1:] if a[0]!='-']:
        if '/' not in n: n='game/Unk7F'+n
        u=next(x for x in rep['units'] if x['name']=='main_vm/'+n)
        print('='*20,n)
        if not nos: print(open(f'src/{n}.cpp').read())
        elif '-c' in sys.argv:
            t=open(f'src/{n}.cpp').read(); print(re.sub(r'//[^\n]*\n','',''.join(re.findall(r'(?:class|struct) \w+ [^;]*?\{.*?\n\};\n',t,re.S))))
            v=[l for l in syms if l.startswith('_vt.')]
            r=re.search(re.escape(n)+r'\.cpp:\n((?:\t.*\n)+)',open('config/GU6E78/splits.txt').read())
            q=re.search(r'\.rodata\s+start:0x(\S+) end:0x(\S+)',r[1])
            if q:
                a,b=int(q[1],16),int(q[2],16)
                d=rd(a,b-a); print('rodata head',d[:24], 'len',hex(b-a))
                byaddr={x[1]:k for k,x in syms.items() if x[0] in('.vmtext','.text')}
                for l in v:
                    if a<=syms[l][1]<b:
                        x=syms[l][1]; o=8; vs=[]
                        while x+o+4<b:
                            w=struct.unpack('>I',rd(x+o+4,4))[0]
                            if not w or w not in byaddr: break
                            vs.append(f'{o:x}:{byaddr[w]}'); o+=8
                        print(l,' '.join(vs[:0]+[x for x in vs if ":fn_" in x or u["name"][-6:] in x] if len(vs)>40 else vs))
        A=asm(n)
        for f in u['functions']:
            p=f.get('fuzzy_match_percent',0)
            if f['name'].startswith(('__static_init','_GLOBAL_')) and p>90: continue
            if p>=100 and not full: 
                if '-c' not in sys.argv: print('--',f['name'],'ok')
                continue
            print('--',f['name'],f['size'],p); print(compact(A.get(f['name'],[])) if '-c' in sys.argv else '\n'.join(A.get(f['name'],[])))
