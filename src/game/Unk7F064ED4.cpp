// Unit 0x7F064ED4-0x7F0653B8: ACheckAutosaveMenuState and ACheckAutosave.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/SaveLoadSKU.h"
#include "game/AInGameDisableAutosaveState.h"
#include "game/TUnkStateMgr.h"

extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");
extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");

class ACheckAutosaveMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ACheckAutosaveMenuState() __asm__("fn_7F065014");
    virtual ~ACheckAutosaveMenuState();

    void SetResult(TBOOL a_bResult) __asm__("fn_7F065088");
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F0650A8");
    virtual void OnInsertion() __asm__("fn_7F065148");
    virtual void OnRemoval() __asm__("fn_7F065190");

    TINT m_iState; // 0x15CC
};

class ACheckAutosave : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    ACheckAutosave(ACheckAutosaveMenuState *a_pScreen) __asm__("fn_7F064F68");
    virtual ~ACheckAutosave() {};
    virtual void OnRemoval() __asm__("fn_7F064FB4");
    virtual TBOOL Unk5() __asm__("fn_7F065358");

    TUINT8 m_aUnk[0x2d0];
    ACheckAutosaveMenuState *m_pScreen;
};

class AInGameEnableAutosaveState : public ABaseMenuState {
public:
    AInGameEnableAutosaveState() __asm__("__26AInGameEnableAutosaveState");
};

TClass *ACheckAutosaveMenuState::GetClass() const { return &ms_oClass; }
TObject *ACheckAutosaveMenuState::CreateTObject() { return (TObject *)new ACheckAutosaveMenuState(); }
TObject *ACheckAutosaveMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ACheckAutosaveMenuState(); }
void ACheckAutosaveMenuState::InitialiseClass() {}
void ACheckAutosaveMenuState::DeinitialiseClass() {}

TClass *ACheckAutosave::GetClass() const { return &ms_oClass; }
TObject *ACheckAutosave::CreateTObject() { return TNULL; }
TObject *ACheckAutosave::CreateTObjectInPlace(void *a_pPtr) { return TNULL; }
void ACheckAutosave::InitialiseClass() {}
void ACheckAutosave::DeinitialiseClass() {}

TClass ACheckAutosaveMenuState::ms_oClass("ACheckAutosaveMenuState", &ABaseMenuState::ms_oClass, ACheckAutosaveMenuState::CreateTObject, ACheckAutosaveMenuState::CreateTObjectInPlace,
                       ACheckAutosaveMenuState::InitialiseClass, ACheckAutosaveMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ACheckAutosaveMenuState), 4);

TClass ACheckAutosave::ms_oClass("ACheckAutosave", &SaveLoadSKU::ms_oClass, ACheckAutosave::CreateTObject, ACheckAutosave::CreateTObjectInPlace,
                       ACheckAutosave::InitialiseClass, ACheckAutosave::DeinitialiseClass, 0x10000,
                       sizeof(ACheckAutosave), 1);

ACheckAutosave::ACheckAutosave(ACheckAutosaveMenuState *a_pScreen)
    : SaveLoadSKU(TNULL, TTRUE)
{
    m_pScreen = a_pScreen;
}

void ACheckAutosave::OnRemoval()
{
    m_pScreen->SetResult(Unk26() == TTRUE);
    SaveLoadSKU::OnRemoval();
}

ACheckAutosaveMenuState::ACheckAutosaveMenuState()
{
    m_iState = 0;
}

ACheckAutosaveMenuState::~ACheckAutosaveMenuState() {}

void ACheckAutosaveMenuState::SetResult(TBOOL a_bResult)
{
    if (a_bResult) {
        m_iState = 3;
    } else {
        m_iState = 4;
    }
}

TBOOL ACheckAutosaveMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    switch (m_iState) {
    case 1: {
        m_iState = 2;
        ACheckAutosave *pAutosave = new ACheckAutosave(this);
        pAutosave->Unk21();
        lbl_801351C8->fn_7F0460C0(pAutosave);
        break;
    }
    case 3:
    case 4:
        return TTRUE;
    }
    return TFALSE;
}

void ACheckAutosaveMenuState::OnInsertion()
{
    m_iState = 1;
    m_oUnk2C.Hide();
    GetUnk290().Hide();
    ABaseMenuState::OnInsertion();
}

void ACheckAutosaveMenuState::OnRemoval()
{
    if (m_iState == 3) {
        AInGameEnableAutosaveState *pState = new (lbl_801361A0) AInGameEnableAutosaveState();
        pState->Unk7F050CE4(9);
    } else {
        AInGameDisableAutosaveState *pState = new (lbl_801361A0) AInGameDisableAutosaveState();
        pState->Unk7F050CE4(10);
    }
    m_oUnk2C.Show();
    GetUnk290().Show();
    ABaseMenuState::OnRemoval();
}

inline TBOOL ACheckAutosave::Unk5() { return TTRUE; }
