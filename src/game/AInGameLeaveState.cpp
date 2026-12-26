// Original code for class AInGameLeaveState: the TClass object, GetClass,
// the functions the TClass is built from and the destructor.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TObject.h"
#include "game/ALocaleString.h"
#include "game/AInputManager2.h"
#include "game/AGUIMenu.h"
#include "game/ABaseMenuState.h"
#include "game/InGameMenuStates.h"
#include "game/AGUIManager.h"
#include "game/AGameEventManager.h"
#include "game/APlayer.h"
#include "game/APlayerManager.h"


TClass *AInGameLeaveState::GetClass() const { return &ms_oClass; }
TObject *AInGameLeaveState::CreateTObject() { return (TObject *)new AInGameLeaveState(); }
TObject *AInGameLeaveState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AInGameLeaveState(); }
void AInGameLeaveState::InitialiseClass() {}
void AInGameLeaveState::DeinitialiseClass() {}
TClass AInGameLeaveState::ms_oClass("AInGameLeaveState", &ABaseMenuState::ms_oClass, AInGameLeaveState::CreateTObject, AInGameLeaveState::CreateTObjectInPlace,
                       AInGameLeaveState::InitialiseClass, AInGameLeaveState::DeinitialiseClass, 0x10000,
                       sizeof(AInGameLeaveState), 4);

AInGameLeaveState::AInGameLeaveState() {}

AInGameLeaveState::~AInGameLeaveState() {}

void AInGameLeaveState::OnInsertion()
{
    const TWCHAR *pText1 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Confirm_Leave);
    const TWCHAR *pText2 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Yes);
    const TWCHAR *pText3 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_No);
    m_oMenu.AddText(pText1, &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_oMenu.AddButton(pText2, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(pText3, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(1);
    ABaseMenuState::OnInsertion();
}

void AInGameLeaveState::OnRemoval()
{
    switch (m_iChosen) {
    case CHOICE_Yes: {
        AInputManager2 *pGlobal = AInputManager2::ms_pSingleton;
        APlayerManager *pManager = APlayerManager::ms_pSingleton;
        AInputDeviceHandle oKey = pGlobal->m_oActiveDevice;
        APlayer *pPlayer = pManager->FindPlayer(&oKey);
        pManager->RemovePlayer(pPlayer->m_pPlayer);
        AInputDeviceHandle oZero;
        pGlobal->m_oActiveDevice = oZero;
        AGameEventManager::ms_pSingleton->m_iPaused = 0;
        break;
    }
    case CHOICE_No:
        ABaseMenuState::GoBack();
        break;
    default:
        ABaseMenuState::GoBack();
        break;
    }
    ABaseMenuState::OnRemoval();
}
