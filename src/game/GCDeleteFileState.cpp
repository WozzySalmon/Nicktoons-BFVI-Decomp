// Unit 0x7F0AA9D4-0x7F0AAF6C: GCDeleteFileState, the memory-card job that
// deletes a save file it can't read (include/game/SaveLoadJobs.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/SaveLoadJobs.h"
#include "game/SaveLoadSKU.h"
#include "game/ASaveFile.h"
#include "game/AAutosaveManager.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"
#include "dolphin/card.h"


GCDeleteFileState::GCDeleteFileState()
{
    m_iStep = 0;
    for (TINT i = 0; i < 3; i++) {
        ASaveFileData *pData = m_pSKU->m_pSaveData->m_pData;
        pData->GetSlot(i).m_oGame.Reset();
        pData->GetSlot(i).m_iUsed = 0;
    }
    m_pSKU->m_pSaveData->ResetSettings();
    SetStep(1);
}

GCDeleteFileState::~GCDeleteFileState()
{
}

void GCDeleteFileState::Cancel()
{
    if (m_iStep == 2) {
        while (m_iStep != 4)
            Run(0.0f);
    }
}

GCSaveLoadState *GCDeleteFileState::Run(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Run(a_fDeltaTime);

    switch (m_iStep) {
    case 1:
        if (m_iChoice == 0)
            break;
        switch (m_iChoice) {
        case 1:
            if (m_pSKU->GetMode() == SaveLoadSKU::MODE_Load || m_pSKU->GetMode() == SaveLoadSKU::MODE_NewGameLoad ||
                m_pSKU->GetMode() == SaveLoadSKU::MODE_ChangedCardLoad) {
                delete this;
                AAutosaveManager::GetSingleton()->m_bEnabled = 0;
                return new GCMessageState(0x1CF);
            }
            m_pSKU->m_iResult = -3;
            delete this;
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
        if (m_pSKU->m_oText.IsVisible() == TTRUE)
            break;
        m_pSKU->m_iCardResult = CARDGetResultCode(0);
        if (m_pSKU->m_iCardResult == CARD_RESULT_BUSY)
            break;
        if (IsResetPressed()) {
            m_iStep = 4;
            break;
        }
        if (m_pSKU->m_iCardResult == CARD_RESULT_READY) {
            if (m_pSKU->m_iMode == SaveLoadSKU::MODE_NewGameLoad || m_pSKU->m_iMode == SaveLoadSKU::MODE_ChangedCardLoad)
                m_pSKU->m_iResult = -2;
            else
                m_pSKU->m_iResult = -3;
            delete this;
            return TNULL;
        }
        SetStep(3);
        break;
    case 3:
        if (m_iChoice == 0)
            break;
        switch (m_iChoice) {
        case 1:
            m_pSKU->m_iResult = -3;
            switch (m_pSKU->m_iMode) {
            case SaveLoadSKU::MODE_Load:
            case SaveLoadSKU::MODE_NewGameLoad:
            case SaveLoadSKU::MODE_ChangedCardLoad:
                delete this;
                AAutosaveManager::GetSingleton()->m_bEnabled = 0;
                return new GCMessageState(0x1CF);
            }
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

void GCDeleteFileState::SetStep(TINT a_iStep)
{
    m_iStep = a_iStep;
    switch (a_iStep) {
    case 1:
        m_pSKU->ShowText(TNULL, 5.0f);
        switch (m_pSKU->m_iMode) {
        case SaveLoadSKU::MODE_NewGameLoad:
            Ask4(0x1F0, 0x60, 0x60, 0x60, 0x60, 0x60, -1, 0x66, 0x5F, 0x61, 0x1F1);
            break;
        case SaveLoadSKU::MODE_LoadGameLoad:
            Ask3(0x1F0, 0x60, 0x60, 0x60, 0x60, -1, 0x61, 0x5F, 0x1F1);
            break;
        default:
            Ask3(0x1F0, 0x60, 0x60, 0x60, 0x60, -1, 0x66, 0x5F, 0x1F1);
            break;
        }
        break;
    case 2:
        m_pSKU->m_iCardResult = CARDFastDeleteAsync(0, m_pSKU->m_iFileNo, TNULL);
        DeleteMenu();
        m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(0x1F2), 5.0f);
        break;
    case 3:
        m_pSKU->ShowText(TNULL, 5.0f);
        Ask2(0x1F3, 0x60, 0x60, 0x60, -1, 0x66, 0x5F);
        break;
    }
}
