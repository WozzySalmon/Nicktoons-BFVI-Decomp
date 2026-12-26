// Unit 0x7F051490-0x7F05185C: AReturnToBaseCampState, asks before going back to the base camp.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ALocaleString.h"
#include "game/ABaseMenuState.h"
#include "game/InGameMenuStates.h"
#include "game/AApplication.h"
#include "game/AMenuBackground.h"
#include "game/AGameEventManager.h"
#include "game/ASaveFile.h"
#include "toshi/T2Locale.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"
#include "game/AGameStateController.h"


TClass *AReturnToBaseCampState::GetClass() const { return &ms_oClass; }
TObject *AReturnToBaseCampState::CreateTObject() { return (TObject *)new AReturnToBaseCampState(); }
TObject *AReturnToBaseCampState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AReturnToBaseCampState(); }
void AReturnToBaseCampState::InitialiseClass() {}
void AReturnToBaseCampState::DeinitialiseClass() {}
TClass AReturnToBaseCampState::ms_oClass("AReturnToBaseCampState", &ABaseMenuState::ms_oClass, AReturnToBaseCampState::CreateTObject, AReturnToBaseCampState::CreateTObjectInPlace,
                       AReturnToBaseCampState::InitialiseClass, AReturnToBaseCampState::DeinitialiseClass, 0x10000,
                       sizeof(AReturnToBaseCampState), 4);

AReturnToBaseCampState::AReturnToBaseCampState() {}

AReturnToBaseCampState::~AReturnToBaseCampState() {}

void AReturnToBaseCampState::OnInsertion()
{
    const TWCHAR *pTitle = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Return_To_Base_Camp);
    const TWCHAR *pText1 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Yes);
    const TWCHAR *pText2 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_No);
    m_oMenu.AddText(pTitle, &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_oMenu.AddButton(pText1, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(pText2, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(1);
    ABaseMenuState::OnInsertion();
}

void AReturnToBaseCampState::OnRemoval()
{
    TINT iChoice = m_iChosen;
    switch (iChoice) {
    case CHOICE_Yes: {
        ABaseMenuState::OnRemoval();

        AInputDeviceHandle oZero;
        AInputManager2::ms_pSingleton->m_oActiveDevice = oZero;

        AGameEventManager *pGame = AGameEventManager::ms_pSingleton;
        if (!pGame->IsInBaseCamp() && !pGame->IsInBonusLevel()) {
            TSingleton<AMenuBackground>::ms_pSingleton->SetEndLevel(1, 1);
        } else {
            AGameEventManager::ms_pSingleton->SkipToEndLevel();
            TSingleton<AMenuBackground>::ms_pSingleton->SetEndLevel(0, 0);
            g_oTheApp.SetPaused(0);
            return;
        }
        pGame->SaveLevel(pGame->GetLastBaseCamp(), TNULL, 1, 0);
        pGame->LeaveLevel();
        AGameStateController::ms_pSingleton->PopCurrentState();
        AGameEventManager::ms_pSingleton->m_iPaused = 0;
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
