// Unit 0x7F0ABB1C-0x7F0ABE3C: GCFinishedState, the memory-card job that ends
// a load (include/game/SaveLoadJobs.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/ALocaleString.h"
#include "game/SaveLoadJobs.h"
#include "game/SaveLoadSKU.h"
#include "game/AAutosaveManager.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"


GCFinishedState::GCFinishedState(TBOOL a_bSucceeded, TBOOL a_bMessage)
{
    m_bMessage = a_bMessage;
    m_fTime = 0.0f;
    m_bSucceeded = a_bSucceeded;
    if (a_bSucceeded) {
        AAutosaveManager::GetSingleton()->m_bEnabled = 1;
        m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::GC_MEMCARD_LOAD_SUCCEED), 5.0f);
    } else {
        m_pSKU->ShowText(TNULL, 5.0f);
        switch (m_pSKU->m_iMode) {
        case SaveLoadSKU::MODE_NewGameLoad:
            Ask3(ALocaleString::GC_MEMCARD_LOAD_FAIL, ALocaleString::MEMCARD_Retry, ALocaleString::MEMCARD_Cancel,
                 ALocaleString::MEMCARD_Cancel, ALocaleString::MEMCARD_Retry, -1, -1, ALocaleString::MEMCARD_ContinueWOSaving,
                 ALocaleString::MEMCARD_Cancel);
            break;
        case SaveLoadSKU::MODE_ChangedCardLoad:
            Ask2(ALocaleString::GC_MEMCARD_LOAD_FAIL, ALocaleString::MEMCARD_Retry, ALocaleString::MEMCARD_ContinueWOSaving,
                 ALocaleString::MEMCARD_Retry, -1, -1, -1);
            break;
        default:
            Ask2(ALocaleString::GC_MEMCARD_LOAD_FAIL, ALocaleString::MEMCARD_Retry, ALocaleString::MEMCARD_Cancel,
                 ALocaleString::MEMCARD_Retry, -1, -1, -1);
            break;
        }
    }
}

GCFinishedState::GCFinishedState()
{
    m_fTime = 0.0f;
    m_bSucceeded = TTRUE;
    m_pSKU->ShowText(TNULL, 5.0f);
}

GCFinishedState::~GCFinishedState()
{
}

GCSaveLoadState *GCFinishedState::Run(TFLOAT a_fDeltaTime)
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
        if (m_pSKU->m_iResult == SaveLoadSKU::RESULT_CardUnusable && (m_pSKU->m_iMode == SaveLoadSKU::MODE_NewGameLoad || m_pSKU->m_iMode == SaveLoadSKU::MODE_ChangedCardLoad))
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_None;
        if (m_bMessage) {
            delete this;
            AAutosaveManager::GetSingleton()->m_bEnabled = 0;
            return new GCMessageState(ALocaleString::GC_MEMCARD_AUTOSAVE_DISABLED);
        }
        delete this;
        return TNULL;
    case ANSWER_Cancel:
        m_pSKU->m_iResult = SaveLoadSKU::RESULT_Cancelled;
        delete this;
        return TNULL;
    }
    return this;
}
