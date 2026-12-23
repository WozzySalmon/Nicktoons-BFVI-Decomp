// Unit 0x7F179538-0x7F179638: TUnk7F2AF838 (include/game/TUnk7F2AF838.h), the
// reset button's thread.
#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F2AF838.h"

extern "C" TBOOL fn_80018A2C(); // OSGetResetButtonState

TUnk7F2AF838::TUnk7F2AF838()
{
    m_bPressed = TFALSE;
    m_bReset = TFALSE;
}

TUnk7F2AF838::~TUnk7F2AF838()
{
}

void TUnk7F2AF838::Start()
{
    Create(0x3000, 0, 0);
}

TBOOL TUnk7F2AF838::IsReset()
{
    return m_bReset;
}

void TUnk7F2AF838::Main()
{
    while (!m_bReset) {
        if (m_bPressed) {
            if (!fn_80018A2C()) {
                m_bReset = TTRUE;
                break;
            }
        } else if (fn_80018A2C()) {
            m_bPressed = TTRUE;
        }
        TThread::Sleep(20);
    }
}
