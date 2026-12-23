// Unit 0x7F0AC1E4-0x7F0AC32C: TUnk7F0AC1E4, a memory-card job that nothing
// makes (include/game/SaveLoadJobs.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/SaveLoadJobs.h"
#include "game/SaveLoadSKU.h"
#include "toshi/TMemory.h"

TUnk7F0AC1E4::TUnk7F0AC1E4()
{
    m_pSKU->ShowText(TNULL, 5.0f);
}

TUnk7F0AC1E4::~TUnk7F0AC1E4()
{
}

GCSaveLoadState *TUnk7F0AC1E4::Run(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Run(a_fDeltaTime);

    if (!m_pSKU->m_bUnmount) {
        delete this;
        return new TUnk7F0A9044();
    }
    if (m_iChoice == 0)
        return this;
    switch (m_iChoice) {
    case 1:
        delete this;
        return new TUnk7F0AC32C(1);
    case 2:
        m_pSKU->m_iResult = -6;
        delete this;
        return TNULL;
    }
    return this;
}
