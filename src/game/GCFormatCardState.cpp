// Unit 0x7F0AAF6C-0x7F0AB6AC: GCFormatCardState, the memory-card job that
// formats the card (include/game/SaveLoadJobs.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/SaveLoadJobs.h"
#include "game/SaveLoadSKU.h"
#include "game/AAutosaveManager.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"
#include "dolphin/card.h"


GCFormatCardState::GCFormatCardState(TINT a_iNoIsMinus3, TBOOL a_bMessage)
{
    m_iNoIsMinus3 = a_iNoIsMinus3;
    m_bMessage = a_bMessage;
    m_iStep = 0;
    SetStep(1);
}

GCFormatCardState::~GCFormatCardState()
{
}

void GCFormatCardState::Cancel()
{
    if (m_iStep == 3) {
        while (m_iStep != 5)
            Run(0.0f);
    }
}

GCSaveLoadState *GCFormatCardState::Run(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Run(a_fDeltaTime);

    switch (m_iStep) {
    case 1:
        if (m_iChoice == 0)
            break;
        switch (m_iChoice) {
        case 1:
            if (m_iNoIsMinus3 == 1)
                m_pSKU->m_iResult = -3;
            else if (m_pSKU->m_iMode == SaveLoadSKU::MODE_NewGameSave)
                m_pSKU->m_iResult = 1;
            else
                m_pSKU->m_iResult = -6;
            delete this;
            if (m_bMessage) {
                AAutosaveManager::GetSingleton()->m_bEnabled = 0;
                return new GCMessageState(0x1CF);
            }
            return TNULL;
        case 2:
            delete this;
            return new GCCheckCardState();
        case 3:
            if (m_pSKU->m_iMode == SaveLoadSKU::MODE_NewGameLoad) {
                m_pSKU->m_iResult = -6;
                delete this;
                return TNULL;
            }
        case 4:
            SetStep(2);
            break;
        }
        break;
    case 2:
        if (m_iChoice == 0)
            break;
        switch (m_iChoice) {
        case 2:
            delete this;
            return new GCCheckCardState();
        case 1:
            SetStep(3);
            break;
        }
        break;
    case 3:
        m_pSKU->m_iCardResult = CARDGetResultCode(0);
        if (m_pSKU->m_iCardResult == CARD_RESULT_BUSY)
            break;
        if (IsResetPressed()) {
            m_iStep = 5;
            break;
        }
        switch (m_pSKU->m_iCardResult) {
        case CARD_RESULT_READY:
            switch (m_pSKU->m_iMode) {
            case SaveLoadSKU::MODE_NewGameLoad:
            case SaveLoadSKU::MODE_LoadGameLoad:
            case SaveLoadSKU::MODE_ChangedCardLoad:
                m_pSKU->m_iResult = -8;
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
                m_pSKU->m_iResult = 1;
                delete this;
                return TNULL;
            }
        case CARD_RESULT_IOERROR:
            m_pSKU->m_iResult = -1;
            if (m_pSKU->m_iMode == SaveLoadSKU::MODE_NewGameLoad || m_pSKU->m_iMode == SaveLoadSKU::MODE_ChangedCardLoad) {
                delete this;
                return new GCQuestionState(0x1EE, 0, 0, 0, 1);
            }
            delete this;
            return new GCQuestionState(0x1EE, 0, 0, 0, 0);
        default:
            SetStep(4);
            break;
        }
        break;
    case 4:
        if (m_iChoice == 0)
            break;
        switch (m_iChoice) {
        case 1:
            if (m_pSKU->m_iMode == SaveLoadSKU::MODE_NewGameLoad) {
                m_pSKU->m_iResult = -1;
                delete this;
                AAutosaveManager::GetSingleton()->m_bEnabled = 0;
                return new GCMessageState(0x1CF);
            }
            m_pSKU->m_iResult = -6;
            delete this;
            return TNULL;
        case 2:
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
    case 1:
        m_pSKU->ShowText(TNULL, 5.0f);
        switch (m_pSKU->m_iMode) {
        case SaveLoadSKU::MODE_LoadGameLoad:
            Ask3(0x1E4, 0x60, 0x60, 0x60, 0x60, -1, 0x61, 0x5F, 0x1D1);
            break;
        case SaveLoadSKU::MODE_NewGameLoad:
            Ask4(0x1E4, 0x60, 0x60, 0x60, 0x60, 0x60, -1, 0x66, 0x5F, 0x61, 0x1D1);
            break;
        default:
            Ask3(0x1E4, 0x60, 0x60, 0x60, 0x60, -1, 0x66, 0x5F, 0x1D1);
            break;
        }
        break;
    case 2:
        m_pSKU->ShowText(TNULL, 5.0f);
        DeleteMenu();
        Ask2(0x1E5, 0x62, 0x63, 0x63, -1, -1, -1);
        break;
    case 3:
        m_pSKU->m_iCardResult = CARDFormatAsync(0, TNULL);
        DeleteMenu();
        m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(0x1E6), 5.0f);
        break;
    case 4:
        m_pSKU->ShowText(TNULL, 5.0f);
        if (m_pSKU->m_iMode == SaveLoadSKU::MODE_LoadGameLoad)
            Ask2(0x1E7, 0x60, 0x60, 0x60, -1, 0x61, 0x5F);
        else
            Ask2(0x1E7, 0x60, 0x60, 0x60, -1, 0x66, 0x5F);
        break;
    }
}
