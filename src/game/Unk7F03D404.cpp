// Unit 0x7F03D404-0x7F03D8DC: AConfirmLoadLevelState.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/AInGameState.h"
#include "game/AGameStateController.h"
#include "game/AConfirmLoadLevelState.h"
#include "game/TUnk7F05023C.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"
#include "game/TUnk7F086C1C.h"

extern AInputManager2 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F05023C *lbl_801351E8 __asm__("lbl_801351E8");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");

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
    : m_oUnk15CC(a_szLevel)
{
}

AConfirmLoadLevelState::~AConfirmLoadLevelState() {}

void AConfirmLoadLevelState::OnInsertion()
{
    const TWCHAR *wszTitle = T2Locale::ms_pSingleton->GetString(0x10);
    const TWCHAR *wszYes = T2Locale::ms_pSingleton->GetString(0x31);
    const TWCHAR *wszNo = T2Locale::ms_pSingleton->GetString(0x32);
    m_oUnk2C.AddText(wszTitle, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oUnk2C.AddButton(wszYes, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk374, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(wszNo, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk374, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.SetStyles(&AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk374, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk3EC, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oUnk2C.Layout(1);
    ABaseMenuState::OnInsertion();
}

void AConfirmLoadLevelState::OnRemoval()
{
    switch (m_iUnk159C) {
    case 0: {
        ABaseMenuState::OnRemoval();

        AInputDeviceHandle oZero;
        lbl_80135098->m_oUnk138 = oZero;

        TUnk7F086C1C *pUnk = lbl_801352C8;
        if (!pUnk->IsInBaseCamp() && !pUnk->IsInBonusLevel())
            lbl_801351E8->Unk7F050D14(1, 0);
        pUnk->SaveSubQuests(0);
        pUnk->LeaveLevel();

        // Leave every state above the game itself.
        AGameStateController *pStates = AGameStateController::ms_pSingleton;
        AGameState *pState = pStates->GetCurrentState();
        while (!pState->IsA(&AInGameState::ms_oClass)) {
            pStates->PopCurrentState();
            pState = pStates->GetCurrentState();
        }
        lbl_801352C8->GoToLevel(m_oUnk15CC, 1);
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

void AConfirmLoadLevelState::OnActivate()
{
    ABaseMenuState::OnActivate();
    lbl_801351E8->Unk7F051010(0x3F);
    lbl_801351E8->Unk7F050EAC();
}

void AConfirmLoadLevelState::OnDeactivate()
{
    lbl_801351E8->Unk7F050E54();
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
