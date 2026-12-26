// Unit 0x7F1901C0-0x7F190270: TDLL (include/toshi/TKernelInterface.h).

#include <new>
#include "toshi/TMemory.h"
#include "toshi/TKernelInterface.h"

TDLL::TDLL()
{
    m_iUnused0C = 0;
}

TDLL::~TDLL()
{
    Unload();
}

TBOOL TDLL::Load(const TString8 &a_rFileName)
{
    return TFALSE;
}

void TDLL::Unload()
{
}

const TString8 &TDLL::GetFileName() const
{
    return m_oFileName;
}
