// Unit 0x7F0ACA44-0x7F0ACCE0: GCSaveFinishedState, the memory-card job that ends
// a save (include/game/SaveLoadJobs.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/ALocaleString.h"
#include "game/SaveLoadJobs.h"
#include "game/SaveLoadSKU.h"
#include "game/AAutosaveManager.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"


GCSaveFinishedState::GCSaveFinishedState(TBOOL a_bSucceeded, TINT a_iShowSaved)
{
    m_fTime = 0.0f;
    m_bSucceeded = a_bSucceeded;
    if (a_bSucceeded) {
        AAutosaveManager::GetSingleton()->m_bEnabled = 1;
        if (m_pSKU->m_iFileNo >= 0 && a_iShowSaved)
            m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::GC_MEMCARD_OVERWRITE_SUCCEED), 5.0f);
        else
            m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::GC_MEMCARD_SAVE_SUCCEED), 5.0f);
    } else {
        TINT iText = m_pSKU->m_iFileNo >= 0 ? ALocaleString::GC_MEMCARD_OVERWRITE_FAIL : ALocaleString::GC_MEMCARD_SAVE_FAIL;
        m_pSKU->ShowText(TNULL, 5.0f);
        Ask2(iText, ALocaleString::MEMCARD_Retry, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_Retry, -1, -1,
             ALocaleString::MEMCARD_ContinueWOSaving);
    }
}

GCSaveFinishedState::~GCSaveFinishedState()
{
}

GCSaveLoadState *GCSaveFinishedState::Run(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Run(a_fDeltaTime);

    if (m_bSucceeded) {
        m_fTime += a_fDeltaTime;
        if (m_fTime < 1.5f)
            return this;
        delete this;
        return TNULL;
    }

    if (m_iChoice == ANSWER_None)
        return this;
    switch (m_iChoice) {
    case ANSWER_Retry:
        delete this;
        return new GCCheckCardState();
    case ANSWER_Continue:
        switch (m_pSKU->m_iMode) {
        case SaveLoadSKU::MODE_NewGameSave:
        case SaveLoadSKU::MODE_EndLevelSave:
        case SaveLoadSKU::MODE_HeaderSave:
            delete this;
            AAutosaveManager::GetSingleton()->m_bEnabled = 0;
            return new GCMessageState(ALocaleString::GC_MEMCARD_AUTOSAVE_DISABLED);
        }
        delete this;
        return TNULL;
    }
    return this;
}
