// Unit 0x7F055FDC-0x7F056474: AConfirmCreateSaveGameMenuState, which asks before a new save file is made.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/AInGameDisableAutosaveState.h"
#include "game/SaveGameMenuStates.h"
#include "game/TUnk7F004000.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk7F0A7C60.h"
#include "game/TUnk7F0ADD3C.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk80135224.h"

extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");
extern TUnk7F004000 lbl_800AD55C __asm__("lbl_800AD55C");
extern TUnk7F0ADD3C *lbl_801354F0 __asm__("lbl_801354F0");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");

TClass *AConfirmCreateSaveGameMenuState::GetClass() const { return &ms_oClass; }
TObject *AConfirmCreateSaveGameMenuState::CreateTObject() { return (TObject *)new AConfirmCreateSaveGameMenuState(); }
TObject *AConfirmCreateSaveGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AConfirmCreateSaveGameMenuState(); }
void AConfirmCreateSaveGameMenuState::InitialiseClass() {}
void AConfirmCreateSaveGameMenuState::DeinitialiseClass() {}
TClass AConfirmCreateSaveGameMenuState::ms_oClass("AConfirmCreateSaveGameMenuState", &ABaseMenuState::ms_oClass, AConfirmCreateSaveGameMenuState::CreateTObject, AConfirmCreateSaveGameMenuState::CreateTObjectInPlace,
                       AConfirmCreateSaveGameMenuState::InitialiseClass, AConfirmCreateSaveGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AConfirmCreateSaveGameMenuState), 4);

AConfirmCreateSaveGameMenuState::AConfirmCreateSaveGameMenuState()
    : m_pFile(TNULL)
{
}

AConfirmCreateSaveGameMenuState::~AConfirmCreateSaveGameMenuState() {}

void AConfirmCreateSaveGameMenuState::OnInsertion()
{
    const void *pTitle = lbl_80135774->Unk7F18ECE0(0x1db);
    const void *pYes = lbl_80135774->Unk7F18ECE0(0x31);
    const void *pNo = lbl_80135774->Unk7F18ECE0(0x32);
    m_oUnk2C.Unk7F06BA6C(pTitle, &lbl_80135224->m_pUnk58->m_aUnk4C);
    m_oUnk2C.Unk7F06B9DC(pYes, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(pNo, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk3EC, &lbl_80135224->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(1);
    ABaseMenuState::OnInsertion();
}

void AConfirmCreateSaveGameMenuState::OnRemoval()
{
    TINT iChoice = m_iUnk159C;
    switch (iChoice) {
    case 0: {
        ACreateSaveGameMenuState *pMenu = new (lbl_801361A0) ACreateSaveGameMenuState();
        pMenu->SetFile(m_pFile);
        pMenu->Unk7F050CE4(0x24);
        break;
    }
    case 1: {
        Unk7F056338();
        TBOOL bFlag = lbl_801354F0->IsUnk35C();
        if (bFlag) {
            AInGameDisableAutosaveState *pMenu = new (lbl_801361A0) AInGameDisableAutosaveState();
            if (lbl_801354F0->m_iUnk35C == 2)
                pMenu->m_iUnk15CC = 0;
            pMenu->Unk7F050CE4(0xa);
        } else {
            lbl_800AD55C.Unk7F004F50(0);
            lbl_800AD55C.m_pUnk2C->Unk7F0A7AB4();
            TUnk7F0A7D38 *pData = lbl_800AD55C.m_pUnk28->m_pUnkC;
            pData->GetSlot(0).m_oUnk4.Unk7F0A7AB4();
            pData->GetSlot(0).m_iUnk0 = iChoice;
            lbl_801352C8->Unk7F0894AC(TString8("A1L1-001"), 0);
            AInGameDisableAutosaveState *pMenu = new (lbl_801361A0) AInGameDisableAutosaveState();
            pMenu->m_iUnk15CC = bFlag;
            pMenu->Unk7F050CE4(0xa);
        }
        break;
    }
    default:
        Unk7F056338();
        if (!lbl_801354F0->IsUnk35C())
            Unk7F044DEC();
        break;
    }
    ABaseMenuState::OnRemoval();
}

void AConfirmCreateSaveGameMenuState::Unk7F056338()
{
    delete m_pFile;
    m_pFile = TNULL;
}

void AConfirmCreateSaveGameMenuState::SetFile(TUnk7F0A7C60 *a_pFile)
{
    m_pFile = a_pFile;
}
