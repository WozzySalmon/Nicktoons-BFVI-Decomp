// The GameCube part of the input manager (AInputManager2).
#include <new>
#include "game/AInputMap.h"
#include "game/AInputManager2.h"
#include "game/AVibrationManager.h"
#include "toshi/TInputGCDeviceController.h"
#include "toshi/TVector2.h"

void AInputManager2::UpdateControllers()
{
    TInputInterface *pInterface = TInputInterface::GetSingleton();
    TINT iDevice = 0;
    TINT iCount = 0;
    for (TINT i = 0; i < 2; i++) {
        m_aControllers[i].Clear();
        TInputGCDeviceController *pController;
        while ((pController = (TInputGCDeviceController *)pInterface->GetDeviceByIndex(&TInputGCDeviceController::ms_oClass, iDevice++)) != TNULL) {
            if (pController->IsEnabled() && pController->GetPortIndex() < 2) {
                m_aControllers[i].m_pDevice = pController;
                m_aControllers[i].m_iIndex = iCount;
                TBOOL bCreated = AVibrationManager::ms_pSingleton != TNULL;
                if (bCreated)
                    AVibrationManager::ms_pSingleton->Alloc(pController);
                iCount++;
                break;
            }
        }
    }
}

void AInputManager2::GetCameraAimAxis(TVector2 *a_pOut, AInputDeviceHandle *a_pSlot)
{
    a_pOut->x = 0.0f;
    a_pOut->y = 0.0f;
    if (a_pSlot->m_pDevice) {
        TInputGCDeviceController *pController = (TInputGCDeviceController *)a_pSlot->m_pDevice;
        a_pOut->x = pController->m_fSubStickX;
        a_pOut->y = pController->m_fSubStickY;
    }
}

void AInputManager2::GetCameraMoveAxis(TVector2 *a_pOut, AInputDeviceHandle *a_pSlot)
{
    a_pOut->x = 0.0f;
    a_pOut->y = 0.0f;
    if (a_pSlot->m_pDevice) {
        TInputGCDeviceController *pController = (TInputGCDeviceController *)a_pSlot->m_pDevice;
        a_pOut->x = pController->m_fStickX;
        a_pOut->y = -pController->m_fStickY;
    }
}

void AInputManager2::GetStick(TVector2 *a_pOut, const AInputDeviceHandle &a_rcController)
{
    a_pOut->x = 0.0f;
    a_pOut->y = 0.0f;
    if (m_iContext == AInputMap::CONTEXT_Game) {
        TInputGCDeviceController *pController = (TInputGCDeviceController *)a_rcController.GetPointer();
        if (pController) {
            a_pOut->x = pController->m_fStickX;
            a_pOut->y = -pController->m_fStickY;
        }
    }
}

TBOOL AInputManager2::GetButtonDown(TINT a_iAction, const AInputDeviceHandle &a_rcController)
{
    if (!CheckIfValidDevice(&a_rcController))
        return TFALSE;
    return GetButtonDown(a_iAction, m_oActions.GetActions(m_iContext), a_rcController.GetPointer());
}

TBOOL AInputManager2::GetButtonDown(TINT a_iAction)
{
    for (TINT i = 0; i < 2; i++) {
        if (m_aControllers[i].IsUsed() && GetButtonDown(a_iAction, m_aControllers[i]))
            return TTRUE;
    }
    return TFALSE;
}

TBOOL AInputManager2::Unk7F00A9E4() { return TFALSE; }

void AInputManager2::GetCursorXY(TINT *a_pOut1, TINT *a_pOut2)
{
    *a_pOut2 = 0;
    *a_pOut1 = 0;
}

AInputDeviceHandle *AInputManager2::GetControllerHandle(TINT a_iIndex)
{
    return &m_aControllers[a_iIndex];
}

TINT AInputManager2::GetDevicePort(TInputDevice *a_pDevice)
{
    if (a_pDevice->IsA(&TInputGCDeviceController::ms_oClass))
        return ((TInputGCDeviceController *)a_pDevice)->GetPortIndex();
    return 0;
}

TBOOL AInputManager2::IsAnyButtonPressed()
{
    for (TINT i = 0; i < 2; i++) {
        if (m_aControllers[i].IsUsed() == TTRUE) {
            for (TINT iButton = 0x10000; iButton <= TInputDeviceController::VIRTSTK_DPAD; iButton++) {
                if (((TInputGCDeviceController *)m_aControllers[i].GetPointer())->IsDown(iButton) == TTRUE)
                    return TTRUE;
            }
        }
    }
    return TFALSE;
}
