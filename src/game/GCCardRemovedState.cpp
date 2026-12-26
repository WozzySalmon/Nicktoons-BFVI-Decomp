// Unit 0x7F0AC1E4-0x7F0AC32C: GCCardRemovedState, a memory-card job that nothing
// makes (include/game/SaveLoadJobs.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/SaveLoadJobs.h"
#include "game/SaveLoadSKU.h"
#include "toshi/TMemory.h"

GCCardRemovedState::GCCardRemovedState()
{
    m_pSKU->ShowText(TNULL, 5.0f);
}

GCCardRemovedState::~GCCardRemovedState()
{
}

GCSaveLoadState *GCCardRemovedState::Run(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Run(a_fDeltaTime);

    if (!m_pSKU->m_bUnmount) {
        delete this;
        return new GCCheckCardState();
    }
    if (m_iChoice == ANSWER_None)
        return this;
    switch (m_iChoice) {
    case ANSWER_Save:
        delete this;
        return new GCSaveFileState(1);
    case ANSWER_Cancel:
        m_pSKU->m_iResult = SaveLoadSKU::RESULT_Cancelled;
        delete this;
        return TNULL;
    }
    return this;
}
