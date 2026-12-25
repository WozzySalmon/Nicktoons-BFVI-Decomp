# glob.py UNIT...: rename a unit's _GLOBAL_.I/.D symbols to the compiled object's names
import re,subprocess,sys
for u in sys.argv[1:]:
    o=subprocess.run(['build/binutils/powerpc-eabi-nm',f'build/GU6E78/src/game/Unk7F{u}.o'],capture_output=True,text=True).stdout
    t=open(f'build/GU6E78/asm/game/Unk7F{u}.s').read(); p='config/GU6E78/symbols.txt'; s=open(p).read()
    for k in 'ID':
        m=re.search(rf'(_GLOBAL_\.{k}\.\S+)',o); a=re.search(rf'\.fn (_GLOBAL_\.{k}\.\S+?), \w+\n.*?/\* (\w+) ',t,re.S)
        if m and a:
            s2=re.sub(rf'^\S+ = \.vmtext:0x{a[2]};',lambda _:f'{m[1]} = .vmtext:0x{a[2]};',s,flags=re.M)
            if s2!=s: print(u,k,m[1][:70]); s=s2
    open(p,'w').write(s)
