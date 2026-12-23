// Unit 0x7F0ACA44-0x7F0ACCE0: TUnk7F0ACA44, the memory-card job that ends
// a save (include/game/SaveLoadJobs.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/SaveLoadJobs.h"
#include "game/SaveLoadSKU.h"
#include "game/TUnk7F0ADD3C.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"

extern TUnk7F0ADD3C *lbl_801354F0 __asm__("lbl_801354F0");

TUnk7F0ACA44::TUnk7F0ACA44(TBOOL a_bSucceeded, TINT a_iUnk)
{
    m_fTime = 0.0f;
    m_bSucceeded = a_bSucceeded;
    if (a_bSucceeded) {
        lbl_801354F0->m_iUnk0C = 1;
        if (m_pSKU->m_iFileNo >= 0 && a_iUnk)
            m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(0x1EB), 5.0f);
        else
            m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(0x1D9), 5.0f);
    } else {
        TINT iText = m_pSKU->m_iFileNo >= 0 ? 0x1EC : 0x1D8;
        m_pSKU->ShowText(TNULL, 5.0f);
        Ask2(iText, 0x5F, 0x60, 0x5F, -1, -1, 0x66);
    }
}

TUnk7F0ACA44::~TUnk7F0ACA44()
{
}

GCSaveLoadState *TUnk7F0ACA44::Run(TFLOAT a_fDeltaTime)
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
        switch (m_pSKU->m_iMode) {
        case SaveLoadSKU::MODE_Unk3:
        case SaveLoadSKU::MODE_Unk5:
        case SaveLoadSKU::MODE_Unk6:
            delete this;
            lbl_801354F0->m_iUnk0C = 0;
            return new TUnk7F0AA8D4(0x1CF);
        }
        delete this;
        return TNULL;
    }
    return this;
}
