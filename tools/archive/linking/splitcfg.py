# splitcfg.py UNIT NEW VM RO: NEW (address name) takes UNIT's code from VM and .rodata from RO, and its ctors/dtors/bss
import sys,re
u,n,vm,ro=sys.argv[1:5]
p='config/GU6E78/splits.txt'; t=open(p).read()
i=t.index(f'game/Unk7F{u}.cpp:'); j=t.index('\n\n',i)+2; blk=t[i:j]
g=lambda s: re.search(r'\t'+re.escape(s)+r'\s+start:(\w+) end:(\w+)',blk)
v=g('.vmtext'); r=g('.rodata'); rest=[l for l in blk.split('\n')[1:] if l.strip() and '.vmtext' not in l and '.rodata' not in l]
new=f'game/Unk7F{u}.cpp:\n\t.vmtext     start:{v[1]} end:{vm}\n\t.rodata     start:{r[1]} end:{ro}\n\ngame/Unk7F{n}.cpp:\n\t.vmtext     start:{vm} end:{v[2]}\n'
pre=[l for l in rest if '.ctors' in l or '.dtors' in l]; post=[l for l in rest if l not in pre]
new+='\n'.join(pre+[f'\t.rodata     start:{ro} end:{r[2]}']+post)+'\n\n'
open(p,'w').write(t[:i]+new+t[j:])
p='configure.py'; c=open(p).read(); l=re.search(rf'            Object\(\w+, "game/Unk7F{u}\.cpp"[^\n]*\n',c)[0]
open(p,'w').write(c.replace(l,l+f'            Object(NonMatching, "game/Unk7F{n}.cpp"),\n'))
p='config/GU6E78/symbols.txt'; y=open(p).read(); a=int(ro,16)
if not re.search(rf' = \.rodata:0x{a:08X};',y):
    L=y.split('\n')
    for k,x in enumerate(L):
        m=re.match(r'(\S+) = \.rodata:0x(\w+); // type:object size:0x(\w+)(.*)',x)
        if m and int(m[2],16)<a<int(m[2],16)+int(m[3],16):
            b=int(m[2],16); L[k]=f'{m[1]} = .rodata:0x{b:08X}; // type:object size:0x{a-b:X}'; L.insert(k+1,f'lbl_{a:08X} = .rodata:0x{a:08X}; // type:object size:0x{b+int(m[3],16)-a:X}'); print('cut',m[1]); break
    open(p,'w').write('\n'.join(L))
