// Unit 0x7F192AB8-0x7F192BF0: the GameCube renderer's screen capture
// (include/toshi/TRenderCaptureGC.h).

#include <new>
#include "toshi/TMemory.h"
#include "toshi/TRenderCaptureGC.h"

extern "C" void fn_80008D68(void *a_pMemory); // free, probably

TRenderCaptureGC::TRenderCaptureGC()
{
    m_iUnused14 = 0;
    m_iUnused18 = 0;
    m_pBuffer = TNULL;
}

TRenderCaptureGC::~TRenderCaptureGC()
{
    TRenderCaptureGC::ReleaseBuffer();
}

TBOOL TRenderCaptureGC::Create(TINT a_eFormat, TINT a_iWidth, TINT a_iHeight)
{
    m_eFormat = a_eFormat;
    m_iWidth = a_iWidth;
    m_iHeight = a_iHeight;
    return TTRUE;
}

void TRenderCaptureGC::Destroy()
{
    ReleaseBuffer();
}

TBOOL TRenderCaptureGC::Request()
{
    return TTRUE;
}

TBOOL TRenderCaptureGC::Wait()
{
    return TTRUE;
}

TBOOL TRenderCaptureGC::Poll()
{
    return m_pBuffer ? TTRUE : TFALSE;
}

void *TRenderCaptureGC::ObtainBuffer()
{
    return m_pBuffer;
}

void TRenderCaptureGC::ReleaseBuffer()
{
    if (m_pBuffer) {
        fn_80008D68(m_pBuffer);
        m_pBuffer = TNULL;
    }
}
