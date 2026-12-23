// Unit 0x7F057594-0x7F0578C4: ANewGameRestartMenuState, shown when a new game could not be saved.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/SaveGameMenuStates.h"
#include "game/TUnk7F0ADD3C.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk80135224.h"

extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");
extern TUnk7F0ADD3C *lbl_801354F0 __asm__("lbl_801354F0");

TClass *ANewGameRestartMenuState::GetClass() const { return &ms_oClass; }
TObject *ANewGameRestartMenuState::CreateTObject() { return (TObject *)new ANewGameRestartMenuState(); }
TObject *ANewGameRestartMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ANewGameRestartMenuState(); }
void ANewGameRestartMenuState::InitialiseClass() {}
void ANewGameRestartMenuState::DeinitialiseClass() {}
TClass ANewGameRestartMenuState::ms_oClass("ANewGameRestartMenuState", &ABaseMenuState::ms_oClass, ANewGameRestartMenuState::CreateTObject, ANewGameRestartMenuState::CreateTObjectInPlace,
                       ANewGameRestartMenuState::InitialiseClass, ANewGameRestartMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ANewGameRestartMenuState), 4);

ANewGameRestartMenuState::ANewGameRestartMenuState() {}

ANewGameRestartMenuState::~ANewGameRestartMenuState() {}

void ANewGameRestartMenuState::OnInsertion()
{
    const void *pTitle = lbl_80135774->Unk7F18ECE0(0x1f5);
    const void *pRetry = lbl_80135774->Unk7F18ECE0(0x5f);
    const void *pLeave = lbl_80135774->Unk7F18ECE0(0x61);
    m_oUnk2C.Unk7F06BA6C(pTitle, &lbl_80135224->m_pUnk58->m_aUnk4C);
    m_oUnk2C.Unk7F06B9DC(pRetry, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(pLeave, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk3EC, &lbl_80135224->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void ANewGameRestartMenuState::OnRemoval()
{
    if (m_iUnk159C == 0) {
        APreNewGameMenuState *pMenu = new (lbl_801361A0) APreNewGameMenuState();
        pMenu->Unk7F050CE4(0x20);
    } else {
        if (!lbl_801354F0->IsUnk35C())
            Unk7F044DEC();
    }
    ABaseMenuState::OnRemoval();
}
