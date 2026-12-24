// Unit 0x7F051490-0x7F05185C: AReturnToBaseCampState, asks before going back to the base camp.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ABaseMenuState.h"
#include "game/InGameMenuStates.h"
#include "game/AApplication.h"
#include "game/TUnk7F05023C.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk7F0A7C60.h"
#include "toshi/T2Locale.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"
#include "game/AGameStateController.h"

extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern AInputManager2 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F05023C *lbl_801351E8 __asm__("lbl_801351E8");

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
    m_oUnk2C.AddText(pTitle, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oUnk2C.AddButton(pText1, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk374, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(pText2, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk374, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.SetStyles(&AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk374, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk3EC, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oUnk2C.Layout(1);
    ABaseMenuState::OnInsertion();
}

void AReturnToBaseCampState::OnRemoval()
{
    TINT iChoice = m_iUnk159C;
    switch (iChoice) {
    case 0: {
        ABaseMenuState::OnRemoval();

        AInputDeviceHandle oZero;
        lbl_80135098->m_oUnk138 = oZero;

        TUnk7F086C1C *pUnk = lbl_801352C8;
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
        Unk7F044DEC();
        break;
    default:
        Unk7F044DEC();
        break;
    }
    ABaseMenuState::OnRemoval();
}
