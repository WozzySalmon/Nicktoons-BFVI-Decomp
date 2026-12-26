// Unit 0x7F03D404-0x7F03D8DC: AConfirmLoadLevelState.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/ALocaleString.h"
#include "game/AInGameState.h"
#include "game/AGameStateController.h"
#include "game/AConfirmLoadLevelState.h"
#include "game/AMenuBackground.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"
#include "game/AGameEventManager.h"
#include "game/AMenuIDs.h"


TClass *AConfirmLoadLevelState::GetClass() const { return &ms_oClass; }
TObject *AConfirmLoadLevelState::CreateTObject() { return (TObject *)new AConfirmLoadLevelState(); }
TObject *AConfirmLoadLevelState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AConfirmLoadLevelState(); }
void AConfirmLoadLevelState::InitialiseClass() {}
void AConfirmLoadLevelState::DeinitialiseClass() {}
TClass AConfirmLoadLevelState::ms_oClass("AConfirmLoadLevelState", &ABaseMenuState::ms_oClass, AConfirmLoadLevelState::CreateTObject, AConfirmLoadLevelState::CreateTObjectInPlace,
                       AConfirmLoadLevelState::InitialiseClass, AConfirmLoadLevelState::DeinitialiseClass, 0x10000,
                       sizeof(AConfirmLoadLevelState), 4);

AConfirmLoadLevelState::AConfirmLoadLevelState() {}

AConfirmLoadLevelState::AConfirmLoadLevelState(const TCHAR *a_szLevel)
    : m_strLevel(a_szLevel)
{
}

AConfirmLoadLevelState::~AConfirmLoadLevelState() {}

void AConfirmLoadLevelState::OnInsertion()
{
    const TWCHAR *wszTitle = T2Locale::ms_pSingleton->GetString(ALocaleString::ButtonPrompt_PlayLevel);
    const TWCHAR *wszYes = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Yes);
    const TWCHAR *wszNo = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_No);
    m_oMenu.AddText(wszTitle, &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_oMenu.AddButton(wszYes, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(wszNo, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(1);
    ABaseMenuState::OnInsertion();
}

void AConfirmLoadLevelState::OnRemoval()
{
    switch (m_iChosen) {
    case CHOICE_Yes: {
        ABaseMenuState::OnRemoval();

        AInputDeviceHandle oZero;
        AInputManager2::ms_pSingleton->m_oActiveDevice = oZero;

        AGameEventManager *pGame = AGameEventManager::ms_pSingleton;
        if (!pGame->IsInBaseCamp() && !pGame->IsInBonusLevel())
            TSingleton<AMenuBackground>::ms_pSingleton->SetEndLevel(1, 0);
        pGame->SaveSubQuests(0);
        pGame->LeaveLevel();

        // Leave every state above the game itself.
        AGameStateController *pStates = AGameStateController::ms_pSingleton;
        AGameState *pState = pStates->GetCurrentState();
        while (!pState->IsA(&AInGameState::ms_oClass)) {
            pStates->PopCurrentState();
            pState = pStates->GetCurrentState();
        }
        AGameEventManager::ms_pSingleton->GoToLevel(m_strLevel, 1);
        return;
    }
    case CHOICE_No:
        GoBack();
        break;
    default:
        GoBack();
        break;
    }
    ABaseMenuState::OnRemoval();
}

void AConfirmLoadLevelState::OnActivate()
{
    ABaseMenuState::OnActivate();
    TSingleton<AMenuBackground>::ms_pSingleton->ShowForState(MENU_Confirm);
    TSingleton<AMenuBackground>::ms_pSingleton->Show();
}

void AConfirmLoadLevelState::OnDeactivate()
{
    TSingleton<AMenuBackground>::ms_pSingleton->Hide();
    ABaseMenuState::OnDeactivate();
}

inline TBOOL AConfirmLoadLevelState::WasControllerRemoved()
{
    return TTRUE;
}

inline TINT AConfirmLoadLevelState::CheckForControllerRemoval()
{
    return TTRUE;
}
