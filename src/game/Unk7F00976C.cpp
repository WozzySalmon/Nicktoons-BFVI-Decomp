// The parts of AInputHelper for both controllers.
#include <new>
#include "game/AInputHelper.h"

extern AInputManager2 *lbl_80135098 __asm__("lbl_80135098");

void AInputHelper::Unk7F00976C(TINT a_iAction, TBOOL a_bRepeat, TFLOAT a_fRepeatTime)
{
    for (TINT i = 0; i < 2; i++)
        AddAction(a_iAction, i, a_bRepeat, a_fRepeatTime);
}

TBOOL AInputHelper::Unk7F0097D0(TINT a_iAction)
{
    for (TINT i = 0; i < 2; i++) {
        if (IsPressed(a_iAction, i) == TTRUE)
            return TTRUE;
    }
    return TFALSE;
}

AInputHelperResult AInputHelper::Unk7F009830(TINT a_iAction)
{
    AInputHelperResult oResult;
    oResult.m_iUnk0 = TFALSE;
    oResult.m_oController = AInputDeviceHandle();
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

void AInputHelper::UpdateEntry(AInputHelperButton &a_rEntry, TINT a_iPort)
{
    TInputDevice *pDevice = (TInputDevice *)lbl_80135098->Unk7F00A9FC(a_iPort)->GetPointer();
    if (pDevice != TNULL)
        UpdateButton(pDevice, a_rEntry);
}
