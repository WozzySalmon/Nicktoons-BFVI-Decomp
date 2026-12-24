// Unit 0x7F18ED8C-0x7F18EDFC: TUnk7F28E5DC (include/game/TUnk7F28E5DC.h).

#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F28E5DC.h"

TUnk7F28E5DC *TUnk7F28E5DC::ms_pInstance = TNULL;

TUnk7F28E5DC::TUnk7F28E5DC(t_Callback a_fnCallback)
{
    ms_pInstance = this;
    m_fnCallback = a_fnCallback;
}

TUnk7F28E5DC::~TUnk7F28E5DC()
{
    ms_pInstance = TNULL;
}

// A stand-in for something the original linker left out: a 0.0 is in the file's
// .rodata.
static TSTRIPPED double TUnk7F28E5DC_Stripped()
{
    return 0.0;
}

void TUnk7F28E5DC::InvokeCallback()
{
    if (m_fnCallback)
        m_fnCallback();
}
