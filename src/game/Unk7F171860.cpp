// Unit 0x7F171860-0x7F171978: TUnk800CFEA0 (include/game/TUnk800CFEA0.h).

#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk800CFEA0.h"
#include "toshi/TUtil.h"

TUnk800CFEA0 lbl_800CFEA0;

TUnk800CFEA0::TUnk800CFEA0()
{
    m_iUnk00 = 0;
    TUtil::MemSet(m_aUnk04, 0, sizeof(m_aUnk04));
}

TUnk800CFEA0::~TUnk800CFEA0()
{
}
