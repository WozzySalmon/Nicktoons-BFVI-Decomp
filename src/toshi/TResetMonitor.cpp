// Unit 0x7F17940C-0x7F179538: TResetMonitor (include/toshi/TResetMonitor.h), the
// reset watcher.
#include <new>
#include "toshi/TMemory.h"
#include "toshi/TResetMonitor.h"
#include "toshi/TResetThread.h"

TResetMonitor::TResetMonitor(void (*a_fnExit)())
{
    m_fnExit = a_fnExit;
    m_pThread = new TResetThread;
    m_pThread->Start();
}

TResetMonitor::~TResetMonitor()
{
    if (m_pThread)
        delete m_pThread;
}

void TResetMonitor::ExitOnReset(TINT a_iUnused)
{
    if (m_pThread->IsReset())
        m_fnExit();
}

TBOOL TResetMonitor::IsReset(TINT a_iUnused)
{
    return m_pThread->IsReset();
}
