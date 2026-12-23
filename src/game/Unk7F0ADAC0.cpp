// Unit 0x7F0ADAC0-0x7F0ADCD0: TUnk7F0ADAC0, the memory-card job before the
// first load (include/game/TUnk7F0ADAC0.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/TUnk7F0ADAC0.h"
#include "game/SaveLoadJobs.h"
#include "game/SaveLoadSKU.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"

TUnk7F0ADAC0::TUnk7F0ADAC0(TINT a_iText, TINT a_iUnk, TFLOAT a_fTime, TFLOAT a_fTime2)
{
    m_fTime = a_fTime;
    m_fTime2 = a_fTime2;
    m_bWaiting = TFALSE;
    m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(a_iText), 0.0f, a_iUnk);
    m_oButtons.Unk7F00976C(1, 0, -1.0f);
}

GCSaveLoadState *TUnk7F0ADAC0::Run(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Run(a_fDeltaTime);

    TBOOL bDone = TFALSE;
    m_fTime -= a_fDeltaTime;
    if (!(m_fTime > 0.0f)) {
        if (!m_bWaiting) {
            m_bWaiting = TTRUE;
            m_fTime = m_fTime2;
            ShowPrompts(0);
        } else {
            bDone = TTRUE;
        }
    }
    if (m_bWaiting) {
        m_oButtons.Unk7F008E50(a_fDeltaTime);
        if (m_oButtons.Unk7F0097D0(1))
            bDone = TTRUE;
    }
    if (bDone) {
        delete this;
        return new TUnk7F0A9044();
    }
    return this;
}

TUnk7F0ADAC0::~TUnk7F0ADAC0()
{
}
