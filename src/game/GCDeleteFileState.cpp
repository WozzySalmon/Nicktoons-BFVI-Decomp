// Unit 0x7F0AA9D4-0x7F0AAF6C: GCDeleteFileState, the memory-card job that
// deletes a save file it can't read (include/game/SaveLoadJobs.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/ALocaleString.h"
#include "game/SaveLoadJobs.h"
#include "game/SaveLoadSKU.h"
#include "game/ASaveFile.h"
#include "game/AAutosaveManager.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"
#include "dolphin/card.h"


GCDeleteFileState::GCDeleteFileState()
{
    m_iStep = STEP_None;
    for (TINT i = 0; i < 3; i++) {
        ASaveFileData *pData = m_pSKU->m_pSaveData->m_pData;
        pData->GetSlot(i).m_oGame.Reset();
        pData->GetSlot(i).m_iUsed = 0;
    }
    m_pSKU->m_pSaveData->ResetSettings();
    SetStep(STEP_Ask);
}

GCDeleteFileState::~GCDeleteFileState()
{
}

void GCDeleteFileState::Cancel()
{
    if (m_iStep == STEP_Deleting) {
        while (m_iStep != STEP_Reset)
            Run(0.0f);
    }
}

GCSaveLoadState *GCDeleteFileState::Run(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Run(a_fDeltaTime);

    switch (m_iStep) {
    case STEP_Ask:
        if (m_iChoice == ANSWER_None)
            break;
        switch (m_iChoice) {
        case ANSWER_Continue:
            if (m_pSKU->GetMode() == SaveLoadSKU::MODE_Load || m_pSKU->GetMode() == SaveLoadSKU::MODE_NewGameLoad ||
                m_pSKU->GetMode() == SaveLoadSKU::MODE_ChangedCardLoad) {
                delete this;
                AAutosaveManager::GetSingleton()->m_bEnabled = 0;
                return new GCMessageState(ALocaleString::GC_MEMCARD_AUTOSAVE_DISABLED);
            }
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_FileUnusable;
            delete this;
            return TNULL;
        case ANSWER_Retry:
            delete this;
            return new GCCheckCardState();
        case ANSWER_CancelOrDelete:
            if (m_pSKU->m_iMode == SaveLoadSKU::MODE_NewGameLoad) {
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Cancelled;
                delete this;
                return TNULL;
            }
        case ANSWER_Delete:
            SetStep(STEP_Deleting);
            break;
        }
        break;
    case STEP_Deleting:
        if (m_pSKU->m_oText.IsVisible() == TTRUE)
            break;
        m_pSKU->m_iCardResult = CARDGetResultCode(0);
        if (m_pSKU->m_iCardResult == CARD_RESULT_BUSY)
            break;
        if (IsResetPressed()) {
            m_iStep = STEP_Reset;
            break;
        }
        if (m_pSKU->m_iCardResult == CARD_RESULT_READY) {
            if (m_pSKU->m_iMode == SaveLoadSKU::MODE_NewGameLoad || m_pSKU->m_iMode == SaveLoadSKU::MODE_ChangedCardLoad)
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_NoFile;
            else
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_FileUnusable;
            delete this;
            return TNULL;
        }
        SetStep(STEP_Failed);
        break;
    case STEP_Failed:
        if (m_iChoice == ANSWER_None)
            break;
        switch (m_iChoice) {
        case ANSWER_Continue:
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_FileUnusable;
            switch (m_pSKU->m_iMode) {
            case SaveLoadSKU::MODE_Load:
            case SaveLoadSKU::MODE_NewGameLoad:
            case SaveLoadSKU::MODE_ChangedCardLoad:
                delete this;
                AAutosaveManager::GetSingleton()->m_bEnabled = 0;
                return new GCMessageState(ALocaleString::GC_MEMCARD_AUTOSAVE_DISABLED);
            }
            delete this;
            return TNULL;
        case ANSWER_Retry:
            delete this;
            return new GCCheckCardState();
        }
        break;
    }
    return this;
}

void GCDeleteFileState::SetStep(TINT a_iStep)
{
    m_iStep = a_iStep;
    switch (a_iStep) {
    case STEP_Ask:
        m_pSKU->ShowText(TNULL, 5.0f);
        switch (m_pSKU->m_iMode) {
        case SaveLoadSKU::MODE_NewGameLoad:
            Ask4(ALocaleString::GC_MEMCARD_DELETE_CONFIRM, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK,
                 ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK, -1, ALocaleString::MEMCARD_ContinueWOSaving,
                 ALocaleString::MEMCARD_Retry, ALocaleString::MEMCARD_Cancel, ALocaleString::GC_MEMCARD_DELETE_FILE);
            break;
        case SaveLoadSKU::MODE_LoadGameLoad:
            Ask3(ALocaleString::GC_MEMCARD_DELETE_CONFIRM, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK,
                 ALocaleString::MEMCARD_OK, -1, ALocaleString::MEMCARD_Cancel, ALocaleString::MEMCARD_Retry,
                 ALocaleString::GC_MEMCARD_DELETE_FILE);
            break;
        default:
            Ask3(ALocaleString::GC_MEMCARD_DELETE_CONFIRM, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK,
                 ALocaleString::MEMCARD_OK, -1, ALocaleString::MEMCARD_ContinueWOSaving, ALocaleString::MEMCARD_Retry,
                 ALocaleString::GC_MEMCARD_DELETE_FILE);
            break;
        }
        break;
    case STEP_Deleting:
        m_pSKU->m_iCardResult = CARDFastDeleteAsync(0, m_pSKU->m_iFileNo, TNULL);
        DeleteMenu();
        m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::GC_MEMCARD_DELETING_FILE), 5.0f);
        break;
    case STEP_Failed:
        m_pSKU->ShowText(TNULL, 5.0f);
        Ask2(ALocaleString::GC_MEMCARD_FILE_DELETE_FAIL, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK,
             -1, ALocaleString::MEMCARD_ContinueWOSaving, ALocaleString::MEMCARD_Retry);
        break;
    }
}
