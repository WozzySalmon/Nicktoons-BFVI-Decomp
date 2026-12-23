// Unit 0x7F0ABB1C-0x7F0ABE3C: TUnk7F0ABB1C, the memory-card job that ends
// a load (include/game/SaveLoadJobs.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/SaveLoadJobs.h"
#include "game/SaveLoadSKU.h"
#include "game/TUnk7F0ADD3C.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"

extern TUnk7F0ADD3C *lbl_801354F0 __asm__("lbl_801354F0");

TUnk7F0ABB1C::TUnk7F0ABB1C(TBOOL a_bSucceeded, TBOOL a_bMessage)
{
    m_bMessage = a_bMessage;
    m_fTime = 0.0f;
    m_bSucceeded = a_bSucceeded;
    if (a_bSucceeded) {
        lbl_801354F0->m_iUnk0C = 1;
        m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(0x1E0), 5.0f);
    } else {
        m_pSKU->ShowText(TNULL, 5.0f);
        switch (m_pSKU->m_iMode) {
        case SaveLoadSKU::MODE_Unk1:
            Ask3(0x1DE, 0x5F, 0x61, 0x61, 0x5F, -1, -1, 0x66, 0x61);
            break;
        case SaveLoadSKU::MODE_Unk9:
            Ask2(0x1DE, 0x5F, 0x66, 0x5F, -1, -1, -1);
            break;
        default:
            Ask2(0x1DE, 0x5F, 0x61, 0x5F, -1, -1, -1);
            break;
        }
    }
}

TUnk7F0ABB1C::TUnk7F0ABB1C()
{
    m_fTime = 0.0f;
    m_bSucceeded = TTRUE;
    m_pSKU->ShowText(TNULL, 5.0f);
}

TUnk7F0ABB1C::~TUnk7F0ABB1C()
{
}

GCSaveLoadState *TUnk7F0ABB1C::Run(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Run(a_fDeltaTime);

    if (m_bSucceeded) {
        m_fTime += a_fDeltaTime;
        if (m_fTime < 1.5f)
            return this;
        delete this;
        return TNULL;
    }

    if (m_iChoice == 0)
        return this;
    switch (m_iChoice) {
    case 1:
        delete this;
        return new TUnk7F0A9044();
    case 2:
        if (m_pSKU->m_iResult == -1 && (m_pSKU->m_iMode == SaveLoadSKU::MODE_Unk1 || m_pSKU->m_iMode == SaveLoadSKU::MODE_Unk9))
            m_pSKU->m_iResult = 0;
        if (m_bMessage) {
            delete this;
            lbl_801354F0->m_iUnk0C = 0;
            return new TUnk7F0AA8D4(0x1CF);
        }
        delete this;
        return TNULL;
    case 3:
        m_pSKU->m_iResult = -6;
        delete this;
        return TNULL;
    }
    return this;
}
