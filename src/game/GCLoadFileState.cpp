// Unit 0x7F0AB6AC-0x7F0ABB1C: GCLoadFileState, the memory-card job that loads
// the save file (include/game/SaveLoadJobs.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/ALocaleString.h"
#include "game/SaveLoadJobs.h"
#include "game/SaveLoadSKU.h"
#include "game/ASaveFile.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "dolphin/card.h"

// The game code and company of the save file: this game's. External, so they
// are written in .sdata2 and not in the .rodata.
extern const TCHAR g_acSaveGameName[4] = { 'G', 'U', '6', 'E' };
extern const TCHAR g_acSaveCompany[3] = { '7', '8', '\0' };

GCLoadFileState::GCLoadFileState()
{
    m_iStep = STEP_Open;
    m_bWrongGame = TFALSE;
    m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::GC_MEMCARD_LOAD_LOADING), 5.0f);
}

void GCLoadFileState::Cancel()
{
    if (m_iStep == STEP_Reading) {
        while (m_iStep != STEP_Reset)
            Run(0.0f);
    }
}

GCSaveLoadState *GCLoadFileState::Run(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Run(a_fDeltaTime);

    switch (m_iStep) {
    case STEP_Open: {
        CARDStat oStat;
        m_pSKU->m_iCardResult = CARDGetStatus(0, m_pSKU->m_iFileNo, &oStat);
        if (m_pSKU->m_iCardResult != CARD_RESULT_READY) {
            m_iStep = STEP_Finish;
            break;
        }
        if (TStringManager::String8Compare(oStat.m_acGameName, g_acSaveGameName, 4) != 0 ||
            TStringManager::String8Compare(oStat.m_acCompany, g_acSaveCompany, 2) != 0) {
            m_iStep = STEP_Finish;
            m_bWrongGame = TTRUE;
            break;
        }
        m_pSKU->m_iCardResult = CARDFastOpen(0, m_pSKU->m_iFileNo, &m_oFile);
        if (m_pSKU->m_iCardResult != CARD_RESULT_READY) {
            m_iStep = STEP_Finish;
            break;
        }
        m_pSKU->m_iCardResult = CARDReadAsync(&m_oFile, m_pSKU->m_pSaveData->m_pBuffer, m_pSKU->m_pSaveData->m_uiBufferSize, 0, TNULL);
        m_iStep = STEP_Reading;
        break;
    }
    case STEP_Reading:
        m_pSKU->m_iCardResult = CARDGetResultCode(0);
        if (m_pSKU->m_iCardResult == CARD_RESULT_BUSY)
            break;
        if (IsResetPressed()) {
            CARDClose(&m_oFile);
            m_iStep = STEP_Reset;
            break;
        }
        if (m_pSKU->m_iCardResult == CARD_RESULT_READY) {
            m_pSKU->m_iCardResult = CARDClose(&m_oFile);
            m_iStep = STEP_Finish;
        } else {
            CARDClose(&m_oFile);
            m_iStep = STEP_Finish;
        }
        break;
    case STEP_Finish:
        if (!m_bWrongGame) {
            if (m_pSKU->m_iCardResult == CARD_RESULT_IOERROR) {
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_DAMAGED, 0, 0, 0, 0);
            } else if (m_pSKU->m_iCardResult != CARD_RESULT_READY) {
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardError;
                delete this;
                if (m_pSKU->m_iMode == SaveLoadSKU::MODE_NewGameLoad)
                    return new GCFinishedState(0, 1);
                return new GCFinishedState(0, 0);
            } else if (m_pSKU->m_pSaveData->IsValid()) {
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
                if (m_pSKU->m_iMode == SaveLoadSKU::MODE_Load)
                    m_pSKU->m_pSaveData->m_pData->m_oSettings.Apply();
                delete this;
                return new GCFinishedState(1, 0);
            }
        }
        m_pSKU->m_iResult = SaveLoadSKU::RESULT_FileUnusable;
        delete this;
        return new GCDeleteFileState();
    }
    return this;
}

GCLoadFileState::~GCLoadFileState()
{
}
