// Unit 0x7F065944-0x7F065C84: AChangedMemCardConfirmSaveMenuState, asks before saving when the memory card has changed.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AInGameDisableAutosaveState.h"
#include "game/SaveGameMenuStates.h"
#include "game/TUnk7F0ADD3C.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk80135224.h"

// Asks before saving when the memory card has changed.
class AChangedMemCardConfirmSaveMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AChangedMemCardConfirmSaveMenuState();
    virtual ~AChangedMemCardConfirmSaveMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");
extern TUnk7F0ADD3C *lbl_801354F0 __asm__("lbl_801354F0");

TClass *AChangedMemCardConfirmSaveMenuState::GetClass() const { return &ms_oClass; }
TObject *AChangedMemCardConfirmSaveMenuState::CreateTObject() { return (TObject *)new AChangedMemCardConfirmSaveMenuState(); }
TObject *AChangedMemCardConfirmSaveMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AChangedMemCardConfirmSaveMenuState(); }
void AChangedMemCardConfirmSaveMenuState::InitialiseClass() {}
void AChangedMemCardConfirmSaveMenuState::DeinitialiseClass() {}
TClass AChangedMemCardConfirmSaveMenuState::ms_oClass("AChangedMemCardConfirmSaveMenuState", &ABaseMenuState::ms_oClass, AChangedMemCardConfirmSaveMenuState::CreateTObject, AChangedMemCardConfirmSaveMenuState::CreateTObjectInPlace,
                       AChangedMemCardConfirmSaveMenuState::InitialiseClass, AChangedMemCardConfirmSaveMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AChangedMemCardConfirmSaveMenuState), 4);

AChangedMemCardConfirmSaveMenuState::AChangedMemCardConfirmSaveMenuState() {}

AChangedMemCardConfirmSaveMenuState::~AChangedMemCardConfirmSaveMenuState() {}

void AChangedMemCardConfirmSaveMenuState::OnInsertion()
{
    const void *pTitle = lbl_80135774->Unk7F18ECE0(0x1f4);
    const void *pText1 = lbl_80135774->Unk7F18ECE0(0x31);
    const void *pText2 = lbl_80135774->Unk7F18ECE0(0x32);
    m_oUnk2C.Unk7F06BA6C(pTitle, &lbl_80135224->m_pUnk58->m_aUnk4C);
    m_oUnk2C.Unk7F06B9DC(pText1, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(pText2, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk3EC, &lbl_80135224->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(1);
    ABaseMenuState::OnInsertion();
}

void AChangedMemCardConfirmSaveMenuState::OnRemoval()
{
    if (m_iUnk159C == 0) {
        APreNewGameMenuState *pMenu = new (lbl_801361A0) APreNewGameMenuState();
        pMenu->Unk7F050CE4(0x20);
    } else {
        AInGameDisableAutosaveState *pMenu = new (lbl_801361A0) AInGameDisableAutosaveState();
        if (lbl_801354F0->m_iUnk35C == 2)
            pMenu->m_iUnk15CC = 0;
        pMenu->Unk7F050CE4(0xa);
    }
    ABaseMenuState::OnRemoval();
}
