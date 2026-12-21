// Unit 0x7F064ED4-0x7F0653B8: ACheckAutosaveMenuState and ACheckAutosave.
#include <new>
#include "toshi/TObject.h"

extern void *lbl_801351C8 __asm__("lbl_801351C8");
extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");
void fn_7F0460C0(void *a_pOwner, TObject *a_pState) __asm__("fn_7F0460C0");
void fn_7F050CE4(TObject *a_pState, TINT a_iId) __asm__("Unk7F050CE4__14ABaseMenuStatei");

class ABaseMenuState : public TObject {
public:
    ABaseMenuState() __asm__("fn_7F044A50");
    virtual ~ABaseMenuState();
    static TClass ms_oClass;

    virtual void Unk4() __asm__("fn_7F045094");
    virtual void Unk5() __asm__("fn_7F04516C");
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F044B78");
    virtual void OnInsertion() __asm__("fn_7F044C28");
    virtual void OnRemoval() __asm__("fn_7F044C90");
    virtual void Unk9() __asm__("fn_7F045748");
    virtual void Unk10() __asm__("fn_7F04568C");
    virtual void Unk11() __asm__("fn_7F044D04");
    virtual void Unk12() __asm__("fn_7F044D98");
    virtual void Unk13() __asm__("Unk7F045B04__10AGameState");
    virtual void Unk14() __asm__("fn_7F045064");
    virtual void Unk15() __asm__("Unk7F045B14__10AGameState");
    virtual void Unk16() __asm__("fn_7F045174");
};

class SaveLoadSKU : public TObject {
public:
    SaveLoadSKU(void *a_pSaveData, TBOOL a_bBackground) __asm__("fn_7F0A83C4");
    virtual ~SaveLoadSKU();
    static TClass ms_oClass;

    virtual void Unk4() __asm__("Unk7F045AF8__10AGameState");
    virtual TBOOL Unk5() __asm__("Unk7F045AFC__10AGameState");
    virtual void Unk6() __asm__("fn_7F0A8AC0");
    virtual void Unk7() __asm__("fn_7F0A8688");
    virtual void OnRemoval() __asm__("fn_7F0A86A8");
    virtual void Unk9() __asm__("fn_7F045748");
    virtual void Unk10() __asm__("fn_7F04568C");
    virtual void Unk11() __asm__("fn_7F0A8D14");
    virtual void Unk12() __asm__("fn_7F0A8D6C");
    virtual void Unk13() __asm__("Unk7F045B04__10AGameState");
    virtual void Unk14() __asm__("Unk7F045B0C__10AGameState");
    virtual void Unk15() __asm__("Unk7F045B14__10AGameState");
    virtual void Unk16() __asm__("fn_7F0A874C");
    virtual void Unk17() __asm__("fn_7F0A87B0");
    virtual void Unk18() __asm__("fn_7F0A8810");
    virtual void Unk19() __asm__("fn_7F0A8870");
    virtual void Unk20() __asm__("fn_7F0A88D0");
    virtual void Unk21() __asm__("fn_7F0A8930");
    virtual void Unk22() __asm__("fn_7F0A89DC");
    virtual void Unk23() __asm__("fn_7F0A8A28");
    virtual void Unk24() __asm__("fn_7F0A897C");
    virtual void Unk25() __asm__("fn_7F0A8A74");
    virtual TINT Unk26() __asm__("fn_7F0A8F08");
};

struct TCheckAutosavePart {
    TUINT8 m_aUnk[0x48];
    TUINT m_uiFlags;

    void Show() { m_uiFlags |= 1; }
    void Hide() { m_uiFlags &= ~1; }
};

class ACheckAutosaveMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ACheckAutosaveMenuState() __asm__("fn_7F065014");
    virtual ~ACheckAutosaveMenuState();

    void SetResult(TBOOL a_bResult) __asm__("fn_7F065088");
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F0650A8");
    virtual void OnInsertion() __asm__("fn_7F065148");
    virtual void OnRemoval() __asm__("fn_7F065190");

    TUINT8 m_aUnk04[0x28];
    TCheckAutosavePart m_oPartA;
    TUINT8 m_aUnk78[0x218];
    TCheckAutosavePart m_oPartB;
    TUINT8 m_aUnk2DC[0x12f0];
    TINT m_iState;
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
    AInGameEnableAutosaveState() __asm__("fn_7F0656F8");
    TUINT8 m_aUnk[0x15c8];
};

class AInGameDisableAutosaveState : public ABaseMenuState {
public:
    AInGameDisableAutosaveState() __asm__("fn_7F065428");
    TUINT8 m_aUnk[0x15cc];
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
    if (m_iState == 1) {
        m_iState = 2;
        ACheckAutosave *pAutosave = new ACheckAutosave(this);
        pAutosave->Unk21();
        fn_7F0460C0(lbl_801351C8, pAutosave);
        return TFALSE;
    }
    if (m_iState > 0 && m_iState <= 4)
        return m_iState >= 3;
    return TFALSE;
}

void ACheckAutosaveMenuState::OnInsertion()
{
    m_iState = 1;
    m_oPartA.Hide();
    m_oPartB.Hide();
    ABaseMenuState::OnInsertion();
}

void ACheckAutosaveMenuState::OnRemoval()
{
    if (m_iState == 3) {
        AInGameEnableAutosaveState *pState = new (lbl_801361A0) AInGameEnableAutosaveState();
        fn_7F050CE4(pState, 9);
    } else {
        AInGameDisableAutosaveState *pState = new (lbl_801361A0) AInGameDisableAutosaveState();
        fn_7F050CE4(pState, 10);
    }
    m_oPartA.Show();
    m_oPartB.Show();
    ABaseMenuState::OnRemoval();
}

inline TBOOL ACheckAutosave::Unk5() { return TTRUE; }
