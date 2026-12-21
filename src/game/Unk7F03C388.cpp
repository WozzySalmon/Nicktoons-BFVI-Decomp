// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAppInitState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "game/AMoviePlayer.h"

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

class TUnk800AD55C {
public:
    void Unk7F004F58() __asm__("fn_7F004F58");

    TUINT8 m_aUnk[0x28];
};

class TUnk7F067140 {
public:
    void Unk7F067318() __asm__("fn_7F067318");
};

class TUnk7F02AAD8Target {
public:
    void Unk7F02AAD8() __asm__("fn_7F02AAD8");
};

struct TUnk80135134 {
    TUINT8 m_aUnk[8];
    TUnk7F02AAD8Target *m_pUnk8;
};

class TUnk80135080 {
public:
    TBOOL Unk7F005708() __asm__("fn_7F005708");
};

class TUnk7F00A754 {
public:
    TUnk7F00A754() __asm__("fn_7F00C870");

    TUINT8 m_aUnk[0x49c];
};

class TUnk7F05023C {
public:
    TUnk7F05023C() __asm__("fn_7F05023C");
    void Unk7F050F04() __asm__("fn_7F050F04");

    TUINT8 m_aUnk[0xa0];
};

class TUnk7F0697A0 {
public:
    TUnk7F0697A0() __asm__("fn_7F0697A0");

    TUINT8 m_aUnk[0x10];
};

class TUnk7F087C0C {
public:
    TUnk7F087C0C() __asm__("fn_7F087C0C");

    TUINT8 m_aUnk[0x498];
};

class TUnk7F13B6EC {
public:
    TUnk7F13B6EC() __asm__("fn_7F13B6EC");

    TUINT8 m_aUnk[0x390];
};

class TUnk7F0B070C {
public:
    TUnk7F0B070C() __asm__("__12TUnk7F0B070C");

    TUINT8 m_aUnk[0xb0];
};

class TUnk7F0214AC {
public:
    TUnk7F0214AC() __asm__("fn_7F0214AC");

    TUINT8 m_aUnk[0x13c];
};

class TUnk7F10D2DC {
public:
    TUnk7F10D2DC() __asm__("fn_7F10D2DC");

    TUINT8 m_aUnk[0x54];
};

class TUnk7F01610C {
public:
    TUnk7F01610C() __asm__("fn_7F01610C");

    TUINT8 m_aUnk[0x7f50];
};

class TUnk801350D0 {
public:
    void Unk7F016854() __asm__("fn_7F016854");
    void Unk7F016814() __asm__("fn_7F016814");
};

class TUnk7F1794D0Target {
public:
    void Unk7F1794D0(TBOOL a_bFlag) __asm__("fn_7F1794D0");
};

class TUnk7F011A28 {
public:
    TUnk7F011A28() __asm__("fn_7F011A28");

    TUINT8 m_aUnk[0x54];
};

class TUnk7F012FF8 {
public:
    TUnk7F012FF8() __asm__("fn_7F012FF8");

    TUINT8 m_aUnk[0x20];
};

class TUnk80135778 {
public:
    void Unk7F18EDCC() __asm__("fn_7F18EDCC");
};

class TUnk7F0A7F4C {
public:
    TUINT8 Unk7F0A816C() __asm__("Unk7F0A816C__12TUnk7F0A7F4C");

    TFLOAT m_fUnk0;
    TFLOAT m_fUnk4;
    TFLOAT m_fUnk8;
    TUINT8 m_uiUnkC;
    TUINT8 m_uiUnkD;
    TUINT8 m_uiUnkE;
    TUINT8 m_uiUnkF;
    TUINT8 m_uiUnk10;
};

class TUnk7F0A7D38 {
public:
    TUINT8 m_aUnk0[8];
    TINT m_iUnk8;
    TUINT8 m_aUnkC[0x414];
    TUnk7F0A7F4C m_oUnk420;
};

class TUnk800AD584 {
public:
    TUINT8 m_aUnk[0xc];
    TUnk7F0A7D38 *m_pC;
};

class TUnk7F0AED7C {
public:
    TUnk7F0AED7C() __asm__("fn_7F0AED7C");
    void Unk7F0AF00C(TINT a_iUnk) __asm__("fn_7F0AF00C");

    TUINT8 m_aUnk[0x160];
};

class TUnk7F18EC00 {
public:
    TUINT8 m_aUnk[0x14c];
    TINT m_iUnk14C;
};

class ARandom {
public:
    ARandom() __asm__("fn_7F010F44");

    TUINT8 m_aUnk[0x9c];
};

class TUnk7F086D6C {
public:
    TUnk7F086D6C() __asm__("fn_7F086D6C");

    TUINT8 m_aUnk[0xc];
};

class TUnk7F0A4938 {
public:
    TUnk7F0A4938() __asm__("fn_7F0A4938");

    TINT m_aiUnk[6];
};

class TUnk7F0A4968 {
public:
    TUnk7F0A4968(const TUnk7F0A4938 &a_rConfig) __asm__("fn_7F0A4968");

    TUINT8 m_aUnk[0x190];
    void (*m_pfn190)(void *);
    void (*m_pfn194)();
    TUINT8 m_aUnk198[8];
};

class TUnk7F0940CC {
public:
    TUnk7F0940CC() __asm__("__12TUnk7F0940CC");

    TUINT8 m_aUnk[0x10];
};

class TUnk7F0ADD3C {
public:
    TUnk7F0ADD3C() __asm__("fn_7F0ADD3C");

    TUINT8 m_aUnk[0x364];
};

class TUnk7F08C6A0 {
public:
    TUnk7F08C6A0(TINT a_iUnk) __asm__("fn_7F08C6A0");

    TUINT8 m_aUnk[0xc480];
};

class TUnk7F07BFFC {
public:
    TUnk7F07BFFC() __asm__("__12TUnk7F07DB04");

    TUINT8 m_aUnk[0x10];
};

class TUnk7F032684 {
public:
    TUnk7F032684() __asm__("fn_7F032684");

    TUINT8 m_aUnk[0x15c];
};

class AModelLoader {
public:
    AModelLoader() __asm__("fn_7F023388");

    TUINT8 m_aUnk[0x148];
};

class TUnk7F025AD4 {
public:
    TUnk7F025AD4() __asm__("fn_7F025AD4");

    TUINT8 m_aUnk[0x10];
};

class TUnk7F0AF39C {
public:
    TUnk7F0AF39C() __asm__("fn_7F0AF39C");

    TUINT8 m_aUnk[0xb40];
};

class TUnk7F02EB14 {
public:
    void Unk7F030B7C(TINT a_iArg1, TINT a_iArg2, TINT a_iArg3) __asm__("fn_7F030B7C");
};

extern TUnk7F067140 *lbl_80135224;
extern TUnk7F02EB14 *lbl_80135138;
extern void *lbl_80135140;
extern void *lbl_80135190;
extern TMemory::MemBlock *lbl_801361A0;
extern void *lbl_801351C8;
extern TUnk800AD584 *lbl_800AD584[];
extern TINT lbl_800AD5B8[];
extern TUnk800AD55C lbl_800AD55C __asm__("lbl_800AD55C");
extern TUnk80135080 *lbl_80135080;
extern TUnk80135134 *lbl_80135134;
extern TUnk801350D0 *lbl_801350D0;
extern TUnk7F1794D0Target *lbl_801356F0;
extern TUnk80135778 *lbl_80135778;
extern TUnk7F0AED7C *lbl_801354F8;
extern TUnk7F18EC00 *lbl_80135774;
extern TUnk7F05023C *lbl_801351E8;
extern AMoviePlayer *lbl_801350A8;

void fn_7F0110B0() __asm__("fn_7F0110B0");
void fn_7F0878A8() __asm__("fn_7F0878A8");
void fn_7F011128() __asm__("fn_7F011128");
void fn_7F015CA8(TINT a_iUnk) __asm__("fn_7F015CA8");
void fn_7F016090() __asm__("fn_7F016090");
TINT fn_7F016074() __asm__("fn_7F016074");
void fn_7F015B5C(TINT a_iUnk) __asm__("fn_7F015B5C");
void fn_7F015B84(TFLOAT a_fUnk) __asm__("fn_7F015B84");
void fn_7F015BD8(TFLOAT a_fUnk) __asm__("fn_7F015BD8");
void fn_7F015C48(TFLOAT a_fUnk) __asm__("fn_7F015C48");
void fn_7F015F7C(TINT a_iUnk) __asm__("fn_7F015F7C");
void fn_7F00FF48() __asm__("Create__16ABINKMoviePlayer");
void fn_7F18E2CC(const TCHAR *a_szName) __asm__("fn_7F18E2CC");
void fn_7F18D388(const TCHAR *a_szName) __asm__("fn_7F18D388");
void fn_7F0664BC() __asm__("fn_7F0664BC");
void fn_7F07E308() __asm__("fn_7F07E308");
void fn_7F04A378() __asm__("fn_7F04A378");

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

TBOOL AAppInitState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (lbl_80135080->Unk7F005708() == 0) {
        fn_7F0110B0();
        lbl_800AD55C.Unk7F004F58();
        lbl_80135224->Unk7F067318();
        lbl_80135134->m_pUnk8->Unk7F02AAD8();

        new TUnk7F00A754();
        new TUnk7F05023C();
        new TUnk7F0697A0();
        new TUnk7F087C0C();
        new TUnk7F13B6EC();
        new TUnk7F0B070C();
        new TUnk7F0214AC();
        new TUnk7F10D2DC();
        fn_7F0878A8();
        fn_7F011128();
        new TUnk7F01610C();
        TUnk801350D0 *pUnkD0 = lbl_801350D0;
        pUnkD0->Unk7F016854();
        lbl_801356F0->Unk7F1794D0(1);
        pUnkD0->Unk7F016814();
        lbl_801356F0->Unk7F1794D0(1);
        new TUnk7F011A28();
        new TUnk7F012FF8();
        lbl_801356F0->Unk7F1794D0(1);
        fn_7F015CA8(0);
        do {
            fn_7F016090();
            lbl_80135778->Unk7F18EDCC();
            lbl_801356F0->Unk7F1794D0(1);
        } while (fn_7F016074() == 1);
        fn_7F015B5C(0xff);
        TUnk7F0A7F4C &rObj = lbl_800AD584[0]->m_pC->m_oUnk420;
        fn_7F015B84(rObj.m_fUnk8);
        fn_7F015BD8(rObj.m_fUnk0);
        fn_7F015C48(rObj.m_fUnk4);
        fn_7F015F7C(rObj.Unk7F0A816C());
        fn_7F00FF48();
        lbl_801350A8->OnCreate();
        new TUnk7F0AED7C();
        lbl_801354F8->Unk7F0AF00C(lbl_80135774->m_iUnk14C);
        fn_7F18E2CC("data/gui/texsec.trb");
        new ARandom();
        new TUnk7F086D6C();
        TUnk7F0A4938 oConfig;
        TUnk7F0A4968 *pUnk = new TUnk7F0A4968(oConfig);
        pUnk->m_pfn190 = fn_7F03C464;
        pUnk->m_pfn194 = fn_7F03C490;
        new TUnk7F0940CC();
        fn_7F18D388("data/gui/fonts.trb");
        fn_7F0664BC();
        new TUnk7F0ADD3C();
        new TUnk7F08C6A0(0);
        new TUnk7F07BFFC();
        fn_7F07E308();
        new TUnk7F032684();
        new AModelLoader();
        new TUnk7F025AD4();
        fn_7F04A378();
        lbl_801356F0->Unk7F1794D0(1);
        lbl_801351E8->Unk7F050F04();
        lbl_801356F0->Unk7F1794D0(1);
        new TUnk7F0AF39C();
        return TTRUE;
    }

    lbl_80135138->Unk7F030B7C(0, 0, 0);
    return AGameState::OnUpdate(a_fDeltaTime);
}
