// Unit 0x7F0AC32C-0x7F0ACA44: GCSaveFileState, the memory-card job that writes
// the save file (include/game/SaveLoadJobs.h).
#include <new>
#include "toshi/TRenderName.h"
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
    m_iStep = 0;
    m_iFileNo = -1;
    m_iShowSaved = a_iShowSaved;
    m_fTime = 0.0f;
    if (m_pSKU->m_iMode != SaveLoadSKU::MODE_Autosave) {
        if (m_pSKU->m_iFileNo >= 0 && a_iShowSaved)
            m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(0x1EA), 0.0f);
        else
            m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(0x1D7), 0.0f);
    }
}

void GCSaveFileState::Cancel()
{
    switch (m_iStep) {
    case 2:
    case 3:
    case 5:
        while (m_iStep != 7)
            Run(0.0f);
        break;
    }
}

GCSaveLoadState *GCSaveFileState::Run(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Run(a_fDeltaTime);

    m_fTime += a_fDeltaTime;
    switch (m_iStep) {
    case 0:
        if (m_pSKU->m_iFileNo >= 0)
            SetStep(1);
        else
            SetStep(2);
        break;
    case 2:
        m_pSKU->m_iCardResult = CARDGetResultCode(0);
        if (m_pSKU->m_iCardResult == CARD_RESULT_BUSY)
            break;
        if (m_pSKU->m_iCardResult == CARD_RESULT_READY)
            SetStep(3);
        else
            SetStep(6);
        break;
    case 3:
        m_pSKU->m_iCardResult = CARDGetResultCode(0);
        if (m_pSKU->m_iCardResult == CARD_RESULT_BUSY)
            break;
        if (m_pSKU->m_iCardResult == CARD_RESULT_READY) {
            SetStep(4);
        } else {
            CARDClose(&m_oFile);
            SetStep(6);
        }
        break;
    case 5:
        m_pSKU->m_iCardResult = CARDGetResultCode(0);
        if (m_pSKU->m_iCardResult == CARD_RESULT_BUSY)
            break;
        if (IsResetPressed())
            m_iStep = 7;
        else
            SetStep(6);
        break;
    case 6:
        switch (m_pSKU->m_iMode) {
        case SaveLoadSKU::MODE_Autosave:
            if (m_pSKU->m_iCardResult == CARD_RESULT_READY)
                m_pSKU->m_iResult = 1;
            else
                m_pSKU->m_iResult = -5;
            delete this;
            return TNULL;
        case SaveLoadSKU::MODE_HeaderSave:
            switch (m_pSKU->m_iCardResult) {
            case CARD_RESULT_IOERROR:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1EE, 0, 0, 0, 1);
            case CARD_RESULT_READY:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCSaveFinishedState(1, m_iShowSaved);
            default:
                m_pSKU->m_iResult = -5;
                delete this;
                return new GCSaveFinishedState(0, 1);
            }
        case SaveLoadSKU::MODE_NewGameSave:
            switch (m_pSKU->m_iCardResult) {
            case CARD_RESULT_IOERROR:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1EE, 0, 0, 0, 1);
            case CARD_RESULT_READY:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCSaveFinishedState(1, m_iShowSaved);
            default:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCSaveFinishedState(0, 1);
            }
        case SaveLoadSKU::MODE_SettingsSave:
            switch (m_pSKU->m_iCardResult) {
            case CARD_RESULT_IOERROR:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1EE, 0, 0, 0, 0);
            case CARD_RESULT_READY:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCSaveFinishedState(1, m_iShowSaved);
            default:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCSaveFinishedState(0, 1);
            }
        default:
            switch (m_pSKU->m_iCardResult) {
            case CARD_RESULT_IOERROR:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1EE, 0, 0, 0, 0);
            case CARD_RESULT_READY:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCSaveFinishedState(1, m_iShowSaved);
            default:
                m_pSKU->m_iResult = -5;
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
    case 1:
        m_pSKU->m_iCardResult = CARDFastOpen(0, m_pSKU->m_iFileNo, &m_oFile);
        if (m_pSKU->m_iCardResult == CARD_RESULT_READY)
            SetStep(3);
        else
            SetStep(6);
        break;
    case 2:
        m_pSKU->m_iCardResult = CARDCreateAsync(0, SaveLoadSKU::ms_szFileName, m_pSKU->m_pSaveData->m_uiBufferSize, &m_oFile, TNULL);
        break;
    case 3:
        m_iFileNo = m_oFile.m_iFileNo;
        m_pSKU->m_iCardResult = CARDWriteAsync(&m_oFile, m_pSKU->m_pSaveData->m_pBuffer, m_pSKU->m_pSaveData->m_uiBufferSize, 0, TNULL);
        break;
    case 4:
        m_pSKU->m_iCardResult = CARDClose(&m_oFile);
        if (m_pSKU->m_iCardResult == CARD_RESULT_READY)
            SetStep(5);
        else
            SetStep(6);
        break;
    case 5:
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
            SetStep(6);
        }
        break;
    case 6:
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
