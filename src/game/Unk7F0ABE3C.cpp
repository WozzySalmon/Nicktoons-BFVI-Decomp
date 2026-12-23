// Unit 0x7F0ABE3C-0x7F0AC1E4: TUnk7F0ABE3C, the memory-card job that shows
// a message with answers (include/game/SaveLoadJobs.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/SaveLoadJobs.h"
#include "game/SaveLoadSKU.h"
#include "game/TUnk7F004000.h"
#include "game/TUnk7F0ADD3C.h"
#include "toshi/TMemory.h"

extern TUnk7F004000 lbl_800AD55C __asm__("lbl_800AD55C");
extern TUnk7F0ADD3C *lbl_801354F0 __asm__("lbl_801354F0");

TUnk7F0ABE3C::TUnk7F0ABE3C(TINT a_iText, TBOOL a_bCanQuit, TINT a_iUnk2, TINT a_iUnk3, TBOOL a_bMessage)
{
    m_iUnk1354 = a_iUnk2;
    m_bCanQuit = a_bCanQuit;
    m_iUnk135C = a_iUnk3;
    m_bMessage = a_bMessage;
    m_pSKU->ShowText(TNULL, 5.0f);
    if (a_bCanQuit)
        Ask3(a_iText, 0x60, 0x60, 0x60, 0x60, -1, a_iUnk2 ? 0x61 : 0x66, 0x5F, 0x1D2);
    else if (a_iUnk3)
        Ask3(a_iText, 0x60, 0x60, 0x60, 0x60, -1, 0x61, 0x66, 0x5F);
    else if (m_pSKU->m_iMode == SaveLoadSKU::MODE_Load)
        Ask2(a_iText, 0x60, 0x60, 0x60, -1, 0x66, 0x5F);
    else
        Ask2(a_iText, 0x60, 0x60, 0x60, -1, a_iUnk2 ? 0x61 : 0x66, 0x5F);
}

TUnk7F0ABE3C::~TUnk7F0ABE3C()
{
}

GCSaveLoadState *TUnk7F0ABE3C::Run(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Run(a_fDeltaTime);

    if (m_iChoice == 0)
        return this;
    switch (m_iChoice) {
    case 1:
        if (m_bMessage && !m_iUnk135C) {
            delete this;
            lbl_801354F0->m_iUnk0C = 0;
            return new TUnk7F0AA8D4(0x1CF);
        }
        if (m_iUnk1354 || m_iUnk135C || m_pSKU->m_iMode == SaveLoadSKU::MODE_Unk8)
            m_pSKU->m_iResult = -6;
        else
            m_pSKU->m_iResult = 1;
        delete this;
        return TNULL;
    case 2:
        if (m_iUnk135C) {
            if (m_bMessage) {
                delete this;
                lbl_801354F0->m_iUnk0C = 0;
                return new TUnk7F0AA8D4(0x1CF);
            }
            m_pSKU->m_iResult = 0;
            delete this;
            return TNULL;
        }
        m_pSKU->UnmountIfNeeded();
        delete this;
        return new TUnk7F0A9044();
    case 3:
        if (m_bCanQuit) {
            lbl_800AD55C.Unk7F00412C(TTRUE);
        } else if (m_iUnk135C) {
            m_pSKU->UnmountIfNeeded();
            delete this;
            return new TUnk7F0A9044();
        }
        break;
    }
    return this;
}
