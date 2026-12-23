// Unit 0x7F058C0C-0x7F058E1C: ANoUsedSlotsMenuState, the menu shown when no save slot is used.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ABaseMenuState.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk80135224.h"

class ANoUsedSlotsMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ANoUsedSlotsMenuState();
    virtual ~ANoUsedSlotsMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
};

extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");

TClass *ANoUsedSlotsMenuState::GetClass() const { return &ms_oClass; }
TObject *ANoUsedSlotsMenuState::CreateTObject() { return (TObject *)new ANoUsedSlotsMenuState(); }
TObject *ANoUsedSlotsMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ANoUsedSlotsMenuState(); }
void ANoUsedSlotsMenuState::InitialiseClass() {}
void ANoUsedSlotsMenuState::DeinitialiseClass() {}
TClass ANoUsedSlotsMenuState::ms_oClass("ANoUsedSlotsMenuState", &ABaseMenuState::ms_oClass, ANoUsedSlotsMenuState::CreateTObject, ANoUsedSlotsMenuState::CreateTObjectInPlace,
                       ANoUsedSlotsMenuState::InitialiseClass, ANoUsedSlotsMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ANoUsedSlotsMenuState), 4);

ANoUsedSlotsMenuState::ANoUsedSlotsMenuState()
{
    m_iUnk15C0 = 1;
}

ANoUsedSlotsMenuState::~ANoUsedSlotsMenuState() {}

void ANoUsedSlotsMenuState::OnInsertion()
{
    const void *pTitle = lbl_80135774->Unk7F18ECE0(0x1da);
    const void *pBack = lbl_80135774->Unk7F18ECE0(0x64);
    m_oUnk2C.Unk7F06BA6C(pTitle, &lbl_80135224->m_pUnk58->m_aUnk4C);
    m_oUnk2C.Unk7F06B9DC(pBack, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk3EC, &lbl_80135224->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void ANoUsedSlotsMenuState::OnActivate()
{
    ABaseMenuState::OnActivate();
    Unk7F044FA8(0, 7, 0.0f, 0.0f);
}

void ANoUsedSlotsMenuState::OnRemoval()
{
    Unk7F044DEC();
    ABaseMenuState::OnRemoval();
}
