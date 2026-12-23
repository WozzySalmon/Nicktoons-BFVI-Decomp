#!/usr/bin/env python3
"""Global register allocation order of one function's values that live across calls.

Usage: tools/regprio.py SRC FUNC

Prints, highest first: priority (floor(log2(refs)) * refs / live length),
pseudo register, refs, live length, the hard register it got (None = stack),
"user" for a source variable, and what sets it (from the loop pass). Compare
the order with the original's registers (r31 is given out first): a value that
got a lower register there had a lower priority, so look for a longer life
(one variable shared by two loops) or fewer uses. See "One variable for two
loops" in docs/prodg/regs_loads_stores.md.
"""
import math
import re
import subprocess
import sys

src,fn=sys.argv[1:3]
o=subprocess.run(['tools/rtlinspect.py',src,fn,'--pass','lreg','--regs'],capture_output=True,text=True).stdout
g=subprocess.run(['tools/rtlinspect.py',src,fn,'--pass','greg','--raw'],capture_output=True,text=True).stdout
disp=dict(re.findall(r'(\d+) in (\d+)',g[g.find('Register dispositions'):][:9000]))
d=subprocess.run(['tools/rtlinspect.py',src,fn,'--pass','loop','--raw'],capture_output=True,text=True).stdout
R=[]
for m in re.finditer(r'Register (\d+) used (\d+) times across (\d+) insns(.*)',o):
    r,n,l,x=int(m[1]),int(m[2]),int(m[3]),m[4]
    if 'crosses' not in x or 'FLOAT_REGS or none' in x: continue
    R.append((math.floor(math.log2(n))*n/l,r,n,l,disp.get(str(r)),' user' if 'user' in x else '', 'block' if 'in block' in x else ''))
for t in sorted(R,reverse=True):
    m=re.search(r'\(set \(reg[^ ]* %d\)\s+(\(.*?\))\s*\)? *-?\d* '%t[1],d,re.S)
    mm=re.search(r'\(set \(reg(?:/\w)*:\w+ %d\)(.{0,90})'%t[1],d,re.S)
    print('%.4f'%t[0],*t[1:], re.sub(r'\s+',' ',mm[1]) if mm else '')
