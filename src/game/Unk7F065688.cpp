// Unit 0x7F065688-0x7F065944: AInGameEnableAutosaveState, says that autosave is now on.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ABaseMenuState.h"
#include "game/TUnk7F0ADD3C.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk80135224.h"

// Says that autosave is now on.
class AInGameEnableAutosaveState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AInGameEnableAutosaveState();
    virtual ~AInGameEnableAutosaveState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

extern TUnk7F0ADD3C *lbl_801354F0 __asm__("lbl_801354F0");
extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");

TClass *AInGameEnableAutosaveState::GetClass() const { return &ms_oClass; }
TObject *AInGameEnableAutosaveState::CreateTObject() { return (TObject *)new AInGameEnableAutosaveState(); }
TObject *AInGameEnableAutosaveState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AInGameEnableAutosaveState(); }
void AInGameEnableAutosaveState::InitialiseClass() {}
void AInGameEnableAutosaveState::DeinitialiseClass() {}
TClass AInGameEnableAutosaveState::ms_oClass("AInGameEnableAutosaveState", &ABaseMenuState::ms_oClass, AInGameEnableAutosaveState::CreateTObject, AInGameEnableAutosaveState::CreateTObjectInPlace,
                       AInGameEnableAutosaveState::InitialiseClass, AInGameEnableAutosaveState::DeinitialiseClass, 0x10000,
                       sizeof(AInGameEnableAutosaveState), 4);

AInGameEnableAutosaveState::AInGameEnableAutosaveState() {}

AInGameEnableAutosaveState::~AInGameEnableAutosaveState() {}

void AInGameEnableAutosaveState::OnInsertion()
{
    lbl_801354F0->m_iUnk0C = 1;
    const void *pTitle = lbl_80135774->Unk7F18ECE0(0x2b);
    const void *pText1 = lbl_80135774->Unk7F18ECE0(0x60);
    m_oUnk2C.Unk7F06BA6C(pTitle, &lbl_80135224->m_pUnk58->m_aUnk04);
    m_oUnk2C.Unk7F06B9DC(pText1, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk3EC, &lbl_80135224->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void AInGameEnableAutosaveState::OnRemoval()
{
    Unk7F044DEC();
    ABaseMenuState::OnRemoval();
}
