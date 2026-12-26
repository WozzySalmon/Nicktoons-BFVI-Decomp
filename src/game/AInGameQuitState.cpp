// Registers class AInGameQuitState.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TObject.h"
#include "game/ALocaleString.h"
#include "game/AGameStateController.h"
#include "game/AGameEventManager.h"
#include "game/AInputManager2.h"
#include "game/ABaseMenuState.h"
#include "game/InGameMenuStates.h"
#include "game/AGUIManager.h"

extern void *g_pMenuBackground __asm__("_t10TSingleton1Z15AMenuBackground.ms_pSingleton");

void AMenuBackground_SetEndLevel(void *a_pBackground, TINT a_iShow, TINT a_iNext) __asm__("SetEndLevel__15AMenuBackgroundii");

extern AGameEventManager *g_pGameEventManager __asm__("_17AGameEventManager.ms_pSingleton");
extern AInputManager2 *g_pInputManager2 __asm__("_14AInputManager2.ms_pSingleton");

TClass *AInGameQuitState::GetClass() const { return &ms_oClass; }
TObject *AInGameQuitState::CreateTObject() { return (TObject *)new AInGameQuitState(); }
TObject *AInGameQuitState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AInGameQuitState(); }
void AInGameQuitState::InitialiseClass() {}
void AInGameQuitState::DeinitialiseClass() {}
TClass AInGameQuitState::ms_oClass("AInGameQuitState", &ABaseMenuState::ms_oClass, AInGameQuitState::CreateTObject, AInGameQuitState::CreateTObjectInPlace,
                       AInGameQuitState::InitialiseClass, AInGameQuitState::DeinitialiseClass, 0x10000,
                       sizeof(AInGameQuitState), 4);

AInGameQuitState::AInGameQuitState() {}

AInGameQuitState::~AInGameQuitState() {}

void AInGameQuitState::OnInsertion()
{
    const TWCHAR *p1 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Confirm_Quit);
    const TWCHAR *p2 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Quit_Question);
    const TWCHAR *p3 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Yes);
    const TWCHAR *p4 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_No);

    m_oMenu.AddText(p1, &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_oMenu.AddText(p2, &AGUIManager::ms_pSingleton->m_pData->m_oDefaultText);
    m_oMenu.AddButton(p3, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(p4, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(1);
    ABaseMenuState::OnInsertion();
}

void AInGameQuitState::OnRemoval()
{
    switch (m_iChosen) {
    case CHOICE_Yes: {
        g_pInputManager2->m_oActiveDevice = AInputDeviceHandle();
        AGameEventManager *pGame = g_pGameEventManager;
        if (pGame->IsInBaseCamp() == 0 && pGame->IsInBonusLevel() == 0)
            AMenuBackground_SetEndLevel(g_pMenuBackground, 1, 0);
        pGame->SaveSubQuests(TNULL);
        pGame->LeaveLevel();
        ABaseMenuState::OnRemoval();
        AGameStateController::ms_pSingleton->PopCurrentState();
        g_pGameEventManager->m_iPaused = 0;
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
