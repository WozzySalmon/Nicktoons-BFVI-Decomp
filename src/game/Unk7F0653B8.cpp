// Unit 0x7F0653B8-0x7F065688: AInGameDisableAutosaveState, says that autosave is now off.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AInGameDisableAutosaveState.h"
#include "game/TUnk7F0ADD3C.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk80135224.h"

extern TUnk7F0ADD3C *lbl_801354F0 __asm__("lbl_801354F0");
extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");

TClass *AInGameDisableAutosaveState::GetClass() const { return &ms_oClass; }
TObject *AInGameDisableAutosaveState::CreateTObject() { return (TObject *)new AInGameDisableAutosaveState(); }
TObject *AInGameDisableAutosaveState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AInGameDisableAutosaveState(); }
void AInGameDisableAutosaveState::InitialiseClass() {}
void AInGameDisableAutosaveState::DeinitialiseClass() {}
TClass AInGameDisableAutosaveState::ms_oClass("AInGameDisableAutosaveState", &ABaseMenuState::ms_oClass, AInGameDisableAutosaveState::CreateTObject, AInGameDisableAutosaveState::CreateTObjectInPlace,
                       AInGameDisableAutosaveState::InitialiseClass, AInGameDisableAutosaveState::DeinitialiseClass, 0x10000,
                       sizeof(AInGameDisableAutosaveState), 4);

AInGameDisableAutosaveState::AInGameDisableAutosaveState()
    : m_iUnk15CC(1)
{
}

AInGameDisableAutosaveState::~AInGameDisableAutosaveState() {}

void AInGameDisableAutosaveState::OnInsertion()
{
    lbl_801354F0->m_iUnk0C = 0;
    const void *pTitle = lbl_80135774->Unk7F18ECE0(0x2c);
    const void *pText1 = lbl_80135774->Unk7F18ECE0(0x60);
    m_oUnk2C.Unk7F06BA6C(pTitle, &lbl_80135224->m_pUnk58->m_aUnk04);
    m_oUnk2C.Unk7F06B9DC(pText1, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk3EC, &lbl_80135224->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void AInGameDisableAutosaveState::OnRemoval()
{
    if (m_iUnk15CC)
        Unk7F044DEC();
    ABaseMenuState::OnRemoval();
}
