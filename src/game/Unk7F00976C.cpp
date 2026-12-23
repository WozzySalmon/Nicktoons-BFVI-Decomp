// The parts of TUnk7F008A70 for both controllers.
#include <new>
#include "game/TUnk7F008A70.h"

extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");

void TUnk7F008A70::Unk7F00976C(TINT a_iAction, TBOOL a_bRepeat, TFLOAT a_fRepeatTime)
{
    for (TINT i = 0; i < 2; i++)
        AddAction(a_iAction, i, a_bRepeat, a_fRepeatTime);
}

TBOOL TUnk7F008A70::Unk7F0097D0(TINT a_iAction)
{
    for (TINT i = 0; i < 2; i++) {
        if (IsPressed(a_iAction, i) == TTRUE)
            return TTRUE;
    }
    return TFALSE;
}

TUnk7F009830Result TUnk7F008A70::Unk7F009830(TINT a_iAction)
{
    TUnk7F009830Result oResult;
    oResult.m_iUnk0 = TFALSE;
    oResult.m_oController = TUnk80135098Controller();
    for (TINT i = 0; i < 2; i++) {
        TBOOL bPressed = IsPressed(a_iAction, i);
        if (bPressed == TTRUE) {
            oResult.m_iUnk0 = bPressed;
            oResult.m_oController = *lbl_80135098->Unk7F00A9FC(i);
            return oResult;
        }
    }
    return oResult;
}

void TUnk7F008A70::UpdateEntry(TUnk7F009764Entry &a_rEntry, TINT a_iPort)
{
    TInputDevice *pDevice = (TInputDevice *)lbl_80135098->Unk7F00A9FC(a_iPort)->GetPointer();
    if (pDevice != TNULL)
        UpdateButton(pDevice, a_rEntry);
}
