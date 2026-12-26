// Unit 0x7F0A9044-0x7F0AA100: GCCheckCardState, the memory-card job every
// save/load operation starts with (include/game/SaveLoadJobs.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/ALocaleString.h"
#include "game/SaveLoadJobs.h"
#include "game/SaveLoadSKU.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"
#include "dolphin/card.h"

TUINT8 GCCheckCardState::ms_aWorkArea[0xA000] __attribute__((aligned(32)));
// Set when another card than the last one was found.
extern TBOOL g_bCardChanged;
// No card's serial number (defined at the end of the file, so the compiler
// loads it instead of using the number).
extern const TUINT64 g_uiNoSerial;
extern const TINT g_iSaveFileBytes;

// The last card's serial number.
static TUINT64 s_uiLastSerial = 0xFFFFFFFFFFFFFFFFULL;

GCCheckCardState::GCCheckCardState() : m_uiSerial(0), m_iStep(STEP_Probe)
{
    if (m_pSKU->m_iMode != SaveLoadSKU::MODE_Autosave)
        m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::GC_MEMCARD_CHECK_CHECKING), 5.0f);
}

void GCCheckCardState::Cancel()
{
    switch (m_iStep) {
    case STEP_Probe:
    case STEP_Mounting:
    case STEP_Checking:
        while (m_iStep != STEP_Reset)
            Run(0.0f);
        break;
    }
}

GCSaveLoadState *GCCheckCardState::Run(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Run(a_fDeltaTime);

    switch (m_iStep) {
    case STEP_Probe:
        m_pSKU->m_iCardSize = 0;
        m_pSKU->m_iSectorSize = 0;
        m_pSKU->m_iCardResult = CARDProbeEx(0, &m_pSKU->m_iCardSize, &m_pSKU->m_iSectorSize);
        if (m_pSKU->m_iCardResult == CARD_RESULT_BUSY)
            break;
        if (IsResetPressed()) {
            m_iStep = STEP_Reset;
        } else if (m_pSKU->m_iCardResult == CARD_RESULT_READY) {
            if (m_pSKU->m_iSectorSize != 0x2000) {
                m_pSKU->m_iCardResult = CARD_RESULT_WRONGDEVICE;
                m_iStep = STEP_Finish;
            } else if (!m_pSKU->m_bUnmount) {
                m_pSKU->m_iCardResult = CARDMountAsync(0, ms_aWorkArea, SaveLoadSKU::OnCardRemoved, SaveLoadSKU::OnCardMounted);
                m_iStep = STEP_Mounting;
            } else {
                m_pSKU->m_iCardResult = CARDCheckAsync(0, TNULL);
                m_iStep = STEP_Checking;
            }
        } else {
            if (m_pSKU->GetMode() == SaveLoadSKU::MODE_AutosaveCheck || m_pSKU->GetMode() == SaveLoadSKU::MODE_ChangedCardLoad)
                g_bCardChanged = TTRUE;
            s_uiLastSerial = g_uiNoSerial;
            m_iStep = STEP_Finish;
        }
        break;
    case STEP_Mounting:
        m_pSKU->m_iCardResult = CARDGetResultCode(0);
        if (m_pSKU->m_iCardResult == CARD_RESULT_BUSY)
            break;
        if (IsResetPressed()) {
            m_iStep = STEP_Reset;
            break;
        }
        switch (m_pSKU->m_iCardResult) {
        case CARD_RESULT_READY:
        case CARD_RESULT_BROKEN:
        case CARD_RESULT_ENCODING:
            m_pSKU->m_iCardResult = CARDGetSerialNo(0, &m_uiSerial);
            m_iStep = STEP_Serial;
            break;
        default:
            if (m_pSKU->GetMode() == SaveLoadSKU::MODE_AutosaveCheck || m_pSKU->GetMode() == SaveLoadSKU::MODE_ChangedCardLoad)
                g_bCardChanged = TTRUE;
            s_uiLastSerial = g_uiNoSerial;
            m_iStep = STEP_Finish;
            break;
        }
        break;
    case STEP_Serial:
        if (m_pSKU->m_iCardResult == CARD_RESULT_READY) {
            switch (m_pSKU->m_iMode) {
            case SaveLoadSKU::MODE_AutosaveCheck:
            case SaveLoadSKU::MODE_ChangedCardLoad:
                if (m_uiSerial != s_uiLastSerial) {
                    g_bCardChanged = TTRUE;
                    s_uiLastSerial = m_uiSerial;
                }
                break;
            case SaveLoadSKU::MODE_NewGameSave:
                if (m_uiSerial != s_uiLastSerial) {
                    g_bCardChanged = TTRUE;
                    s_uiLastSerial = m_uiSerial;
                    m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardChanged;
                    delete this;
                    return TNULL;
                }
                g_bCardChanged = TFALSE;
                s_uiLastSerial = m_uiSerial;
                break;
            case SaveLoadSKU::MODE_EndLevelSave:
            case SaveLoadSKU::MODE_HeaderSave:
            case SaveLoadSKU::MODE_Autosave:
                if (g_bCardChanged || m_uiSerial != s_uiLastSerial) {
                    g_bCardChanged = TTRUE;
                    s_uiLastSerial = m_uiSerial;
                    m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardChanged;
                    delete this;
                    return TNULL;
                }
                s_uiLastSerial = m_uiSerial;
            default:
                g_bCardChanged = TFALSE;
                s_uiLastSerial = m_uiSerial;
                break;
            }
            m_pSKU->m_iCardResult = CARDCheckAsync(0, TNULL);
            m_iStep = STEP_Checking;
        } else {
            if (m_pSKU->GetMode() == SaveLoadSKU::MODE_AutosaveCheck || m_pSKU->GetMode() == SaveLoadSKU::MODE_ChangedCardLoad)
                g_bCardChanged = TTRUE;
            s_uiLastSerial = g_uiNoSerial;
            m_iStep = STEP_Finish;
            break;
        }
    case STEP_Checking:
        m_pSKU->m_iCardResult = CARDGetResultCode(0);
        if (m_pSKU->m_iCardResult == CARD_RESULT_BUSY)
            break;
        if (IsResetPressed())
            m_iStep = STEP_Reset;
        else
            m_iStep = STEP_Finish;
        break;
    case STEP_Finish:
        switch (m_pSKU->m_iMode) {
        case SaveLoadSKU::MODE_Load:
            switch (m_pSKU->m_iCardResult) {
            case CARD_RESULT_READY:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
                delete this;
                return new GCFindFileState();
            case CARD_RESULT_ENCODING:
            case CARD_RESULT_BROKEN:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
                delete this;
                return new GCFormatCardState(0, 1);
            case CARD_RESULT_IOERROR:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_DAMAGED, 0, 0, 0, 0);
            case CARD_RESULT_WRONGDEVICE:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_WRONGDEVICE, 0, 0, 0, 0);
            default:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_STARTUP_NOCARD, 0, 0, 0, m_pSKU->m_iMode == SaveLoadSKU::MODE_Load);
            }
        case SaveLoadSKU::MODE_SettingsSave:
        case SaveLoadSKU::MODE_EndLevelSave:
            switch (m_pSKU->m_iCardResult) {
            case CARD_RESULT_READY:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
                delete this;
                return new GCFindFileState();
            case CARD_RESULT_ENCODING:
            case CARD_RESULT_BROKEN:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
                delete this;
                return new GCFormatCardState(0, 0);
            case CARD_RESULT_IOERROR:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_DAMAGED, 0, 0, 0, 0);
            case CARD_RESULT_WRONGDEVICE:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_WRONGDEVICE, 0, 0, 0, 0);
            default:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_SAVE_NOCARD, 0, 0, 0, 0);
            }
        case SaveLoadSKU::MODE_NewGameSave:
            switch (m_pSKU->m_iCardResult) {
            case CARD_RESULT_READY:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
                delete this;
                return new GCFindFileState();
            case CARD_RESULT_ENCODING:
            case CARD_RESULT_BROKEN:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
                delete this;
                return new GCFormatCardState(0, 0);
            case CARD_RESULT_IOERROR:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_DAMAGED, 0, 0, 0, 1);
            case CARD_RESULT_WRONGDEVICE:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_WRONGDEVICE, 0, 0, 0, 1);
            default:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_SAVE_NOCARD, 0, 0, 0, 1);
            }
        case SaveLoadSKU::MODE_HeaderSave:
            switch (m_pSKU->m_iCardResult) {
            case CARD_RESULT_READY:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
                delete this;
                return new GCFindFileState();
            case CARD_RESULT_ENCODING:
            case CARD_RESULT_BROKEN:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
                delete this;
                return new GCFormatCardState(0, 0);
            case CARD_RESULT_IOERROR:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_DAMAGED, 0, 0, 0, 1);
            case CARD_RESULT_WRONGDEVICE:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_WRONGDEVICE, 0, 0, 0, 1);
            default:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_SAVE_NOCARD, 0, 0, 0, 1);
            }
        case SaveLoadSKU::MODE_AutosaveCheck:
            switch (m_pSKU->m_iCardResult) {
            case CARD_RESULT_READY:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
                delete this;
                return new GCFindFileState();
            case CARD_RESULT_ENCODING:
            case CARD_RESULT_BROKEN:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
                delete this;
                return TNULL;
            case CARD_RESULT_IOERROR:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_DAMAGED, 0, 0, 0, 0);
            case CARD_RESULT_WRONGDEVICE:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_WRONGDEVICE, 0, 0, 0, 0);
            default:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_SAVE_NOCARD, 0, 0, 0, 0);
            }
        case SaveLoadSKU::MODE_Autosave:
            if (m_pSKU->m_iCardResult == CARD_RESULT_READY) {
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
                delete this;
                return new GCFindFileState();
            }
            m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
            delete this;
            return TNULL;
        case SaveLoadSKU::MODE_NewGameLoad:
            switch (m_pSKU->m_iCardResult) {
            case CARD_RESULT_READY:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
                delete this;
                return new GCFindFileState();
            case CARD_RESULT_ENCODING:
            case CARD_RESULT_BROKEN:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
                delete this;
                return new GCFormatCardState(1, 1);
            case CARD_RESULT_IOERROR:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_DAMAGED, 0, 0, 1, 1);
            case CARD_RESULT_WRONGDEVICE:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_WRONGDEVICE, 0, 0, 1, 1);
            default:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_LOAD_NOCARD, 0, 0, 1, 1);
            }
        case SaveLoadSKU::MODE_ChangedCardLoad:
            switch (m_pSKU->m_iCardResult) {
            case CARD_RESULT_READY:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
                delete this;
                return new GCFindFileState();
            case CARD_RESULT_ENCODING:
            case CARD_RESULT_BROKEN:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
                delete this;
                return new GCFormatCardState(1, 1);
            case CARD_RESULT_IOERROR:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_DAMAGED, 0, 0, 0, 1);
            case CARD_RESULT_WRONGDEVICE:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_WRONGDEVICE, 0, 0, 0, 1);
            default:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_LOAD_NOCARD, 0, 0, 0, 1);
            }
        case SaveLoadSKU::MODE_LoadGameLoad:
            switch (m_pSKU->m_iCardResult) {
            case CARD_RESULT_READY:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
                delete this;
                return new GCFindFileState();
            case CARD_RESULT_ENCODING:
            case CARD_RESULT_BROKEN:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_Done;
                delete this;
                return new GCFormatCardState(1, 0);
            case CARD_RESULT_IOERROR:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_DAMAGED, 0, 1, 0, 0);
            case CARD_RESULT_WRONGDEVICE:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_WRONGDEVICE, 0, 1, 0, 0);
            default:
                m_pSKU->m_iResult = SaveLoadSKU::RESULT_CardUnusable;
                delete this;
                return new GCQuestionState(ALocaleString::GC_MEMCARD_LOAD_NOCARD, 0, 1, 0, 0);
            }
        }
        break;
    }
    return this;
}

GCCheckCardState::~GCCheckCardState()
{
}

// The free bytes a new save file needs (game/GCFindFileState.cpp reads it).
const TINT g_iSaveFileBytes = 0x4000;
const TUINT64 g_uiNoSerial = 0xFFFFFFFFFFFFFFFFULL;
