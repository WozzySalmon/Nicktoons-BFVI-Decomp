// Unit 0x7F0ABE3C-0x7F0AC1E4: GCQuestionState, the memory-card job that shows
// a message with answers (include/game/SaveLoadJobs.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/SaveLoadJobs.h"
#include "game/SaveLoadSKU.h"
#include "game/AApplication.h"
#include "game/AAutosaveManager.h"
#include "toshi/TMemory.h"


GCQuestionState::GCQuestionState(TINT a_iText, TBOOL a_bCanQuit, TINT a_iFirstIsMinus6, TINT a_iCanRetry, TBOOL a_bMessage)
{
    m_iFirstIsMinus6 = a_iFirstIsMinus6;
    m_bCanQuit = a_bCanQuit;
    m_iCanRetry = a_iCanRetry;
    m_bMessage = a_bMessage;
    m_pSKU->ShowText(TNULL, 5.0f);
    if (a_bCanQuit)
        Ask3(a_iText, 0x60, 0x60, 0x60, 0x60, -1, a_iFirstIsMinus6 ? 0x61 : 0x66, 0x5F, 0x1D2);
    else if (a_iCanRetry)
        Ask3(a_iText, 0x60, 0x60, 0x60, 0x60, -1, 0x61, 0x66, 0x5F);
    else if (m_pSKU->m_iMode == SaveLoadSKU::MODE_Load)
        Ask2(a_iText, 0x60, 0x60, 0x60, -1, 0x66, 0x5F);
    else
        Ask2(a_iText, 0x60, 0x60, 0x60, -1, a_iFirstIsMinus6 ? 0x61 : 0x66, 0x5F);
}

GCQuestionState::~GCQuestionState()
{
}

GCSaveLoadState *GCQuestionState::Run(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Run(a_fDeltaTime);

    if (m_iChoice == 0)
        return this;
    switch (m_iChoice) {
    case 1:
        if (m_bMessage && !m_iCanRetry) {
            delete this;
            AAutosaveManager::GetSingleton()->m_bEnabled = 0;
            return new GCMessageState(0x1CF);
        }
        if (m_iFirstIsMinus6 || m_iCanRetry || m_pSKU->m_iMode == SaveLoadSKU::MODE_AutosaveCheck)
            m_pSKU->m_iResult = -6;
        else
            m_pSKU->m_iResult = 1;
        delete this;
        return TNULL;
    case 2:
        if (m_iCanRetry) {
            if (m_bMessage) {
                delete this;
                AAutosaveManager::GetSingleton()->m_bEnabled = 0;
                return new GCMessageState(0x1CF);
            }
            m_pSKU->m_iResult = 0;
            delete this;
            return TNULL;
        }
        m_pSKU->UnmountIfNeeded();
        delete this;
        return new GCCheckCardState();
    case 3:
        if (m_bCanQuit) {
            g_oTheApp.Exit(TTRUE);
        } else if (m_iCanRetry) {
            m_pSKU->UnmountIfNeeded();
            delete this;
            return new GCCheckCardState();
        }
        break;
    }
    return this;
}
