// Unit 0x7F0ADAC0-0x7F0ADCD0: GCStartTextState, the memory-card job before the
// first load (include/game/GCStartTextState.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/AInputMap.h"
#include "game/GCStartTextState.h"
#include "game/SaveLoadJobs.h"
#include "game/SaveLoadSKU.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"

GCStartTextState::GCStartTextState(TINT a_iText, TINT a_iAlign, TFLOAT a_fTime, TFLOAT a_fTime2)
{
    m_fTime = a_fTime;
    m_fTime2 = a_fTime2;
    m_bWaiting = TFALSE;
    m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(a_iText), 0.0f, a_iAlign);
    m_oButtons.AddMapping(AInputMap::ACTION_Confirm, 0, -1.0f);
}

GCSaveLoadState *GCStartTextState::Run(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Run(a_fDeltaTime);

    TBOOL bDone = TFALSE;
    m_fTime -= a_fDeltaTime;
    if (m_fTime <= 0.0f) {
        if (!m_bWaiting) {
            m_bWaiting = TTRUE;
            m_fTime = m_fTime2;
            ShowPrompts(0);
        } else {
            bDone = TTRUE;
        }
    }
    if (m_bWaiting) {
        m_oButtons.Update(a_fDeltaTime);
        if (m_oButtons.IsJustDown(1))
            bDone = TTRUE;
    }
    if (bDone) {
        delete this;
        return new GCCheckCardState();
    }
    return this;
}

GCStartTextState::~GCStartTextState()
{
}
