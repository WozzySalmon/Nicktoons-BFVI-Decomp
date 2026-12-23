// Unit 0x7F056474-0x7F0567F4: AConfirmSaveGameMenuState, which asks before saving to a slot.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/SaveGameMenuStates.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk80135224.h"

extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");

TClass *AConfirmSaveGameMenuState::GetClass() const { return &ms_oClass; }
TObject *AConfirmSaveGameMenuState::CreateTObject() { return (TObject *)new AConfirmSaveGameMenuState(); }
TObject *AConfirmSaveGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AConfirmSaveGameMenuState(); }
void AConfirmSaveGameMenuState::InitialiseClass() {}
void AConfirmSaveGameMenuState::DeinitialiseClass() {}
TClass AConfirmSaveGameMenuState::ms_oClass("AConfirmSaveGameMenuState", &ABaseMenuState::ms_oClass, AConfirmSaveGameMenuState::CreateTObject, AConfirmSaveGameMenuState::CreateTObjectInPlace,
                       AConfirmSaveGameMenuState::InitialiseClass, AConfirmSaveGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AConfirmSaveGameMenuState), 4);

AConfirmSaveGameMenuState::AConfirmSaveGameMenuState()
    : m_pFile(TNULL), m_iSlot(-1), m_bUsed(TFALSE)
{
}

AConfirmSaveGameMenuState::~AConfirmSaveGameMenuState() {}

void AConfirmSaveGameMenuState::OnInsertion()
{
    const void *pTitle = lbl_80135774->Unk7F18ECE0(m_bUsed ? 0x1e9 : 0x1e8);
    const void *pYes = lbl_80135774->Unk7F18ECE0(0x31);
    const void *pNo = lbl_80135774->Unk7F18ECE0(0x32);
    m_oUnk2C.Unk7F06BA6C(pTitle, &lbl_80135224->m_pUnk58->m_aUnk4C);
    m_oUnk2C.Unk7F06B9DC(pYes, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(pNo, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk3EC, &lbl_80135224->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(1);
    ABaseMenuState::OnInsertion();
}

void AConfirmSaveGameMenuState::OnRemoval()
{
    if (m_iUnk159C == 0) {
        ANewGameSaveMenuState *pMenu = new (lbl_801361A0) ANewGameSaveMenuState();
        pMenu->SetSlot(m_pFile, m_iSlot);
        pMenu->Unk7F050CE4(0x25);
    } else {
        ANewGameMenuState *pMenu = new (lbl_801361A0) ANewGameMenuState();
        pMenu->SetFile(m_pFile);
        pMenu->Unk7F050CE4(0x1f);
    }
    ABaseMenuState::OnRemoval();
}

void AConfirmSaveGameMenuState::SetSlot(TUnk7F0A7C60 *a_pFile, TINT a_iSlot, TBOOL a_bUsed)
{
    m_pFile = a_pFile;
    m_iSlot = a_iSlot;
    m_bUsed = a_bUsed;
}
