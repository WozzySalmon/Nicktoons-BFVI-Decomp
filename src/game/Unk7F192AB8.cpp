// Unit 0x7F192AB8-0x7F192BF0: the GameCube renderer's screen capture
// (include/toshi/TUnk7F192AB8.h).

#include <new>
#include "toshi/TMemory.h"
#include "toshi/TUnk7F192AB8.h"

extern "C" void fn_80008D68(void *a_pMemory); // free, probably

TUnk7F192AB8::TUnk7F192AB8()
{
    m_iUnk14 = 0;
    m_iUnk18 = 0;
    m_pBuffer = TNULL;
}

TUnk7F192AB8::~TUnk7F192AB8()
{
    TUnk7F192AB8::ReleaseBuffer();
}

TBOOL TUnk7F192AB8::Create(TINT a_eFormat, TINT a_iWidth, TINT a_iHeight)
{
    m_eFormat = a_eFormat;
    m_iWidth = a_iWidth;
    m_iHeight = a_iHeight;
    return TTRUE;
}

void TUnk7F192AB8::Destroy()
{
    ReleaseBuffer();
}

TBOOL TUnk7F192AB8::Request()
{
    return TTRUE;
}

TBOOL TUnk7F192AB8::Wait()
{
    return TTRUE;
}

TBOOL TUnk7F192AB8::Poll()
{
    return m_pBuffer ? TTRUE : TFALSE;
}

void *TUnk7F192AB8::ObtainBuffer()
{
    return m_pBuffer;
}

void TUnk7F192AB8::ReleaseBuffer()
{
    if (m_pBuffer) {
        fn_80008D68(m_pBuffer);
        m_pBuffer = TNULL;
    }
}
