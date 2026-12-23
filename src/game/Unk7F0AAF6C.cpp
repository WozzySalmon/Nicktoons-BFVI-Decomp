// Unit 0x7F0AAF6C-0x7F0AB6AC: TUnk7F0AAF6C, the memory-card job that
// formats the card (include/game/SaveLoadJobs.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/SaveLoadJobs.h"
#include "game/SaveLoadSKU.h"
#include "game/TUnk7F0ADD3C.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"

extern TUnk7F0ADD3C *lbl_801354F0 __asm__("lbl_801354F0");

TUnk7F0AAF6C::TUnk7F0AAF6C(TINT a_iUnk1, TBOOL a_bMessage)
{
    m_iUnk1358 = a_iUnk1;
    m_bMessage = a_bMessage;
    m_iStep = 0;
    SetStep(1);
}

TUnk7F0AAF6C::~TUnk7F0AAF6C()
{
}

void TUnk7F0AAF6C::Cancel()
{
    if (m_iStep == 3) {
        while (m_iStep != 5)
            Run(0.0f);
    }
}

GCSaveLoadState *TUnk7F0AAF6C::Run(TFLOAT a_fDeltaTime)
{
    GCSaveLoadState::Run(a_fDeltaTime);

    switch (m_iStep) {
    case 1:
        if (m_iChoice == 0)
            break;
        switch (m_iChoice) {
        case 1:
            if (m_iUnk1358 == 1)
                m_pSKU->m_iResult = -3;
            else if (m_pSKU->m_iMode == SaveLoadSKU::MODE_Unk3)
                m_pSKU->m_iResult = 1;
            else
                m_pSKU->m_iResult = -6;
            delete this;
            if (m_bMessage) {
                lbl_801354F0->m_iUnk0C = 0;
                return new TUnk7F0AA8D4(0x1CF);
            }
            return TNULL;
        case 2:
            delete this;
            return new TUnk7F0A9044();
        case 3:
            if (m_pSKU->m_iMode == SaveLoadSKU::MODE_Unk1) {
                m_pSKU->m_iResult = -6;
                delete this;
                return TNULL;
            }
        case 4:
            SetStep(2);
            break;
        }
        break;
    case 2:
        if (m_iChoice == 0)
            break;
        switch (m_iChoice) {
        case 2:
            delete this;
            return new TUnk7F0A9044();
        case 1:
            SetStep(3);
            break;
        }
        break;
    case 3:
        m_pSKU->m_iCardResult = CARDGetResultCode(0);
        if (m_pSKU->m_iCardResult == -1)
            break;
        if (IsResetPressed()) {
            m_iStep = 5;
            break;
        }
        switch (m_pSKU->m_iCardResult) {
        case 0:
            switch (m_pSKU->m_iMode) {
            case SaveLoadSKU::MODE_Unk1:
            case SaveLoadSKU::MODE_Unk2:
            case SaveLoadSKU::MODE_Unk9:
                m_pSKU->m_iResult = -8;
                delete this;
                return TNULL;
            case SaveLoadSKU::MODE_Unk3:
            case SaveLoadSKU::MODE_Unk4:
            case SaveLoadSKU::MODE_Unk5:
            case SaveLoadSKU::MODE_Unk6:
            case SaveLoadSKU::MODE_Autosave:
                delete this;
                return new TUnk7F0AC32C(1);
            default:
                m_pSKU->m_iResult = 1;
                delete this;
                return TNULL;
            }
        case -5:
            m_pSKU->m_iResult = -1;
            if (m_pSKU->m_iMode == SaveLoadSKU::MODE_Unk1 || m_pSKU->m_iMode == SaveLoadSKU::MODE_Unk9) {
                delete this;
                return new TUnk7F0ABE3C(0x1EE, 0, 0, 0, 1);
            }
            delete this;
            return new TUnk7F0ABE3C(0x1EE, 0, 0, 0, 0);
        default:
            SetStep(4);
            break;
        }
        break;
    case 4:
        if (m_iChoice == 0)
            break;
        switch (m_iChoice) {
        case 1:
            if (m_pSKU->m_iMode == SaveLoadSKU::MODE_Unk1) {
                m_pSKU->m_iResult = -1;
                delete this;
                lbl_801354F0->m_iUnk0C = 0;
                return new TUnk7F0AA8D4(0x1CF);
            }
            m_pSKU->m_iResult = -6;
            delete this;
            return TNULL;
        case 2:
            delete this;
            return new TUnk7F0A9044();
        }
        break;
    }
    return this;
}

void TUnk7F0AAF6C::SetStep(TINT a_iStep)
{
    m_iStep = a_iStep;
    switch (a_iStep) {
    case 1:
        m_pSKU->ShowText(TNULL, 5.0f);
        switch (m_pSKU->m_iMode) {
        case SaveLoadSKU::MODE_Unk2:
            Ask3(0x1E4, 0x60, 0x60, 0x60, 0x60, -1, 0x61, 0x5F, 0x1D1);
            break;
        case SaveLoadSKU::MODE_Unk1:
            Ask4(0x1E4, 0x60, 0x60, 0x60, 0x60, 0x60, -1, 0x66, 0x5F, 0x61, 0x1D1);
            break;
        default:
            Ask3(0x1E4, 0x60, 0x60, 0x60, 0x60, -1, 0x66, 0x5F, 0x1D1);
            break;
        }
        break;
    case 2:
        m_pSKU->ShowText(TNULL, 5.0f);
        DeleteMenu();
        Ask2(0x1E5, 0x62, 0x63, 0x63, -1, -1, -1);
        break;
    case 3:
        m_pSKU->m_iCardResult = CARDFormatAsync(0, TNULL);
        DeleteMenu();
        m_pSKU->ShowText(T2Locale::ms_pSingleton->GetString(0x1E6), 5.0f);
        break;
    case 4:
        m_pSKU->ShowText(TNULL, 5.0f);
        if (m_pSKU->m_iMode == SaveLoadSKU::MODE_Unk2)
            Ask2(0x1E7, 0x60, 0x60, 0x60, -1, 0x61, 0x5F);
        else
            Ask2(0x1E7, 0x60, 0x60, 0x60, -1, 0x66, 0x5F);
        break;
    }
}
