// Unit 0x7F0ABE3C-0x7F0AC1E4: GCQuestionState, the memory-card job that shows
// a message with answers (include/game/SaveLoadJobs.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/ALocaleString.h"
#include "game/SaveLoadJobs.h"
#include "game/SaveLoadSKU.h"
#include "game/AApplication.h"
#include "game/AAutosaveManager.h"
#include "toshi/TMemory.h"


GCQuestionState::GCQuestionState(TINT a_iText, TBOOL a_bCanQuit, TINT a_iFirstIsCancel, TINT a_iCanRetry, TBOOL a_bMessage)
{
    m_iFirstIsCancel = a_iFirstIsCancel;
    m_bCanQuit = a_bCanQuit;
    m_iCanRetry = a_iCanRetry;
    m_bMessage = a_bMessage;
    m_pSKU->ShowText(TNULL, 5.0f);
    if (a_bCanQuit)
        Ask3(a_iText, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK, -1,
             a_iFirstIsCancel ? ALocaleString::MEMCARD_Cancel : ALocaleString::MEMCARD_ContinueWOSaving, ALocaleString::MEMCARD_Retry,
             ALocaleString::GC_MEMCARD_MANAGE);
    else if (a_iCanRetry)
        Ask3(a_iText, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK, -1,
             ALocaleString::MEMCARD_Cancel, ALocaleString::MEMCARD_ContinueWOSaving, ALocaleString::MEMCARD_Retry);
    else if (m_pSKU->m_iMode == SaveLoadSKU::MODE_Load)
        Ask2(a_iText, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK, -1,
             ALocaleString::MEMCARD_ContinueWOSaving, ALocaleString::MEMCARD_Retry);
    else
        Ask2(a_iText, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK, -1,
             a_iFirstIsCancel ? ALocaleString::MEMCARD_Cancel : ALocaleString::MEMCARD_ContinueWOSaving, ALocaleString::MEMCARD_Retry);
}

GCQuestionState::~GCQuestionState()
{
}

GCSaveLoadState *GCQuestionState::Run(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Run(a_fDeltaTime);

    if (m_iChoice == ANSWER_None)
        return this;
    switch (m_iChoice) {
    case 1:
        if (m_bMessage && !m_iCanRetry) {
            delete this;
            AAutosaveManager::GetSingleton()->m_bEnabled = 0;
            return new GCMessageState(ALocaleString::GC_MEMCARD_AUTOSAVE_DISABLED);
        }
        if (m_iFirstIsCancel || m_iCanRetry || m_pSKU->m_iMode == SaveLoadSKU::MODE_AutosaveCheck)
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_Cancelled;
        else
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
        delete this;
        return TNULL;
    case 2:
        if (m_iCanRetry) {
            if (m_bMessage) {
                delete this;
                AAutosaveManager::GetSingleton()->m_bEnabled = 0;
                return new GCMessageState(ALocaleString::GC_MEMCARD_AUTOSAVE_DISABLED);
            }
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_None;
            delete this;
            return TNULL;
        }
        m_pSKU->UnmountIfNeeded();
        delete this;
        return new GCCheckCardState();
    case 3:
        if (m_bCanQuit) {
            g_oTheApp.Exit(TTRUE);
        } else if (m_iCanRetry) {
            m_pSKU->UnmountIfNeeded();
            delete this;
            return new GCCheckCardState();
        }
        break;
    }
    return this;
}
