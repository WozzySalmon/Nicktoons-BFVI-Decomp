// Unit 0x7F176ED8-0x7F1771F0: TPString8 / TPString8Pool, ported from Nicktoons Unite.

#include <new>
#include "toshi/TMemory.h"
#include "toshi/TPString8Pool.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"

// Removed by the linker: only its "%d" is left (as TPString16's).
static inline TPString8 CreateFromNumber(TPString8Pool *a_pPool, TINT a_iNumber)
{
    TString8 strNumber;
    return TPString8::Create(a_pPool, strNumber.Format("%d", a_iNumber));
}

TFreeList TPooledString8::ms_oFreeList(sizeof(TPooledString8), 0, 64, "TPooledString8");
const TString8 TPString8::ms_sEmpty;

TPooledString8::~TPooledString8()
{
    if (m_pPool)
        m_pPool->Remove(this);
}

void TPooledString8::Delete()
{
    if (m_pPool)
        m_pPool->GetAllocator()->Delete(this);
    else
        delete this;
}

void TPString8Pool::Remove(TPooledString8 *a_pString)
{
    Map::Iterator it = m_oMap.FindLast(a_pString->m_oString.m_pBuffer);
    if (it == m_oMap.End()) {
    }
    m_oMap.Remove(it);
}
