// Unit 0x7F0A9044-0x7F0AA100: GCCheckCardState, the memory-card job every
// save/load operation starts with (include/game/SaveLoadJobs.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/SaveLoadJobs.h"
#include "game/SaveLoadSKU.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"

TUINT8 GCCheckCardState::ms_aWorkArea[0xA000] __attribute__((aligned(32)));
// Set when another card than the last one was found.
extern TBOOL g_bCardChanged;
// No card's serial number (defined at the end of the file, so the compiler
// loads it instead of using the number).
extern const TUINT64 g_uiNoSerial;
extern const TINT g_iSaveFileBytes;

// The last card's serial number.
static TUINT64 s_uiLastSerial = 0xFFFFFFFFFFFFFFFFULL;

GCCheckCardState::GCCheckCardState() : m_uiSerial(0), m_iStep(0)
{
    if (m_pSKU->m_iMode != SaveLoadSKU::MODE_Autosave)
        m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(0x1E2), 5.0f);
}

void GCCheckCardState::Cancel()
{
    switch (m_iStep) {
    case 0:
    case 1:
    case 3:
        while (m_iStep != 5)
            Run(0.0f);
        break;
    }
}

GCSaveLoadState *GCCheckCardState::Run(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Run(a_fDeltaTime);

    switch (m_iStep) {
    case 0:
        m_pSKU->m_iCardSize = 0;
        m_pSKU->m_iSectorSize = 0;
        m_pSKU->m_iCardResult = CARDProbeEx(0, &m_pSKU->m_iCardSize, &m_pSKU->m_iSectorSize);
        if (m_pSKU->m_iCardResult == -1)
            break;
        if (IsResetPressed()) {
            m_iStep = 5;
        } else if (m_pSKU->m_iCardResult == 0) {
            if (m_pSKU->m_iSectorSize != 0x2000) {
                m_pSKU->m_iCardResult = -2;
                m_iStep = 4;
            } else if (!m_pSKU->m_bUnmount) {
                m_pSKU->m_iCardResult = CARDMountAsync(0, ms_aWorkArea, SaveLoadSKU::OnCardRemoved, SaveLoadSKU::OnCardMounted);
                m_iStep = 1;
            } else {
                m_pSKU->m_iCardResult = CARDCheckAsync(0, TNULL);
                m_iStep = 3;
            }
        } else {
            if (m_pSKU->GetMode() == SaveLoadSKU::MODE_AutosaveCheck || m_pSKU->GetMode() == SaveLoadSKU::MODE_ChangedCardLoad)
                g_bCardChanged = TTRUE;
            s_uiLastSerial = g_uiNoSerial;
            m_iStep = 4;
        }
        break;
    case 1:
        m_pSKU->m_iCardResult = CARDGetResultCode(0);
        if (m_pSKU->m_iCardResult == -1)
            break;
        if (IsResetPressed()) {
            m_iStep = 5;
            break;
        }
        switch (m_pSKU->m_iCardResult) {
        case 0:
        case -6:
        case -13:
            m_pSKU->m_iCardResult = CARDGetSerialNo(0, &m_uiSerial);
            m_iStep = 2;
            break;
        default:
            if (m_pSKU->GetMode() == SaveLoadSKU::MODE_AutosaveCheck || m_pSKU->GetMode() == SaveLoadSKU::MODE_ChangedCardLoad)
                g_bCardChanged = TTRUE;
            s_uiLastSerial = g_uiNoSerial;
            m_iStep = 4;
            break;
        }
        break;
    case 2:
        if (m_pSKU->m_iCardResult == 0) {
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
                    m_pSKU->m_iResult = -7;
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
                    m_pSKU->m_iResult = -7;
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
            m_iStep = 3;
        } else {
            if (m_pSKU->GetMode() == SaveLoadSKU::MODE_AutosaveCheck || m_pSKU->GetMode() == SaveLoadSKU::MODE_ChangedCardLoad)
                g_bCardChanged = TTRUE;
            s_uiLastSerial = g_uiNoSerial;
            m_iStep = 4;
            break;
        }
    case 3:
        m_pSKU->m_iCardResult = CARDGetResultCode(0);
        if (m_pSKU->m_iCardResult == -1)
            break;
        if (IsResetPressed())
            m_iStep = 5;
        else
            m_iStep = 4;
        break;
    case 4:
        switch (m_pSKU->m_iMode) {
        case SaveLoadSKU::MODE_Load:
            switch (m_pSKU->m_iCardResult) {
            case 0:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFindFileState();
            case -13:
            case -6:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFormatCardState(0, 1);
            case -5:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1EE, 0, 0, 0, 0);
            case -2:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1EF, 0, 0, 0, 0);
            default:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1D3, 0, 0, 0, m_pSKU->m_iMode == SaveLoadSKU::MODE_Load);
            }
        case SaveLoadSKU::MODE_SettingsSave:
        case SaveLoadSKU::MODE_EndLevelSave:
            switch (m_pSKU->m_iCardResult) {
            case 0:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFindFileState();
            case -13:
            case -6:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFormatCardState(0, 0);
            case -5:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1EE, 0, 0, 0, 0);
            case -2:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1EF, 0, 0, 0, 0);
            default:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1D6, 0, 0, 0, 0);
            }
        case SaveLoadSKU::MODE_NewGameSave:
            switch (m_pSKU->m_iCardResult) {
            case 0:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFindFileState();
            case -13:
            case -6:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFormatCardState(0, 0);
            case -5:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1EE, 0, 0, 0, 1);
            case -2:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1EF, 0, 0, 0, 1);
            default:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1D6, 0, 0, 0, 1);
            }
        case SaveLoadSKU::MODE_HeaderSave:
            switch (m_pSKU->m_iCardResult) {
            case 0:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFindFileState();
            case -13:
            case -6:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFormatCardState(0, 0);
            case -5:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1EE, 0, 0, 0, 1);
            case -2:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1EF, 0, 0, 0, 1);
            default:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1D6, 0, 0, 0, 1);
            }
        case SaveLoadSKU::MODE_AutosaveCheck:
            switch (m_pSKU->m_iCardResult) {
            case 0:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFindFileState();
            case -13:
            case -6:
                m_pSKU->m_iResult = 1;
                delete this;
                return TNULL;
            case -5:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1EE, 0, 0, 0, 0);
            case -2:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1EF, 0, 0, 0, 0);
            default:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1D6, 0, 0, 0, 0);
            }
        case SaveLoadSKU::MODE_Autosave:
            if (m_pSKU->m_iCardResult == 0) {
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFindFileState();
            }
            m_pSKU->m_iResult = -1;
            delete this;
            return TNULL;
        case SaveLoadSKU::MODE_NewGameLoad:
            switch (m_pSKU->m_iCardResult) {
            case 0:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFindFileState();
            case -13:
            case -6:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFormatCardState(1, 1);
            case -5:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1EE, 0, 0, 1, 1);
            case -2:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1EF, 0, 0, 1, 1);
            default:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1DD, 0, 0, 1, 1);
            }
        case SaveLoadSKU::MODE_ChangedCardLoad:
            switch (m_pSKU->m_iCardResult) {
            case 0:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFindFileState();
            case -13:
            case -6:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFormatCardState(1, 1);
            case -5:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1EE, 0, 0, 0, 1);
            case -2:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1EF, 0, 0, 0, 1);
            default:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1DD, 0, 0, 0, 1);
            }
        case SaveLoadSKU::MODE_LoadGameLoad:
            switch (m_pSKU->m_iCardResult) {
            case 0:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFindFileState();
            case -13:
            case -6:
                m_pSKU->m_iResult = 1;
                delete this;
                return new GCFormatCardState(1, 0);
            case -5:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1EE, 0, 1, 0, 0);
            case -2:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1EF, 0, 1, 0, 0);
            default:
                m_pSKU->m_iResult = -1;
                delete this;
                return new GCQuestionState(0x1DD, 0, 1, 0, 0);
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
