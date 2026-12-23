// Unit 0x7F0AA8D4-0x7F0AA9D4: TUnk7F0AA8D4, the memory-card job that shows
// a message with one answer (include/game/SaveLoadJobs.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/SaveLoadJobs.h"
#include "game/SaveLoadSKU.h"

TUnk7F0AA8D4::TUnk7F0AA8D4(TINT a_iText)
{
    m_pSKU->ShowText(TNULL, 5.0f);
    ShowMessage(a_iText, 0x64);
}

GCSaveLoadState *TUnk7F0AA8D4::Run(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Run(a_fDeltaTime);

    if (m_iChoice != 0) {
        delete this;
        return TNULL;
    }
    return this;
}

TUnk7F0AA8D4::~TUnk7F0AA8D4()
{
}
