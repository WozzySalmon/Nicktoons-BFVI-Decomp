// Original code for class AInGameLeaveState: the TClass object, GetClass,
// the functions the TClass is built from and the destructor.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TObject.h"
#include "game/AInputManager2.h"
#include "game/AGUIMenu.h"
#include "game/ABaseMenuState.h"
#include "game/InGameMenuStates.h"
#include "game/AGUIManager.h"
#include "game/AGameEventManager.h"
#include "game/APlayer.h"
#include "game/APlayerManager.h"

extern APlayerManager *lbl_8013558C __asm__("lbl_8013558C");
extern AInputManager2 *lbl_80135098 __asm__("lbl_80135098");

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
    const TWCHAR *pText1 = T2Locale::ms_pSingleton->GetString(0x2e);
    const TWCHAR *pText2 = T2Locale::ms_pSingleton->GetString(0x31);
    const TWCHAR *pText3 = T2Locale::ms_pSingleton->GetString(0x32);
    m_oUnk2C.AddText(pText1, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oUnk2C.AddButton(pText2, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk374, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(pText3, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk374, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.SetStyles(&AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk374, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk3EC, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oUnk2C.Layout(1);
    ABaseMenuState::OnInsertion();
}

void AInGameLeaveState::OnRemoval()
{
    switch (m_iUnk159C) {
    case 0: {
        AInputManager2 *pGlobal = lbl_80135098;
        APlayerManager *pManager = lbl_8013558C;
        AInputDeviceHandle oKey = pGlobal->m_oUnk138;
        APlayer *pPlayer = pManager->FindPlayer(&oKey);
        pManager->RemovePlayer(pPlayer->m_pPlayer);
        AInputDeviceHandle oZero;
        pGlobal->m_oUnk138 = oZero;
        AGameEventManager::ms_pSingleton->m_iUnk494 = 0;
        break;
    }
    case 1:
        ABaseMenuState::GoBack();
        break;
    default:
        ABaseMenuState::GoBack();
        break;
    }
    ABaseMenuState::OnRemoval();
}
