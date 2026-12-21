// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAppInitState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AGameState : public TObject {
public:
    AGameState() __asm__("fn_7F045304");
    virtual ~AGameState();
    virtual void Unk3() __asm__("Unk7F045AF8__10AGameState");
    virtual TBOOL Unk4() __asm__("Unk7F045AFC__10AGameState");
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F0453F4");
    virtual void OnInsertion() __asm__("fn_7F045518");
    virtual void OnRemoval() __asm__("fn_7F0455CC");
    virtual void OnSuspend() __asm__("fn_7F045748");
    virtual void OnResume(AGameState *a_pPreviousState) __asm__("fn_7F04568C");
    virtual void OnActivate() __asm__("fn_7F045820");
    virtual void OnDeactivate() __asm__("fn_7F0458D4");
    virtual TBOOL Unk12() __asm__("Unk7F045B04__10AGameState");
    virtual TBOOL Unk13() __asm__("Unk7F045B0C__10AGameState");
    virtual TBOOL Unk14() __asm__("Unk7F045B14__10AGameState");

    static TClass ms_oClass;
};

class AAppInitState : public AGameState {
    TDECLARE_CLASS();

public:
    virtual ~AAppInitState();

    AAppInitState() __asm__("fn_7F03C3F8");
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F03C508");
    virtual void OnInsertion() __asm__("fn_7F03C4C0");
    virtual void OnRemoval() __asm__("fn_7F03C908");

    TUINT8 m_aUnk[0x28];
};

class TUnk7F04229C : public AGameState {
public:
    TUnk7F04229C() __asm__("fn_7F04229C");

    TUINT8 m_aUnk[0x48];
};

class AFrontEndMovieState : public AGameState {
public:
    AFrontEndMovieState() __asm__("fn_7F04D43C");

    TUINT8 m_aUnk[0x154];
};

class ASaveLoadStartAppState : public AGameState {
public:
    ASaveLoadStartAppState(void *a_pData, TBOOL a_bFlag) __asm__("__22ASaveLoadStartAppStateP12TUnk7F240314i");
    virtual void Unk27();

    TUINT8 m_aUnk[0x2d0];
};

class AHealthMenuState : public AGameState {
public:
    AHealthMenuState() __asm__("__16AHealthMenuState");

    TUINT8 m_aUnk[0x30];
};

extern void *lbl_80135224;
extern void *lbl_80135140;
extern void *lbl_80135190;
extern TMemory::MemBlock *lbl_801361A0;
extern void *lbl_801351C8;
extern void *lbl_800AD584[];
extern TINT lbl_800AD5B8[];

void fn_7F067474(void *a_pManager, TINT a_iValue) __asm__("fn_7F067474");
void *fn_7F03142C(void *a_pManager, void *a_pArg) __asm__("fn_7F03142C");
void fn_7F031668(void *a_pManager, void *a_pObject) __asm__("fn_7F031668");
void fn_7F0460C0(void *a_pController, void *a_pState) __asm__("fn_7F0460C0");

TClass *AAppInitState::GetClass() const { return &ms_oClass; }
TObject *AAppInitState::CreateTObject() { return (TObject *)new AAppInitState(); }
TObject *AAppInitState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAppInitState(); }
void AAppInitState::InitialiseClass() {}
void AAppInitState::DeinitialiseClass() {}
TClass AAppInitState::ms_oClass("AAppInitState", &AGameState::ms_oClass, AAppInitState::CreateTObject, AAppInitState::CreateTObjectInPlace,
                       AAppInitState::InitialiseClass, AAppInitState::DeinitialiseClass, 0x10000,
                       sizeof(AAppInitState), 4);

AAppInitState::AAppInitState() {}
AAppInitState::~AAppInitState() {}

void fn_7F03C464(void *a_pArg) __asm__("fn_7F03C464");
void fn_7F03C464(void *a_pArg)
{
    lbl_80135190 = fn_7F03142C(lbl_80135140, a_pArg);
}

void fn_7F03C490() __asm__("fn_7F03C490");
void fn_7F03C490()
{
    fn_7F031668(lbl_80135140, lbl_80135190);
    lbl_80135190 = TNULL;
}

void AAppInitState::OnInsertion()
{
    fn_7F067474(lbl_80135224, 0);
    fn_7F067474(lbl_80135224, 1);
    AGameState::OnInsertion();
}

void AAppInitState::OnRemoval()
{
    AGameState::OnRemoval();

    if (lbl_800AD5B8[0] != 0)
        fn_7F0460C0(lbl_801351C8, new (lbl_801361A0) TUnk7F04229C());
    else
        fn_7F0460C0(lbl_801351C8, new (lbl_801361A0) AFrontEndMovieState());

    ASaveLoadStartAppState *pState = new (lbl_801361A0) ASaveLoadStartAppState(lbl_800AD584[0], 1);
    pState->Unk27();
    fn_7F0460C0(lbl_801351C8, pState);

    fn_7F0460C0(lbl_801351C8, new (lbl_801361A0) AHealthMenuState());
}
