// Unit 0x7F04CD1C-0x7F04D05C: AExtrasMenuState, the extras menu.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ACheatsMenuState.h"
#include "game/AVideoMenuState.h"
#include "game/ABaseMenuState.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk80135224.h"

// The extras menu.
class AExtrasMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AExtrasMenuState();
    virtual ~AExtrasMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");

TClass *AExtrasMenuState::GetClass() const { return &ms_oClass; }
TObject *AExtrasMenuState::CreateTObject() { return (TObject *)new AExtrasMenuState(); }
TObject *AExtrasMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AExtrasMenuState(); }
void AExtrasMenuState::InitialiseClass() {}
void AExtrasMenuState::DeinitialiseClass() {}
TClass AExtrasMenuState::ms_oClass("AExtrasMenuState", &ABaseMenuState::ms_oClass, AExtrasMenuState::CreateTObject, AExtrasMenuState::CreateTObjectInPlace,
                       AExtrasMenuState::InitialiseClass, AExtrasMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AExtrasMenuState), 4);

AExtrasMenuState::AExtrasMenuState() {}

AExtrasMenuState::~AExtrasMenuState() {}

void AExtrasMenuState::OnInsertion()
{
    const void *pTitle = lbl_80135774->Unk7F18ECE0(0x1d);
    const void *pText1 = lbl_80135774->Unk7F18ECE0(0x21);
    const void *pText2 = lbl_80135774->Unk7F18ECE0(0x72);
    m_oUnk2C.Unk7F06BA6C(pTitle, &lbl_80135224->m_pUnk58->m_aUnk34);
    m_oUnk2C.Unk7F06B9DC(pText1, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(pText2, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk3EC, &lbl_80135224->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void AExtrasMenuState::OnRemoval()
{
    switch (m_iUnk159C) {
    case 0: {
        AVideoMenuState *pMenu = new (lbl_801361A0) AVideoMenuState();
        pMenu->Unk7F050CE4(0x12);
        break;
    }
    case 1: {
        ACheatsMenuState *pMenu = new (lbl_801361A0) ACheatsMenuState();
        pMenu->Unk7F050CE4(0x14);
        break;
    }
    default:
        Unk7F044DEC();
        break;
    }
    ABaseMenuState::OnRemoval();
}
