import subprocess,re
p='src/game/Unk7F14E714.cpp'; K=open('/dev/shm/net1.cpp').read()
def chk(k,t):
    open(p,'w').write(t)
    o=subprocess.run(['tools/fncmp.py',p,'--all','-q'],capture_output=True,text=True).stdout
    b=[l.split()[0][:30] for l in o.splitlines() if l.startswith('  ') and 'differs' in l]
    subprocess.run(['ninja','build/GU6E78/src/game/Unk7F14E714.o'],capture_output=True)
    f=subprocess.run(['python3','tools/fnorder.py','game/Unk7F14E714'],capture_output=True,text=True).stdout
    w=[l for l in f.splitlines() if '!!' in l]; print(k,'differ',b,'order off',len(w),' | '.join(x[7:32].strip()+' / '+x.split('|')[1][8:34].strip() for x in w[:3]))
i1=K.index('TBOOL AAINetwork::Unk7F14F2EC(')
e='    if (m_oAStarPool.IsEmpty())\n        FillAStarPool();\n'
V={'endbegin':K[:i1]+K[i1:].replace(e,'    if (m_oAStarPool.End() == m_oAStarPool.Begin())\n        FillAStarPool();\n',1),
'beginend':K[:i1]+K[i1:].replace(e,'    if (m_oAStarPool.Begin() == m_oAStarPool.End())\n        FillAStarPool();\n',1)}
lp='    while (!oOpenList.IsEmpty()'
for k,t in V.items(): chk(k,t)
open(p,'w').write(K)
