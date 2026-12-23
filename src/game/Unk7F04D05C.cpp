// Unit 0x7F04D05C-0x7F04D3CC: AFailedAutosaveMenuState, shown when an autosave failed.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AInGameDisableAutosaveState.h"
#include "game/TUnk7F0ADD3C.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk80135224.h"
#include "game/TUnkStateMgr.h"

// Asks whether to try again or to turn autosave off.
class AFailedAutosaveMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AFailedAutosaveMenuState();
    virtual ~AFailedAutosaveMenuState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

class ASyncAutosaveState : public TObject {
public:
    ASyncAutosaveState() __asm__("__18ASyncAutosaveState");
    virtual void Unk1();
    virtual void Unk2();
    virtual void Unk3();
    virtual void Unk4();
    virtual void Unk5();
    virtual void Unk6();
    virtual void Unk7();
    virtual void Unk8();
    virtual void Unk9();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();

    TUINT8 m_aUnk[0x2D0];
};

extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");
extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");
extern TUnk7F0ADD3C *lbl_801354F0 __asm__("lbl_801354F0");

TClass *AFailedAutosaveMenuState::GetClass() const { return &ms_oClass; }
TObject *AFailedAutosaveMenuState::CreateTObject() { return (TObject *)new AFailedAutosaveMenuState(); }
TObject *AFailedAutosaveMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AFailedAutosaveMenuState(); }
void AFailedAutosaveMenuState::InitialiseClass() {}
void AFailedAutosaveMenuState::DeinitialiseClass() {}
TClass AFailedAutosaveMenuState::ms_oClass("AFailedAutosaveMenuState", &ABaseMenuState::ms_oClass, AFailedAutosaveMenuState::CreateTObject, AFailedAutosaveMenuState::CreateTObjectInPlace,
                       AFailedAutosaveMenuState::InitialiseClass, AFailedAutosaveMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AFailedAutosaveMenuState), 4);

AFailedAutosaveMenuState::AFailedAutosaveMenuState() {}

AFailedAutosaveMenuState::~AFailedAutosaveMenuState() {}

void AFailedAutosaveMenuState::OnInsertion()
{
    const void *pTitle = lbl_80135774->Unk7F18ECE0(0x67);
    const void *pRetry = lbl_80135774->Unk7F18ECE0(0x5f);
    const void *pOff = lbl_80135774->Unk7F18ECE0(0x66);
    m_oUnk2C.Unk7F06BA6C(pTitle, &lbl_80135224->m_pUnk58->m_aUnk4C);
    m_oUnk2C.Unk7F06B9DC(pRetry, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(pOff, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk3EC, &lbl_80135224->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}

void AFailedAutosaveMenuState::OnRemoval()
{
    switch (m_iUnk159C) {
    case 0: {
        ASyncAutosaveState *pState = new ASyncAutosaveState();
        pState->Unk16();
        lbl_801351C8->fn_7F0460C0(pState);
        break;
    }
    case 1: {
        lbl_801354F0->Unk7F0ADED8(-6);
        AInGameDisableAutosaveState *pMenu = new (lbl_801361A0) AInGameDisableAutosaveState();
        pMenu->Unk7F050CE4(0xa);
        break;
    }
    default:
        lbl_801354F0->Unk7F0ADED8(-6);
        break;
    }
    ABaseMenuState::OnRemoval();
}
