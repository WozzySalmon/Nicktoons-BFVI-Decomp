// Unit 0x7F0AA100-0x7F0AA8D4: GCFindFileState, the memory-card job that looks
// for the save file and the free space (include/game/SaveLoadJobs.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/ALocaleString.h"
#include "game/SaveLoadJobs.h"
#include "game/SaveLoadSKU.h"
#include "toshi/TMemory.h"
#include "dolphin/card.h"

// The free bytes a new save file needs (game/GCCheckCardState.cpp).
extern const TINT g_iSaveFileBytes;

GCFindFileState::GCFindFileState()
{
}

GCSaveLoadState *GCFindFileState::Run(TFLOAT a_fDeltaTime)
{
    CARDFileInfo oFile;

    GCSaveLoadState::Run(a_fDeltaTime);

    m_pSKU->m_iFileNo = -1;
    m_pSKU->m_iCardResult = CARDOpen(0, SaveLoadSKU::ms_szFileName, &oFile);
    if (m_pSKU->m_iCardResult == CARD_RESULT_READY) {
        m_pSKU->m_iFileNo = oFile.m_iFileNo;
        m_pSKU->m_iCardResult = CARDClose(&oFile);
    }
    if (m_pSKU->m_iCardResult != CARD_RESULT_READY && m_pSKU->m_iCardResult != CARD_RESULT_NOFILE) {
        switch (m_pSKU->m_iMode) {
        case SaveLoadSKU::MODE_Load:
        case SaveLoadSKU::MODE_NewGameLoad:
        case SaveLoadSKU::MODE_LoadGameLoad:
        case SaveLoadSKU::MODE_ChangedCardLoad:
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardError;
            delete this;
            return new GCFinishedState(0, 0);
        case SaveLoadSKU::MODE_NewGameSave:
        case SaveLoadSKU::MODE_SettingsSave:
        case SaveLoadSKU::MODE_EndLevelSave:
        case SaveLoadSKU::MODE_HeaderSave:
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardError;
            delete this;
            return new GCSaveFinishedState(0, 1);
        case SaveLoadSKU::MODE_AutosaveCheck:
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardError;
            delete this;
            return new GCQuestionState(ALocaleString::GC_MEMCARD_CHECK_FAILED, 0, 0, 0, 0);
        case SaveLoadSKU::MODE_Autosave:
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardError;
            delete this;
            return TNULL;
        }
    }

    m_pSKU->m_iBytesFree = 0;
    m_pSKU->m_iFilesFree = 0;
    m_pSKU->m_iCardResult = CARDFreeBlocks(0, &m_pSKU->m_iBytesFree, &m_pSKU->m_iFilesFree);

    switch (m_pSKU->m_iMode) {
    case SaveLoadSKU::MODE_Load:
        if (m_pSKU->m_iCardResult != CARD_RESULT_READY) {
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardError;
            delete this;
            return new GCFinishedState(0, 0);
        } else if (m_pSKU->m_iFileNo >= 0) {
            delete this;
            return new GCLoadFileState();
        } else if (m_pSKU->m_iBytesFree < g_iSaveFileBytes || m_pSKU->m_iFilesFree <= 0) {
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_NoSpace;
            delete this;
            return new GCQuestionState(ALocaleString::GC_MEMCARD_STARTUP_NOSPACE, 1, 0, 0, m_pSKU->m_iMode == SaveLoadSKU::MODE_Load);
        } else {
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_NoFile;
            delete this;
            return TNULL;
        }
    case SaveLoadSKU::MODE_NewGameSave:
    case SaveLoadSKU::MODE_SettingsSave:
    case SaveLoadSKU::MODE_EndLevelSave:
        if (m_pSKU->m_iCardResult != CARD_RESULT_READY) {
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardError;
            delete this;
            return new GCSaveFinishedState(0, 1);
        } else if (m_pSKU->m_iFileNo >= 0) {
            delete this;
            return new GCSaveFileState(0);
        } else if (m_pSKU->m_iBytesFree < g_iSaveFileBytes || m_pSKU->m_iFilesFree <= 0) {
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_NoSpace;
            delete this;
            return new GCQuestionState(ALocaleString::MEMCARD_SAVE_NOSPACE, 0, 0, 0, 0);
        } else {
            delete this;
            return new GCSaveFileState(1);
        }
    case SaveLoadSKU::MODE_AutosaveCheck:
        if (m_pSKU->m_iCardResult != CARD_RESULT_READY) {
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardError;
            delete this;
            return new GCQuestionState(ALocaleString::GC_MEMCARD_CHECK_FAILED, 0, 0, 0, 0);
        } else if (m_pSKU->m_iFileNo >= 0) {
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
            delete this;
            return TNULL;
        } else if (m_pSKU->m_iBytesFree < g_iSaveFileBytes || m_pSKU->m_iFilesFree <= 0) {
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_NoSpace;
            delete this;
            return new GCQuestionState(ALocaleString::MEMCARD_SAVE_NOSPACE, 0, 0, 0, 0);
        } else {
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
            delete this;
            return TNULL;
        }
    case SaveLoadSKU::MODE_HeaderSave:
        if (m_pSKU->m_iCardResult != CARD_RESULT_READY) {
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardError;
            delete this;
            return new GCSaveFinishedState(0, 1);
        } else if (m_pSKU->m_iFileNo >= 0) {
            delete this;
            return new GCSaveFileState(0);
        } else if (m_pSKU->m_iBytesFree < g_iSaveFileBytes || m_pSKU->m_iFilesFree <= 0) {
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_NoSpace;
            delete this;
            return new GCQuestionState(ALocaleString::MEMCARD_SAVE_NOSPACE, 0, 0, 0, 1);
        } else {
            delete this;
            return new GCSaveFileState(1);
        }
    case SaveLoadSKU::MODE_Autosave:
        if (m_pSKU->m_iCardResult != CARD_RESULT_READY) {
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardError;
            delete this;
            return TNULL;
        } else if (m_pSKU->m_iFileNo >= 0) {
            delete this;
            return new GCSaveFileState(0);
        } else if (m_pSKU->m_iBytesFree < g_iSaveFileBytes || m_pSKU->m_iFilesFree <= 0) {
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_NoSpace;
            delete this;
            return TNULL;
        } else {
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_NoFile;
            delete this;
            return TNULL;
        }
    case SaveLoadSKU::MODE_NewGameLoad:
        if (m_pSKU->m_iCardResult != CARD_RESULT_READY) {
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardError;
            delete this;
            return new GCFinishedState(0, 0);
        } else if (m_pSKU->m_iFileNo >= 0) {
            delete this;
            return new GCLoadFileState();
        } else if (m_pSKU->m_iBytesFree < g_iSaveFileBytes || m_pSKU->m_iFilesFree <= 0) {
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_NoSpace;
            delete this;
            return new GCQuestionState(ALocaleString::MEMCARD_SAVE_NOSPACE, 0, 0, 1, 1);
        } else {
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_NoFile;
            delete this;
            return TNULL;
        }
    case SaveLoadSKU::MODE_ChangedCardLoad:
        if (m_pSKU->m_iCardResult != CARD_RESULT_READY) {
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardError;
            delete this;
            return new GCFinishedState(0, 0);
        } else if (m_pSKU->m_iFileNo >= 0) {
            delete this;
            return new GCLoadFileState();
        } else if (m_pSKU->m_iBytesFree < g_iSaveFileBytes || m_pSKU->m_iFilesFree <= 0) {
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_NoSpace;
            delete this;
            return new GCQuestionState(ALocaleString::MEMCARD_SAVE_NOSPACE, 0, 0, 0, 1);
        } else {
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_NoFile;
            delete this;
            return TNULL;
        }
    case SaveLoadSKU::MODE_LoadGameLoad:
        if (m_pSKU->m_iCardResult != CARD_RESULT_READY) {
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardError;
            delete this;
            return new GCFinishedState(0, 0);
        } else if (m_pSKU->m_iFileNo >= 0) {
            delete this;
            return new GCLoadFileState();
        } else {
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_NoFile;
            delete this;
            return new GCQuestionState(ALocaleString::MEMCARD_LOAD_NODATA, 0, 1, 0, 0);
        }
    }
    return this;
}

GCFindFileState::~GCFindFileState()
{
}
