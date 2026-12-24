// Registers class AInGameQuitState.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TObject.h"
#include "game/AGameStateController.h"
#include "game/AGameEventManager.h"
#include "game/AInputManager2.h"
#include "game/ABaseMenuState.h"
#include "game/InGameMenuStates.h"
#include "game/AGUIManager.h"

extern void *lbl_801351E8 __asm__("lbl_801351E8");

void fn_7F050D14(void *a_pUnk, TINT a_iArg1, TINT a_iArg2) __asm__("Unk7F050D14__15AMenuBackgroundii");

extern AGameEventManager *lbl_801352C8 __asm__("lbl_801352C8");
extern AInputManager2 *lbl_80135098 __asm__("lbl_80135098");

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
    const TWCHAR *p1 = T2Locale::ms_pSingleton->GetString(0x2f);
    const TWCHAR *p2 = T2Locale::ms_pSingleton->GetString(0x30);
    const TWCHAR *p3 = T2Locale::ms_pSingleton->GetString(0x31);
    const TWCHAR *p4 = T2Locale::ms_pSingleton->GetString(0x32);

    m_oMenu.AddText(p1, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oMenu.AddText(p2, &AGUIManager::ms_pSingleton->m_pUnk58->m_oDefaultText);
    m_oMenu.AddButton(p3, &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.AddButton(p4, &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oMenu.Layout(1);
    ABaseMenuState::OnInsertion();
}

void AInGameQuitState::OnRemoval()
{
    switch (m_iChosen) {
    case 0: {
        lbl_80135098->m_oActiveDevice = AInputDeviceHandle();
        AGameEventManager *pUnk = lbl_801352C8;
        if (pUnk->IsInBaseCamp() == 0 && pUnk->IsInBonusLevel() == 0)
            fn_7F050D14(lbl_801351E8, 1, 0);
        pUnk->SaveSubQuests(TNULL);
        pUnk->LeaveLevel();
        ABaseMenuState::OnRemoval();
        AGameStateController::ms_pSingleton->PopCurrentState();
        lbl_801352C8->m_iUnk494 = 0;
        return;
    }
    case 1:
        GoBack();
        break;
    default:
        GoBack();
        break;
    }
    ABaseMenuState::OnRemoval();
}
