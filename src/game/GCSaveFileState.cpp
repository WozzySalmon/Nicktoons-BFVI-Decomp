// Unit 0x7F0AC32C-0x7F0ACA44: GCSaveFileState, the memory-card job that writes
// the save file (include/game/SaveLoadJobs.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/ALocaleString.h"
#include "game/SaveLoadJobs.h"
#include "game/SaveLoadSKU.h"
#include "game/ASaveFile.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"
#include "dolphin/card.h"

// The SDK's macros for a file's status (the shifts give the original's code).
#define CARD_SET_COMMENT_ADDRESS(stat, addr) ((stat)->m_uiCommentAddr = (TUINT)(addr))
#define CARD_SET_ICON_ADDRESS(stat, addr) ((stat)->m_uiIconAddr = (TUINT)(addr))
#define CARD_SET_BANNER_FORMAT(stat, f) ((stat)->m_uiBannerFormat = (TUINT8)(((stat)->m_uiBannerFormat & ~3) | (f)))
#define CARD_SET_ICON_ANIM(stat, f) ((stat)->m_uiBannerFormat = (TUINT8)(((stat)->m_uiBannerFormat & ~4) | (f)))
#define CARD_SET_ICON_FORMAT(stat, n, f) \
    ((stat)->m_uiIconFormat = (TUINT16)(((stat)->m_uiIconFormat & ~(3 << (2 * (n)))) | ((f) << (2 * (n)))))
#define CARD_SET_ICON_SPEED(stat, n, f) \
    ((stat)->m_uiIconSpeed = (TUINT16)(((stat)->m_uiIconSpeed & ~(3 << (2 * (n)))) | ((f) << (2 * (n)))))

GCSaveFileState::GCSaveFileState(TINT a_iShowSaved)
{
    m_iStep = STEP_Start;
    m_iFileNo = -1;
    m_iShowSaved = a_iShowSaved;
    m_fTime = 0.0f;
    if (m_pSKU->m_iMode != SaveLoadSKU::MODE_Autosave) {
        if (m_pSKU->m_iFileNo >= 0 && a_iShowSaved)
            m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::GC_MEMCARD_OVERWRITE_SAVING), 0.0f);
        else
            m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::GC_MEMCARD_SAVE_SAVING), 0.0f);
    }
}

void GCSaveFileState::Cancel()
{
    switch (m_iStep) {
    case STEP_Creating:
    case STEP_Writing:
    case STEP_SettingStatus:
        while (m_iStep != STEP_Reset)
            Run(0.0f);
        break;
    }
}

GCSaveLoadState *GCSaveFileState::Run(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Run(a_fDeltaTime);

    m_fTime += a_fDeltaTime;
    switch (m_iStep) {
    case STEP_Start:
        if (m_pSKU->m_iFileNo >= 0)
            SetStep(STEP_Open);
        else
            SetStep(STEP_Creating);
        break;
    case STEP_Creating:
        m_pSKU->m_iCardResult = CARDGetResultCode(0);
        if (m_pSKU->m_iCardResult == CARD_RESULT_BUSY)
            break;
        if (m_pSKU->m_iCardResult == CARD_RESULT_READY)
            SetStep(STEP_Writing);
        else
            SetStep(STEP_Finish);
        break;
    case STEP_Writing:
        m_pSKU->m_iCardResult = CARDGetResultCode(0);
        if (m_pSKU->m_iCardResult == CARD_RESULT_BUSY)
            break;
        if (m_pSKU->m_iCardResult == CARD_RESULT_READY) {
            SetStep(STEP_Close);
        } else {
            CARDClose(&m_oFile);
            SetStep(STEP_Finish);
        }
        break;
    case STEP_SettingStatus:
        m_pSKU->m_iCardResult = CARDGetResultCode(0);
        if (m_pSKU->m_iCardResult == CARD_RESULT_BUSY)
            break;
        if (IsResetPressed())
            m_iStep = STEP_Reset;
        else
            SetStep(STEP_Finish);
        break;
    case STEP_Finish:
        switch (m_pSKU->m_iMode) {
        case SaveLoadSKU::MODE_Autosave:
            if (m_pSKU->m_iCardResult == CARD_RESULT_READY)
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
            else
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardError;
            delete this;
            return TNULL;
        case SaveLoadSKU::MODE_HeaderSave:
            switch (m_pSKU->m_iCardResult) {
            case CARD_RESULT_IOERROR:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_DAMAGED, 0, 0, 0, 1);
            case CARD_RESULT_READY:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
                delete this;
                return new GCSaveFinishedState(1, m_iShowSaved);
            default:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardError;
                delete this;
                return new GCSaveFinishedState(0, 1);
            }
        case SaveLoadSKU::MODE_NewGameSave:
            switch (m_pSKU->m_iCardResult) {
            case CARD_RESULT_IOERROR:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_DAMAGED, 0, 0, 0, 1);
            case CARD_RESULT_READY:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
                delete this;
                return new GCSaveFinishedState(1, m_iShowSaved);
            default:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCSaveFinishedState(0, 1);
            }
        case SaveLoadSKU::MODE_SettingsSave:
            switch (m_pSKU->m_iCardResult) {
            case CARD_RESULT_IOERROR:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_DAMAGED, 0, 0, 0, 0);
            case CARD_RESULT_READY:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
                delete this;
                return new GCSaveFinishedState(1, m_iShowSaved);
            default:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCSaveFinishedState(0, 1);
            }
        default:
            switch (m_pSKU->m_iCardResult) {
            case CARD_RESULT_IOERROR:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_DAMAGED, 0, 0, 0, 0);
            case CARD_RESULT_READY:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
                delete this;
                return new GCSaveFinishedState(1, m_iShowSaved);
            default:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardError;
                delete this;
                return new GCSaveFinishedState(0, 1);
            }
        }
    }
    return this;
}

void GCSaveFileState::SetStep(TINT a_iStep)
{
    m_iStep = a_iStep;
    switch (a_iStep) {
    case STEP_Open:
        m_pSKU->m_iCardResult = CARDFastOpen(0, m_pSKU->m_iFileNo, &m_oFile);
        if (m_pSKU->m_iCardResult == CARD_RESULT_READY)
            SetStep(STEP_Writing);
        else
            SetStep(STEP_Finish);
        break;
    case STEP_Creating:
        m_pSKU->m_iCardResult = CARDCreateAsync(0, SaveLoadSKU::ms_szFileName, m_pSKU->m_pSaveData->m_uiBufferSize, &m_oFile, TNULL);
        break;
    case STEP_Writing:
        m_iFileNo = m_oFile.m_iFileNo;
        m_pSKU->m_iCardResult = CARDWriteAsync(&m_oFile, m_pSKU->m_pSaveData->m_pBuffer, m_pSKU->m_pSaveData->m_uiBufferSize, 0, TNULL);
        break;
    case STEP_Close:
        m_pSKU->m_iCardResult = CARDClose(&m_oFile);
        if (m_pSKU->m_iCardResult == CARD_RESULT_READY)
            SetStep(STEP_SettingStatus);
        else
            SetStep(STEP_Finish);
        break;
    case STEP_SettingStatus:
        m_pSKU->m_iCardResult = CARDGetStatus(0, m_iFileNo, &m_oStat);
        if (m_pSKU->m_iCardResult == CARD_RESULT_READY) {
            // No comment, the icon at 0x40, an RGB5A3 banner and a looping
            // animation of one RGB5A3 icon frame shown slowly.
            CARD_SET_COMMENT_ADDRESS(&m_oStat, 0);
            CARD_SET_ICON_ADDRESS(&m_oStat, 0x40);
            CARD_SET_BANNER_FORMAT(&m_oStat, 2);
            CARD_SET_ICON_ANIM(&m_oStat, 0);
            CARD_SET_ICON_FORMAT(&m_oStat, 0, 2);
            CARD_SET_ICON_SPEED(&m_oStat, 0, 3);
            CARD_SET_ICON_SPEED(&m_oStat, 1, 0);
            m_pSKU->m_iCardResult = CARDSetStatusAsync(0, m_iFileNo, &m_oStat, TNULL);
        } else {
            SetStep(STEP_Finish);
        }
        break;
    case STEP_Finish:
        if (m_fTime < 5.0f)
            m_pSKU->SetTextTime(5.0f - m_fTime);
        else
            m_pSKU->SetTextVisible(TFALSE);
        break;
    }
}

GCSaveFileState::~GCSaveFileState()
{
}
