// Unit 0x7F169434-0x7F169554: THPTimer.
#include <new>
#include "toshi/THPTimer.h"
#include "toshi/TMemory.h"

// The SDK's bus clock, a low-memory global at 0x800000F8.
extern "C" TUINT __OSBusClock[];

THPTimer::THPTimer()
{
    Reset();
}

THPTimer::~THPTimer()
{
}

void THPTimer::Reset()
{
    m_uiCurrentTime = 0;
    m_uiOldTime = 0;
    m_fDelta = 0.0f;
}

void THPTimer::Update()
{
    m_uiOldTime = m_uiCurrentTime;
    TUINT32 uiTime = GetRaw32();
    TUINT32 uiClock = __OSBusClock[0] / 4;
    m_uiCurrentTime = uiTime;
    m_fDelta = (TFLOAT)(uiTime - m_uiOldTime) / (TFLOAT)uiClock;
    m_fCurrent = (TFLOAT)uiTime / (TFLOAT)uiClock;
}
