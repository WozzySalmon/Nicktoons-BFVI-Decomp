// Unit 0x7F17940C-0x7F179538: TUnk80196104 (include/game/TUnk80196104.h), the
// reset watcher.
#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk80196104.h"
#include "game/TUnk7F2AF838.h"

TUnk80196104::TUnk80196104(void (*a_fnExit)())
{
    m_fnExit = a_fnExit;
    m_pThread = new TUnk7F2AF838;
    m_pThread->Start();
}

TUnk80196104::~TUnk80196104()
{
    if (m_pThread)
        delete m_pThread;
}

void TUnk80196104::Unk7F1794D0(TINT a_iUnk)
{
    if (m_pThread->IsReset())
        m_fnExit();
}

TBOOL TUnk80196104::Unk7F179514(TINT a_iUnk)
{
    return m_pThread->IsReset();
}
