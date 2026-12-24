// The parts of AInputHelper for both controllers.
#include <new>
#include "game/AInputHelper.h"

extern AInputManager2 *lbl_80135098 __asm__("lbl_80135098");

void AInputHelper::AddMapping(TINT a_iAction, TBOOL a_bRepeat, TFLOAT a_fRepeatTime)
{
    for (TINT i = 0; i < 2; i++)
        AddMapping(a_iAction, i, a_bRepeat, a_fRepeatTime);
}

TBOOL AInputHelper::IsJustDown(TINT a_iAction)
{
    for (TINT i = 0; i < 2; i++) {
        if (IsJustDown(a_iAction, i) == TTRUE)
            return TTRUE;
    }
    return TFALSE;
}

AInputHelperResult AInputHelper::IsJustDownWithResult(TINT a_iAction)
{
    AInputHelperResult oResult;
    oResult.m_iPressed = TFALSE;
    oResult.m_oController = AInputDeviceHandle();
    for (TINT i = 0; i < 2; i++) {
        TBOOL bPressed = IsJustDown(a_iAction, i);
        if (bPressed == TTRUE) {
            oResult.m_iPressed = bPressed;
            oResult.m_oController = *lbl_80135098->GetControllerHandle(i);
            return oResult;
        }
    }
    return oResult;
}

void AInputHelper::UpdateButtonInfo(AInputHelperButton &a_rEntry, TINT a_iPort)
{
    TInputDevice *pDevice = (TInputDevice *)lbl_80135098->GetControllerHandle(a_iPort)->GetPointer();
    if (pDevice != TNULL)
        UpdateButtonInfo(pDevice, a_rEntry);
}
