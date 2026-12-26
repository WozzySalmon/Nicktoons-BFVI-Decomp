// Unit 0x7F18ED8C-0x7F18EDFC: TLoadingCallback (include/toshi/TLoadingCallback.h).

#include <new>
#include "toshi/TMemory.h"
#include "toshi/TLoadingCallback.h"

TLoadingCallback *TLoadingCallback::ms_pInstance = TNULL;

TLoadingCallback::TLoadingCallback(t_Callback a_fnCallback)
{
    ms_pInstance = this;
    m_fnCallback = a_fnCallback;
}

TLoadingCallback::~TLoadingCallback()
{
    ms_pInstance = TNULL;
}

// A stand-in for something the original linker left out: a 0.0 is in the file's
// .rodata.
static TSTRIPPED double TLoadingCallback_Stripped()
{
    return 0.0;
}

void TLoadingCallback::InvokeCallback()
{
    if (m_fnCallback)
        m_fnCallback();
}
