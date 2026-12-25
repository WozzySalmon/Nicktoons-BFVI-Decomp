import subprocess,re
H='include/toshi/T2SortedList.h'; K=open('/dev/shm/T2SortedList.keep').read()
a='''        Iterator it;
        for (it = T2DList<T>::Begin(); it != T2DList<T>::End(); ++it) {
            if (SortResults()(*a_pValue, *(T *)it) < 0)
                break;
        }
'''
assert a in K
V={'keep':a,
'endvar':a.replace('        Iterator it;\n','        Iterator end = T2DList<T>::End();\n        Iterator it;\n').replace('it != T2DList<T>::End()','it != end'),
'endit':a.replace('        Iterator it;\n','        Iterator it = T2DList<T>::End();\n'),
'rev':a.replace('it != T2DList<T>::End()','T2DList<T>::End() != it'),
'initend':a.replace('        Iterator it;\n        for (it = T2DList<T>::Begin(); it','        Iterator end = T2DList<T>::End(), it = T2DList<T>::Begin();\n        for (; it').replace('T2DList<T>::End(); ++it','end; ++it'),
'init':a.replace('        Iterator it;\n        for (it = T2DList<T>::Begin(); it','        Iterator it = T2DList<T>::Begin();\n        for (; it'),
'while':a.replace('        for (it = T2DList<T>::Begin(); it != T2DList<T>::End(); ++it) {\n','        it = T2DList<T>::Begin();\n        while (it != T2DList<T>::End()) {\n').replace('                break;\n        }','                break;\n            ++it;\n        }'),
'noqual':a.replace('T2DList<T>::Begin()','this->Begin()').replace('T2DList<T>::End()','this->End()')}
for k,v in V.items():
    open(H,'w').write(K.replace(a,v))
    o=subprocess.run(['tools/fncmp.py','src/game/Unk7F14E714.cpp','--all','-q'],capture_output=True,text=True).stdout
    b=sum('differs' in l for l in o.splitlines() if l.startswith('  '))
    subprocess.run(['ninja','build/GU6E78/src/game/Unk7F14E714.o'],capture_output=True)
    f=subprocess.run(['python3','tools/fnorder.py','game/Unk7F14E714'],capture_output=True,text=True).stdout
    w=[l for l in f.splitlines() if '!!' in l]; print(k,'differ',b,'order lines off',len(w),' | '.join(x[7:30].strip() for x in w[:4]))
open(H,'w').write(K)
