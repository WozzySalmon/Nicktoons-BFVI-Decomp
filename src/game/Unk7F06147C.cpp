// An element with two others that it deletes.
#include <new>
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk7F06147C.h"

// The removed constructor; only its strings and numbers are left.
static TSTRIPPED void TUnk7F06147C_Stripped(TFLOAT *a_pfOut, TINT a_iWidth)
{
    TString16().Format(TS16_LITERAL("\000%\000s\000\n\000%\000d\000"));
    a_pfOut[0] = a_iWidth;
    a_pfOut[1] = 0.5f;
    a_pfOut[2] = 1.0f;
    a_pfOut[3] = 5.0f;
}
static TSTRIPPED void TUnk7F06147C_Stripped2() { T2GUITextureSectionManager::GetTextureSection("PlaceholderMedal"); }

TUnk7F06147C::~TUnk7F06147C()
{
    m_pUnk54->RemoveSelf();
    delete m_pUnk54;
    if (m_pUnk58) {
        m_pUnk58->RemoveSelf();
        delete m_pUnk58;
    }
}
