// Unit 0x7F0ABB1C-0x7F0ABE3C: GCFinishedState, the memory-card job that ends
// a load (include/game/SaveLoadJobs.h).
#include <new>
#include "toshi/TRenderName.h"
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
        m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(0x1E0), 5.0f);
    } else {
        m_pSKU->ShowText(TNULL, 5.0f);
        switch (m_pSKU->m_iMode) {
        case SaveLoadSKU::MODE_NewGameLoad:
            Ask3(0x1DE, 0x5F, 0x61, 0x61, 0x5F, -1, -1, 0x66, 0x61);
            break;
        case SaveLoadSKU::MODE_ChangedCardLoad:
            Ask2(0x1DE, 0x5F, 0x66, 0x5F, -1, -1, -1);
            break;
        default:
            Ask2(0x1DE, 0x5F, 0x61, 0x5F, -1, -1, -1);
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

    if (m_iChoice == 0)
        return this;
    switch (m_iChoice) {
    case 1:
        delete this;
        return new GCCheckCardState();
    case 2:
        if (m_pSKU->m_iResult == -1 && (m_pSKU->m_iMode == SaveLoadSKU::MODE_NewGameLoad || m_pSKU->m_iMode == SaveLoadSKU::MODE_ChangedCardLoad))
            m_pSKU->m_iResult = 0;
        if (m_bMessage) {
            delete this;
            AAutosaveManager::GetSingleton()->m_bEnabled = 0;
            return new GCMessageState(0x1CF);
        }
        delete this;
        return TNULL;
    case 3:
        m_pSKU->m_iResult = -6;
        delete this;
        return TNULL;
    }
    return this;
}
