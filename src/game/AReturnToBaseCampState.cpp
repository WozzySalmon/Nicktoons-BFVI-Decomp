// Unit 0x7F051490-0x7F05185C: AReturnToBaseCampState, asks before going back to the base camp.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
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

extern AGameEventManager *lbl_801352C8 __asm__("lbl_801352C8");
extern AInputManager2 *lbl_80135098 __asm__("lbl_80135098");
extern AMenuBackground *lbl_801351E8 __asm__("lbl_801351E8");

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
    const TWCHAR *pTitle = T2Locale::ms_pSingleton->GetString(0x28);
    const TWCHAR *pText1 = T2Locale::ms_pSingleton->GetString(0x31);
    const TWCHAR *pText2 = T2Locale::ms_pSingleton->GetString(0x32);
    m_oMenu.AddText(pTitle, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oMenu.AddButton(pText1, &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.AddButton(pText2, &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oMenu.Layout(1);
    ABaseMenuState::OnInsertion();
}

void AReturnToBaseCampState::OnRemoval()
{
    TINT iChoice = m_iChosen;
    switch (iChoice) {
    case 0: {
        ABaseMenuState::OnRemoval();

        AInputDeviceHandle oZero;
        lbl_80135098->m_oActiveDevice = oZero;

        AGameEventManager *pUnk = lbl_801352C8;
        if (!pUnk->IsInBaseCamp() && !pUnk->IsInBonusLevel()) {
            lbl_801351E8->Unk7F050D14(1, 1);
        } else {
            lbl_801352C8->SkipToEndLevel();
            lbl_801351E8->Unk7F050D14(0, 0);
            g_oTheApp.SetPaused(0);
            return;
        }
        pUnk->SaveLevel(pUnk->GetLastBaseCamp(), TNULL, 1, 0);
        pUnk->LeaveLevel();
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
