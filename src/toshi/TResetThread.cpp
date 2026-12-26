// Unit 0x7F179538-0x7F179638: TResetThread (include/toshi/TResetThread.h), the
// reset button's thread.
#include <new>
#include "toshi/TMemory.h"
#include "toshi/TResetThread.h"

extern "C" TBOOL OSGetResetButtonState();

TResetThread::TResetThread()
{
    m_bPressed = TFALSE;
    m_bReset = TFALSE;
}

TResetThread::~TResetThread()
{
}

void TResetThread::Start()
{
    Create(0x3000, 0, 0);
}

TBOOL TResetThread::IsReset()
{
    return m_bReset;
}

void TResetThread::Main()
{
    while (!m_bReset) {
        if (m_bPressed) {
            if (!OSGetResetButtonState()) {
                m_bReset = TTRUE;
                break;
            }
        } else if (OSGetResetButtonState()) {
            m_bPressed = TTRUE;
        }
        TThread::Sleep(20);
    }
}
