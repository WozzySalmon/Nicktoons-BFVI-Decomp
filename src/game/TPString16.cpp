// Unit 0x7F176DF4-0x7F176ED8: TPString16 statics, ported from Nicktoons Unite.

#include <new>
#include "toshi/TMemory.h"
#include "toshi/TPString16.h"

// The 16-bit pooled strings' functions aren't in the game, only their text:
// GCC emits the strings of functions the linker removes. As in Nicktoons
// Unite!, where the pool's are kept.
inline TPString16 TPString16::Create(TPString16Pool *a_pPool, TINT a_iNumber)
{
    TString16 strNumber;
    return Create(a_pPool, strNumber.Format(TS16_LITERAL("\000%\000d\000"), a_iNumber));
}

static inline void PrintPooledString(TINT a_iIndex, const TWCHAR *a_wszString)
{
    TString16 strLine;
    strLine.Format(TS16_LITERAL("\000[\000%\0004\000d\000]\000 \0000\000x\000%\000p\000 \000%\000s\000\n\000"), a_iIndex, a_wszString, a_wszString);
}

TFreeList TPooledString16::ms_oFreeList(sizeof(TPooledString16), 0, 64, "TPooledString16");
const TString16 TPString16::ms_sEmpty;
