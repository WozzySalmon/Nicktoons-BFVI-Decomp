// Unit 0x7F0AAF6C-0x7F0AB6AC: GCFormatCardState, the memory-card job that
// formats the card (include/game/SaveLoadJobs.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/ALocaleString.h"
#include "game/SaveLoadJobs.h"
#include "game/SaveLoadSKU.h"
#include "game/AAutosaveManager.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"
#include "dolphin/card.h"


GCFormatCardState::GCFormatCardState(TINT a_iNoIsUnusable, TBOOL a_bMessage)
{
    m_iNoIsUnusable = a_iNoIsUnusable;
    m_bMessage = a_bMessage;
    m_iStep = STEP_None;
    SetStep(STEP_Ask);
}

GCFormatCardState::~GCFormatCardState()
{
}

void GCFormatCardState::Cancel()
{
    if (m_iStep == STEP_Formatting) {
        while (m_iStep != STEP_Reset)
            Run(0.0f);
    }
}

GCSaveLoadState *GCFormatCardState::Run(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Run(a_fDeltaTime);

    switch (m_iStep) {
    case STEP_Ask:
        if (m_iChoice == ANSWER_None)
            break;
        switch (m_iChoice) {
        case ANSWER_Continue:
            if (m_iNoIsUnusable == 1)
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_FileUnusable;
            else if (m_pSKU->m_iMode == SaveLoadSKU::MODE_NewGameSave)
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
            else
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Cancelled;
            delete this;
            if (m_bMessage) {
                AAutosaveManager::GetSingleton()->m_bEnabled = 0;
                return new GCMessageState(ALocaleString::GC_MEMCARD_AUTOSAVE_DISABLED);
            }
            return TNULL;
        case ANSWER_Retry:
            delete this;
            return new GCCheckCardState();
        case ANSWER_CancelOrFormat:
            if (m_pSKU->m_iMode == SaveLoadSKU::MODE_NewGameLoad) {
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Cancelled;
                delete this;
                return TNULL;
            }
        case ANSWER_Format:
            SetStep(STEP_Confirm);
            break;
        }
        break;
    case STEP_Confirm:
        if (m_iChoice == ANSWER_None)
            break;
        switch (m_iChoice) {
        case ANSWER_No:
            delete this;
            return new GCCheckCardState();
        case ANSWER_Yes:
            SetStep(STEP_Formatting);
            break;
        }
        break;
    case STEP_Formatting:
        m_pSKU->m_iCardResult = CARDGetResultCode(0);
        if (m_pSKU->m_iCardResult == CARD_RESULT_BUSY)
            break;
        if (IsResetPressed()) {
            m_iStep = STEP_Reset;
            break;
        }
        switch (m_pSKU->m_iCardResult) {
        case CARD_RESULT_READY:
            switch (m_pSKU->m_iMode) {
            case SaveLoadSKU::MODE_NewGameLoad:
            case SaveLoadSKU::MODE_LoadGameLoad:
            case SaveLoadSKU::MODE_ChangedCardLoad:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardFormatted;
                delete this;
                return TNULL;
            case SaveLoadSKU::MODE_NewGameSave:
            case SaveLoadSKU::MODE_SettingsSave:
            case SaveLoadSKU::MODE_EndLevelSave:
            case SaveLoadSKU::MODE_HeaderSave:
            case SaveLoadSKU::MODE_Autosave:
                delete this;
                return new GCSaveFileState(1);
            default:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
                delete this;
                return TNULL;
            }
        case CARD_RESULT_IOERROR:
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
            if (m_pSKU->m_iMode == SaveLoadSKU::MODE_NewGameLoad || m_pSKU->m_iMode == SaveLoadSKU::MODE_ChangedCardLoad) {
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_DAMAGED, 0, 0, 0, 1);
            }
            delete this;
            return new GCQuestionState(ALocaleString::GC_MEMCARD_DAMAGED, 0, 0, 0, 0);
        default:
            SetStep(STEP_Failed);
            break;
        }
        break;
    case STEP_Failed:
        if (m_iChoice == ANSWER_None)
            break;
        switch (m_iChoice) {
        case ANSWER_Continue:
            if (m_pSKU->m_iMode == SaveLoadSKU::MODE_NewGameLoad) {
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                AAutosaveManager::GetSingleton()->m_bEnabled = 0;
                return new GCMessageState(ALocaleString::GC_MEMCARD_AUTOSAVE_DISABLED);
            }
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_Cancelled;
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

void GCFormatCardState::SetStep(TINT a_iStep)
{
    m_iStep = a_iStep;
    switch (a_iStep) {
    case STEP_Ask:
        m_pSKU->ShowText(TNULL, 5.0f);
        switch (m_pSKU->m_iMode) {
        case SaveLoadSKU::MODE_LoadGameLoad:
            Ask3(ALocaleString::GC_MEMCARD_FORMAT_OPTION, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK,
                 ALocaleString::MEMCARD_OK, -1, ALocaleString::MEMCARD_Cancel, ALocaleString::MEMCARD_Retry,
                 ALocaleString::GC_MEMCARD_FORMAT_CARD);
            break;
        case SaveLoadSKU::MODE_NewGameLoad:
            Ask4(ALocaleString::GC_MEMCARD_FORMAT_OPTION, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK,
                 ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK, -1, ALocaleString::MEMCARD_ContinueWOSaving,
                 ALocaleString::MEMCARD_Retry, ALocaleString::MEMCARD_Cancel, ALocaleString::GC_MEMCARD_FORMAT_CARD);
            break;
        default:
            Ask3(ALocaleString::GC_MEMCARD_FORMAT_OPTION, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK,
                 ALocaleString::MEMCARD_OK, -1, ALocaleString::MEMCARD_ContinueWOSaving, ALocaleString::MEMCARD_Retry,
                 ALocaleString::GC_MEMCARD_FORMAT_CARD);
            break;
        }
        break;
    case STEP_Confirm:
        m_pSKU->ShowText(TNULL, 5.0f);
        DeleteMenu();
        Ask2(ALocaleString::GC_MEMCARD_FORMAT_CONFIRM, ALocaleString::MEMCARD_Yes, ALocaleString::MEMCARD_No, ALocaleString::MEMCARD_No, -1, -1, -1);
        break;
    case STEP_Formatting:
        m_pSKU->m_iCardResult = CARDFormatAsync(0, TNULL);
        DeleteMenu();
        m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::GC_MEMCARD_FORMAT_FORMATTING), 5.0f);
        break;
    case STEP_Failed:
        m_pSKU->ShowText(TNULL, 5.0f);
        if (m_pSKU->m_iMode == SaveLoadSKU::MODE_LoadGameLoad)
            Ask2(ALocaleString::GC_MEMCARD_FORMAT_FAIL, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK, -1,
                 ALocaleString::MEMCARD_Cancel, ALocaleString::MEMCARD_Retry);
        else
            Ask2(ALocaleString::GC_MEMCARD_FORMAT_FAIL, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK, ALocaleString::MEMCARD_OK, -1,
                 ALocaleString::MEMCARD_ContinueWOSaving, ALocaleString::MEMCARD_Retry);
        break;
    }
}
