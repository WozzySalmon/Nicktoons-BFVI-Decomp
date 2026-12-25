import re,subprocess,json
from pathlib import Path
R=Path('src/game')
def rd(n): return (R/f'Unk7F{n}.cpp').read_text()
def wr(n,s): (R/f'Unk7F{n}.cpp').write_text(re.sub(r'\n{3,}','\n\n',s).rstrip()+'\n')
def must(s,a,b): assert s.count(a)>=1,a; return s.replace(a,b,1)
p=Path('include/toshi/TFreeList.h'); s=p.read_text()
s=must(s,'    TINT m_iGrowSize;       // 0x14\n','    TINT m_iGrowSize;       // 0x14\n    TINT m_iUnk18;          // 0x18, set to 0 (Nicktoons Unite!\'s ends before it)\n').replace('0x18 bytes','0x1C bytes'); p.write_text(s)
# pooled strings
s=rd('176DF4'); s=must(s,'TFreeList TPooledString16::ms_oFreeList','''// The 16-bit pooled strings' functions aren't in the game, only their text:
// GCC emits the strings of functions the linker removes. As in Nicktoons
// Unite!, where the pool's are kept.
inline TPString16 TPString16::Create(TPString16Pool *a_pPool, TINT a_iNumber)
{
    TString16 strNumber;
    return Create(a_pPool, strNumber.Format(TS16_LITERAL("\\000%\\000d\\000"), a_iNumber));
}

static inline void PrintPooledString(TINT a_iIndex, const TWCHAR *a_wszString)
{
    TString16 strLine;
    strLine.Format(TS16_LITERAL("\\000[\\000%\\0004\\000d\\000]\\000 \\0000\\000x\\000%\\000p\\000 \\000%\\000s\\000\\n\\000"), a_iIndex, a_wszString, a_wszString);
}

TFreeList TPooledString16::ms_oFreeList'''); wr('176DF4',s)
s=rd('176ED8'); s=must(s,'TFreeList TPooledString8::ms_oFreeList','''// Removed by the linker: only its "%d" is left (as TPString16's).
static inline TPString8 CreateFromNumber(TPString8Pool *a_pPool, TINT a_iNumber)
{
    TString8 strNumber;
    return TPString8::Create(a_pPool, strNumber.Format("%d", a_iNumber));
}

TFreeList TPooledString8::ms_oFreeList'''); wr('176ED8',s)
# scripted camera
s=rd('02E5D8'); s=must(s,'    void StopAnimation();\n','    void StopAnimation();\n    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its 0.0f is left\n')
s=must(s,'TClass AScriptedCamera::ms_oClass(','TFLOAT AScriptedCamera::UnkStripped() { return 0.0f; }\n\nTClass AScriptedCamera::ms_oClass('); wr('02E5D8',s)
# projectile base
s=rd('15DC9C'); i=s.index('#include <new>'); s='''// Unit 0x7F15DC9C-0x7F15DDE0: AProjectile, the base of AGenericProjectile
// (game/Unk7F15C448.cpp), which implements its three pure virtual functions.
'''+s[i:]
s=must(s,'    virtual ~AProjectile() {};\n','    virtual ~AProjectile() {}\n\n    virtual void Unk7F15CD84(TObject *a_pUnk) = 0;\n    virtual void Unk7F15CF50(TFLOAT a_fUnk) = 0;\n    virtual void Unk7F15D2D4(TINT a_iUnk) = 0;\n'); wr('15DC9C',s)
# random
s=rd('0A103C'); s='''// Unit 0x7F0A103C-0x7F0A10D4: a random number generator.

#include <new>
#include "toshi/TRandom.h"

TRandom lbl_800CCF4C;

// Removed by the linker: only the constants of two TRandom::GetFloat calls
// are left.
static TSTRIPPED TFLOAT UnkStripped1() { return lbl_800CCF4C.GetFloat(); }
static TSTRIPPED TFLOAT UnkStripped2() { return lbl_800CCF4C.GetFloat(); }
'''; wr('0A103C',s)
p=Path('config/GU6E78/splits.txt'); t=p.read_text()
a='\t.dtors      start:0x7F1EB92C end:0x7F1EB930\n\t.bss        start:0x800CCF4C end:0x800CCFE0 align:4\n'; assert t.count(a)==1
t=t.replace(a,'\t.dtors      start:0x7F1EB92C end:0x7F1EB930\n\t.rodata     start:0x800550C0 end:0x800550F0\n\t.bss        start:0x800CCF4C end:0x800CCFE0 align:4\n'); p.write_text(t)
json.dump({"keep":"game/Unk7F020FAC","pieces":[
 {"name":"game/Unk7F020990","vm":"0x7F020990","ro":["0x80045C90","0x80045D28"],"desc":"// Unit 0x7F020990-0x7F020FAC: the sound banks loaded from .fsb files."},
 {"name":"game/Unk7F020FAC","vm":"0x7F020FAC","ro":["0x80045D28","0x80045E24"],"desc":"// Unit 0x7F020FAC-0x7F021144: the game's memory pools."}],"override":{},"extra":{}},open('/dev/shm/cl_link/s6.json','w'))
