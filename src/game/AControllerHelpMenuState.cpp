// AControllerHelpMenuState, the menu with a controller's layout and whether it
// vibrates, and ControllerHelpTrySavingState, which saves after that.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AMenuIDs.h"
#include "game/ALocaleString.h"
#include "game/AApplication.h"
#include "game/AControllerHelpMenuState.h"
#include "game/SaveLoadSKU.h"
#include "game/AVibrationManager.h"
#include "game/ARenderer.h"
#include "game/AGUIMenuEntry.h"
#include "game/APlayer.h"
#include "toshi/T2Locale.h"
#include "game/AInputManager2.h"
#include "game/APlayerManager.h"
#include "game/AGUIManager.h"
#include "game/AGameStateController.h"
#include "toshi/TStringManager.h"


// The index of a controller.

class ControllerHelpTrySavingState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    ControllerHelpTrySavingState(AControllerHelpMenuState *a_pMenu);
    virtual ~ControllerHelpTrySavingState() {}

    virtual void OnRemoval();

    AControllerHelpMenuState *m_pMenu; // 0x2D4
};

TDEFINE_CLASS(AControllerHelpMenuState, ABaseMenuState, 0x10000, 4);
TDEFINE_CLASS_NORUNTIME(ControllerHelpTrySavingState, SaveLoadSKU, 0x10000, 1);

ControllerHelpTrySavingState::ControllerHelpTrySavingState(AControllerHelpMenuState *a_pMenu) : SaveLoadSKU(g_oTheApp.m_pSaveFile, TTRUE)
{
    m_pMenu = a_pMenu;
}

void ControllerHelpTrySavingState::OnRemoval()
{
    TBOOL bDone = TFALSE;
    switch (GetResult()) {
    case RESULT_CardUnusable:
    case RESULT_NoSpace:
    case RESULT_Done:
        bDone = TTRUE;
        break;
    }
    m_pMenu->OnSaved(bDone);
    SaveLoadSKU::OnRemoval();
}

AControllerHelpMenuState::AControllerHelpMenuState()
{
    m_pLayoutItem = TNULL;
    m_pVibrationItem = TNULL;
    m_iOldLayout = 2;
    m_iOldVibration = 2;
    m_iSaved = 0;
    KeepSettings();
}

AControllerHelpMenuState::~AControllerHelpMenuState() {}

void AControllerHelpMenuState::OnInsertion()
{
    const TWCHAR *pText;
    if (GetMenuID() == MENU_PauseLoadGame) {
        pText = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Controller_Help);
        TINT iIndex = AInputManager2::GetDevicePort((TInputDevice *)AInputManager2::ms_pSingleton->m_oActiveDevice.GetPointer());
        TStringManager::String16Format(m_awszLayout, 0x80, T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Controller_Scheme_Option_With_Port), iIndex + 1);
        TStringManager::String16Format(m_awszVibration, 0x80, T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Vibration_Option_With_Port), iIndex + 1);
    } else {
        pText = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Controller_Help);
        TStringManager::String16Copy(m_awszLayout, T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Controller_Scheme_Option), 0x80);
        TStringManager::String16Copy(m_awszVibration, T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Vibration_Option), 0x80);
    }

    const TWCHAR *apText[4];
    apText[0] = T2Locale::ms_pSingleton->GetString(ALocaleString::GC_MENU_ConfigAMelee);
    apText[1] = T2Locale::ms_pSingleton->GetString(ALocaleString::GC_MENU_ConfigAMissile);
    apText[2] = T2Locale::ms_pSingleton->GetString(ALocaleString::GC_MENU_ConfigBMelee);
    apText[3] = T2Locale::ms_pSingleton->GetString(ALocaleString::GC_MENU_ConfigBMissile);
    const TWCHAR *pText4 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_On);
    const TWCHAR *pText5 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Off);

    m_oMenu.AddText(pText, &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_pLayoutItem = m_oMenu.AddChoice(m_awszLayout, TTRUE, &AGUIManager::ms_pSingleton->m_pData->m_oChoiceValues, &AGUIManager::ms_pSingleton->m_pData->m_oChoiceEntry);
    m_pLayoutItem->AddValue(apText[0], apText[1], TTRUE);
    m_pLayoutItem->AddValue(apText[2], apText[3], TTRUE);
    TINT iLayout = GetLayout();
    m_pLayoutItem->m_oValues.Choose(iLayout);
    m_pVibrationItem = m_oMenu.AddChoice(m_awszVibration, TTRUE, &AGUIManager::ms_pSingleton->m_pData->m_oChoiceValues, &AGUIManager::ms_pSingleton->m_pData->m_oChoiceEntry);
    m_pVibrationItem->AddValue(pText4, TTRUE);
    m_pVibrationItem->AddValue(pText5, TTRUE);
    TINT iVibration = GetVibrationChoice(GetVibration());
    m_pVibrationItem->m_oValues.Choose(iVibration);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oControllerHelpMenu);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
}

void AControllerHelpMenuState::OnRemoval()
{
    switch (m_iChosen) {
    case CHOICE_Layout:
    case CHOICE_Vibration:
        GoBack();
        break;
    default:
        GoBack();
        RestoreSettings();
        break;
    }
    ABaseMenuState::OnRemoval();
}

TBOOL AControllerHelpMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_iSaved == 1)
        return TTRUE;
    TINT iLayout = m_pLayoutItem->m_oValues.GetChosen();
    if (GetLayout() != iLayout)
        SetLayout(iLayout);
    TINT iVibration = m_pVibrationItem->m_oValues.GetChosen();
    if (GetVibrationChoice(GetVibration()) != iVibration) {
        AInputDeviceHandle *pSlot = AInputManager2::ms_pSingleton->GetDeviceHandle(m_pVibrationItem->m_oValues.m_pLastController);
        SetVibration(GetVibrationOn(iVibration), TTRUE, pSlot->m_iIndex);
    }
    if (m_oMenu.IsPressed() == 1)
        m_iChosen = m_oMenu.GetPressed();
    if (m_iChosen > -1) {
        if (GetMenuID() == MENU_PauseLoadGame)
            return TTRUE;
        m_oMenu.Hide();
        m_oMenu.SetEnabled(TFALSE);
        ControllerHelpTrySavingState *pState = new ControllerHelpTrySavingState(this);
        pState->StartSettingsSave();
        AGameStateController::ms_pSingleton->PushState(pState);
        return TFALSE;
    }
    m_oMenuInput.Update(a_fDeltaTime);
    if (m_iNoBack == 0 && m_oMenuInput.IsJustDown(0) != 0) {
        m_oMenu.PlayBackSound();
        return TTRUE;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AControllerHelpMenuState::OnSaved(TBOOL a_bDone)
{
    m_oMenu.Show();
    m_oMenu.SetEnabled(TTRUE);
    if (a_bDone == TTRUE) {
        ARenderer::ms_pSingleton->m_bSkipFrame = a_bDone;
        m_iSaved = a_bDone;
    } else {
        m_iSaved = 0;
        m_iChosen = -1;
        m_oMenu.Release();
    }
}

void AControllerHelpMenuState::KeepSettings()
{
    m_iOldLayout = GetLayout();
    m_iOldVibration = GetVibrationChoice(GetVibration());
}

TINT AControllerHelpMenuState::GetVibrationChoice(TINT a_iOn)
{
    if (a_iOn == 1)
        return 0;
    return 1;
}

TINT AControllerHelpMenuState::GetVibrationOn(TINT a_iChoice)
{
    switch (a_iChoice) {
    case VALUE_On:
        return 1;
    case VALUE_Off:
        return 0;
    default:
        return 0;
    }
}

void AControllerHelpMenuState::RestoreSettings()
{
    SetVibration(GetVibrationOn(m_iOldVibration), TFALSE, 4);
    SetLayout(m_iOldLayout);
}

void AControllerHelpMenuState::SetVibration(TINT a_iOn, TBOOL a_bTry, TINT a_iController)
{
    AInputDeviceHandle oController = AInputManager2::ms_pSingleton->m_oActiveDevice;
    AVibrationManager *pVibration = AVibrationManager::ms_pSingleton;
    TBOOL bHasController = oController.GetPointer() != TNULL;
    if (!bHasController) {
        pVibration->SetEnabled(a_iOn);
        if (a_iOn == 1 && a_bTry == 1 && a_iController != 4)
            pVibration->Play(a_iController, 7, -1, 0, 0);
    } else {
        pVibration->SetMotorEnabled(a_iOn, &oController);
        if (a_iOn == 1 && a_bTry == 1)
            pVibration->Play(oController.GetIndex(), 7, -1, 0, 0);
    }
}

TINT AControllerHelpMenuState::GetVibration()
{
    AInputDeviceHandle oController = AInputManager2::ms_pSingleton->m_oActiveDevice;
    AVibrationManager *pVibration = AVibrationManager::ms_pSingleton;
    TBOOL bHasController = oController.GetPointer() != TNULL;
    if (!bHasController)
        return pVibration->IsFlagged(1);
    return pVibration->IsMotorEnabled(&oController);
}

TINT AControllerHelpMenuState::GetLayout()
{
    AInputManager2 *pInput = AInputManager2::ms_pSingleton;
    TBOOL bHasController = pInput->m_oActiveDevice.GetPointer() != TNULL;
    if (!bHasController)
        return pInput->m_iVibration;
    return pInput->GetPerDeviceButtonConfig(AInputManager2::GetDevicePort((TInputDevice *)pInput->m_oActiveDevice.GetPointer()));
}

void AControllerHelpMenuState::SetLayout(TINT a_iLayout)
{
    AInputManager2 *pInput = AInputManager2::ms_pSingleton;
    AInputDeviceHandle oController = pInput->m_oActiveDevice;
    TBOOL bHasController = oController.GetPointer() != TNULL;
    if (!bHasController) {
        pInput->SetDeviceButtonConfig(a_iLayout);
    } else {
        APlayer *pEntry = APlayerManager::ms_pSingleton->FindPlayer(&oController);
        pEntry->SetControls(a_iLayout);
    }
}
