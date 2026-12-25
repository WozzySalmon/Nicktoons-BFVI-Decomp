import re,subprocess
from pathlib import Path
R=Path('src/game')
def rd(n): return (R/f'Unk7F{n}.cpp').read_text()
def wr(n,s): (R/f'Unk7F{n}.cpp').write_text(re.sub(r'\n{3,}','\n\n',s).rstrip()+'\n')
def cut(s,a,b):
    i=s.index(a); j=s.index(b,i) if b else len(s); return s[i:j]
p=Path('include/toshi/TSkeleton.h'); h=p.read_text()
f=cut(h,'    void SetName(const TCHAR *a_szName)\n','    static TVector4 ms_vTranslationScale'); h=h.replace(f,'    // Defined in the file that uses it: no other has its "[ERROR]" text.\n    void SetName(const TCHAR *a_szName);\n\n'); p.write_text(h)
s=rd('17910C'); k=s.index('pLibrary->SetName(a_szName)'); k=s.rfind('\n\n',0,s.rfind('\nTKeyframeLibrary *TKeyframeLibrary::CreateFromData',0,k)+1)+2
body='\n'.join(l[4:] for l in f.rstrip().split('\n')).replace('void SetName(','inline void TKeyframeLibrary::SetName(')
s=s[:k]+body+'\n\n'+s[k:]; wr('17910C',s)
for a,b in (('0DA858','4'),('0E0B0C','5')):
    print(subprocess.run(['tools/splitunit.py',f'game/Unk7F{a}',f'/dev/shm/cl_link/s{b}.json','--write'],capture_output=True,text=True).stdout[-200:])
# --- sand grunt
s=rd('0DA858'); t=rd('0DA93C')
head='\n#include <new>\n#include "toshi/TObject.h"\n#include "toshi/TVector4.h"\n'
sched='#include "toshi/TScheduleTask.h"\n#include "toshi/TScheduleEntry.h"\n#include "toshi/TScheduleTable.h"\n'
cls=cut(s,'class TUnk7F0DA858;\n','TUnk7F0DA858::TUnk7F0DA858()')
funs=s[s.index('TUnk7F0DA858::TUnk7F0DA858()'):]
sh=cls[:cls.index('class TUnkRootData')]; rest=cls[cls.index('class TUnkRootData'):]
Path('include/game/TUnk7F0DA858.h').write_text('''#ifndef GAME_TUNK7F0DA858_H
#define GAME_TUNK7F0DA858_H

#include "toshi/TObject.h"
#include "toshi/TVector4.h"

'''+re.sub(r'\n{3,}','\n\n',sh).strip().replace('    TINT Unk7F0D0A70() __asm__("fn_7F0D0A70");\n','    TINT Unk7F0D0A70() __asm__("fn_7F0D0A70");\n    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left\n')+'\n\n#endif\n')
wr('0DA858',s.split('\n')[0]+'\n\n#include <new>\n#include "game/TUnk7F0DA858.h"\n\n'+funs.rstrip()+'\n\nTFLOAT TUnk7F0DA858::UnkStripped() { return -1.0f; }\n')
g=t[t.index('TUnk7F0DA93C::TUnk7F0DA93C()'):]
i=g.index('void TUnk7F0DA93C::UnkSlot11'); j=g.index('void TUnk7F0DA93C::UnkSlot15'); k=g.index('TScheduleEntry *TUnk7F0DA93C::UnkSlot05')
g=g[:i]+g[j:k].rstrip()+'\n\n'+g[i:j].rstrip()+'\n\n'+g[k:]
wr('0DA93C',t.split('\n')[0]+'\n\n#include <new>\n#include "game/TUnk7F0DA858.h"\n'+sched+'\nextern TVector4 lbl_800CFFF0 __asm__("_8TVector4.VEC_ZERO");\n\nextern const TUINT32 lbl_80136B90[] __asm__("lbl_80136B90");\n\nTScheduleTable lbl_800CD678;\n\n'+rest.rstrip()+'\n\n'+g)
# --- volcanic grunt
b,c,m=rd('0E0B0C'),rd('0E0DD0'),rd('0E0EC8')
types=cut(m,'struct TGruntMissileData {','class AVolcanicGruntMeleeBehaviour'); beh=cut(m,'class AVolcanicGruntMeleeBehaviour','class TUnk7F0DA93C'); sch=cut(m,'class TUnk7F0DA93C','class AVolcanicGruntMissile : public')
Path('include/game/TGruntMissileData.h').write_text('#ifndef GAME_TGRUNTMISSILEDATA_H\n#define GAME_TGRUNTMISSILEDATA_H\n\n#include "toshi/TVector4.h"\n\n// The volcanic grunt\'s tuning data, and the bases of its behaviour and\n// schedules that read it.\n'+types.rstrip()+'\n\n#endif\n')
m=m.replace(types,'').replace(beh,'').replace(sch,''); m=re.sub(r'^(// Unit[^\n]*\n)#include <new>\n(?:#include[^\n]*\n)+',r'\1\n#include <new>\n#include "toshi/TTextureNames.h"\n#include "toshi/TObject.h"\n#include "toshi/TModelInstance.h"\n#include "toshi/TSkeleton.h"\n#include "game/TGruntMissileData.h"\n',m)
wr('0E0EC8',m)
def strip(s): return s.split('\n')[0]+'\n\n#include <new>\n#include "game/TGruntMissileData.h"\n\n', s[s.index('AVolcanicGruntMelee',s.index('#include')):]
st='    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left\n'
def tail(s): 
    ls=[l for l in s.split('\n')[1:] if not l.startswith('#include')]; return '\n'.join(ls).strip('\n')
wr('0E0B0C',b.split('\n')[0]+'\n\n#include <new>\n#include "game/TGruntMissileData.h"\n\n'+beh.rstrip()[:-2]+st+'};\n\n'+tail(b)+'\n\nTFLOAT AVolcanicGruntMeleeBehaviour::UnkStripped() { return -1.0f; }\n')
wr('0E0DD0',c.split('\n')[0]+'\n\n#include <new>\n#include "game/TGruntMissileData.h"\n\n'+sch.rstrip()[:-2]+st+'};\n\n'+tail(c)+'\n\nTFLOAT AVolcanicGruntMeleeSchedule::UnkStripped() { return -1.0f; }\n')
