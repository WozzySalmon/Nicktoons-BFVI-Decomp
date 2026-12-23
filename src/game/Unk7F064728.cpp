// Registers classes ACheatsMenuState and CheatTrySavingState.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/TUnk7F18EC00.h"

class ABaseMenuState : public TObject {
public:
    ABaseMenuState() __asm__("__14ABaseMenuState");
    virtual ~ABaseMenuState();
    static TClass ms_oClass;

    virtual void Unk7F045094() __asm__("Unk7F045AF8__14ABaseMenuState");
    virtual TBOOL Unk7F04516C() __asm__("Unk7F045AFC__14ABaseMenuState");
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("OnUpdate__14ABaseMenuStatef");
    virtual void OnInsertion() __asm__("OnInsertion__14ABaseMenuState");
    virtual void OnRemoval() __asm__("OnRemoval__14ABaseMenuState");
    virtual void Unk7F045748() __asm__("OnSuspend__10AGameState");
    virtual void Unk7F04568C(void *a_pPrevious) __asm__("OnResume__10AGameStateP10AGameState");
    virtual void Unk7F044D04() __asm__("OnActivate__14ABaseMenuState");
    virtual void Unk7F044D98() __asm__("OnDeactivate__14ABaseMenuState");
    virtual TBOOL Unk7F045B04() __asm__("Unk7F045B04__10AGameState");
    virtual TBOOL Unk7F045064() __asm__("Unk7F045B0C__14ABaseMenuState");
    virtual TBOOL Unk7F045B14() __asm__("Unk7F045B14__10AGameState");
    virtual TINT Unk7F045174() __asm__("Unk7F045174__14ABaseMenuState");

    TUINT8 m_aUnk04[0x28];
};

class SaveLoadSKU : public TObject {
public:
    virtual ~SaveLoadSKU();
    static TClass ms_oClass;

    virtual void Unk4() __asm__("Unk7F045AF8__10AGameState");
    virtual TBOOL Unk5() __asm__("Unk7F045AFC__10AGameState");
    virtual void Unk6() __asm__("OnUpdate__11SaveLoadSKUf");
    virtual void Unk7() __asm__("OnInsertion__11SaveLoadSKU");
    virtual void OnRemoval() __asm__("OnRemoval__11SaveLoadSKU");
    virtual void Unk9() __asm__("OnSuspend__10AGameState");
    virtual void Unk10() __asm__("OnResume__10AGameStateP10AGameState");
    virtual void Unk11() __asm__("OnActivate__11SaveLoadSKU");
    virtual void Unk12() __asm__("OnDeactivate__11SaveLoadSKU");
    virtual void Unk13() __asm__("Unk7F045B04__10AGameState");
    virtual void Unk14() __asm__("Unk7F045B0C__10AGameState");
    virtual void Unk15() __asm__("Unk7F045B14__10AGameState");
    virtual void Unk16() __asm__("Unk16__11SaveLoadSKU");
    virtual void Unk17() __asm__("Unk17__11SaveLoadSKU");
    virtual void Unk18() __asm__("Unk18__11SaveLoadSKU");
    virtual void Unk19() __asm__("Unk19__11SaveLoadSKU");
    virtual void Unk20() __asm__("Unk20__11SaveLoadSKU");
    virtual void Unk21() __asm__("Unk21__11SaveLoadSKU");
    virtual void Unk22() __asm__("Unk22__11SaveLoadSKU");
    virtual void Unk23() __asm__("Unk23__11SaveLoadSKU");
    virtual void Unk24() __asm__("Unk24__11SaveLoadSKU");
    virtual void Unk25() __asm__("Unk25__11SaveLoadSKU");
    virtual TINT Unk26() __asm__("Unk26__11SaveLoadSKU");
};

class TUnk7F06Slider {
public:
    void Unk7F06B25C(TINT a_iValue) __asm__("fn_7F06B25C");

    TUINT8 m_aUnk[0x500];
};

class TUnk7F06Entry {
public:
    TUINT8 m_aUnk00[8];
    TUINT8 m_aUnk08[0x4bc - 8];
    TUnk7F06Slider m_oSlider;

    void Unk7F06E0A4(void *a_pText, TBOOL a_bFlag) __asm__("fn_7F06E0A4");
};

class TUnk7F06SmallItemBase {
public:
    TUINT8 m_aUnk[8];
};

class TUnk7F06SmallItem : public TUnk7F06SmallItemBase {
public:
    virtual ~TUnk7F06SmallItem();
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
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22(TBOOL a_bFlag);
};

class TUnk7F06UI {
public:
    void Unk7F06BA6C(void *a_pText, void *a_pArg) __asm__("fn_7F06BA6C");
    TUnk7F06Entry *Unk7F06BB7C(void *a_pText, TBOOL a_bFlag, void *a_pArg1, void *a_pArg2) __asm__("fn_7F06BB7C");
    TUnk7F06SmallItem *Unk7F06B9DC(void *a_pText, void *a_pArg1, void *a_pArg2) __asm__("fn_7F06B9DC");
    void Unk7F06C580(void *a_pArg1, void *a_pArg2, void *a_pArg3) __asm__("fn_7F06C580");
    void Unk7F06BD38(TINT a_iArg) __asm__("fn_7F06BD38");

    TUINT8 m_aUnk[0x1570];
};

class TUnk7F021D00 {
public:
    TINT Unk7F021D90(TINT a_iIndex) __asm__("fn_7F021D90");
    TINT Unk7F021DA0(TINT a_iIndex) __asm__("fn_7F021DA0");
    TINT Unk7F021DB0(TINT a_iIndex) __asm__("fn_7F021DB0");
    void Unk7F021D1C(TINT a_iIndex, TINT a_iValue) __asm__("fn_7F021D1C");
};

class TUnk7F06Res {
public:
    TUINT8 m_aUnk00[0x34];
    TUINT8 m_aUnk34[0x10c - 0x34];
    TUINT8 m_aUnk10C[0x244 - 0x10c];
    TUINT8 m_aUnk244[0x33C - 0x244];
    TUINT8 m_aUnk33C[0x374 - 0x33C];
    TUINT8 m_aUnk374[0x3EC - 0x374];
    TUINT8 m_aUnk3EC[0x580 - 0x3EC];
    TUINT8 m_aUnk580[4];
};

class TUnk7F06ResGlobal {
public:
    TUINT8 m_aUnk00[0x58];
    TUnk7F06Res *m_pUnk58;
};

extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk7F06ResGlobal *lbl_80135224 __asm__("lbl_80135224");
extern TUnk7F021D00 *lbl_801350EC __asm__("lbl_801350EC");

class ACheatsMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~ACheatsMenuState();

    ACheatsMenuState() __asm__("fn_7F064888");

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F064C14");
    virtual void OnInsertion();
    virtual void OnRemoval() __asm__("fn_7F064AD4");

    TINT fn_7F064BD4(TINT a_iValue) __asm__("fn_7F064BD4");

    TUnk7F06UI m_oMenu;
    TINT m_iState;
    TUINT8 m_aUnk15A0[0x2c];
    TUnk7F06Entry *m_apItems[5];
    TINT m_iUnk15E0;
};

class CheatTrySavingState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    virtual ~CheatTrySavingState() {};

    virtual void OnRemoval() __asm__("fn_7F06480C");

    TUINT8 m_aUnk[0x2d4];
};

TClass *ACheatsMenuState::GetClass() const { return &ms_oClass; }
TObject *ACheatsMenuState::CreateTObject() { return (TObject *)new ACheatsMenuState(); }
TObject *ACheatsMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ACheatsMenuState(); }
void ACheatsMenuState::InitialiseClass() {}
void ACheatsMenuState::DeinitialiseClass() {}
TClass ACheatsMenuState::ms_oClass("ACheatsMenuState", &ABaseMenuState::ms_oClass, ACheatsMenuState::CreateTObject, ACheatsMenuState::CreateTObjectInPlace,
                       ACheatsMenuState::InitialiseClass, ACheatsMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ACheatsMenuState), 4);

ACheatsMenuState::~ACheatsMenuState() {}

TDEFINE_CLASS_NORUNTIME(CheatTrySavingState, SaveLoadSKU, 0x10000, 1);

void ACheatsMenuState::OnInsertion()
{
    void *pText0 = lbl_80135774->Unk7F18ECE0(0x72);
    void *pText1 = lbl_80135774->Unk7F18ECE0(0x73);
    void *pText2 = lbl_80135774->Unk7F18ECE0(0x74);
    void *pText3 = lbl_80135774->Unk7F18ECE0(0x42);
    void *pText4 = lbl_80135774->Unk7F18ECE0(0x3F);

    m_oMenu.Unk7F06BA6C(pText0, lbl_80135224->m_pUnk58->m_aUnk34);

    for (TINT i = 0; i <= 4; i++) {
        if (lbl_801350EC->Unk7F021DA0(i) == 1) {
            TINT iTextId = lbl_801350EC->Unk7F021D90(i);
            void *pText = lbl_80135774->Unk7F18ECE0(iTextId);
            m_apItems[i] = m_oMenu.Unk7F06BB7C(pText, TTRUE,
                                               lbl_80135224->m_pUnk58->m_aUnk244,
                                               lbl_80135224->m_pUnk58->m_aUnk33C);
            m_apItems[i]->Unk7F06E0A4(pText3, TTRUE);
            m_apItems[i]->Unk7F06E0A4(pText4, TTRUE);
            TINT iValue = fn_7F064BD4(lbl_801350EC->Unk7F021DB0(i));
            m_apItems[i]->m_oSlider.Unk7F06B25C(iValue);
        } else {
            TUnk7F06SmallItem *pItem = m_oMenu.Unk7F06B9DC(pText1,
                                                          lbl_80135224->m_pUnk58->m_aUnk374,
                                                          lbl_80135224->m_pUnk58->m_aUnk10C);
            pItem->Unk22(TFALSE);
        }
    }

    m_oMenu.Unk7F06B9DC(pText2, lbl_80135224->m_pUnk58->m_aUnk374,
                       lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oMenu.Unk7F06C580(lbl_80135224->m_pUnk58->m_aUnk374,
                       lbl_80135224->m_pUnk58->m_aUnk3EC,
                       lbl_80135224->m_pUnk58->m_aUnk580);
    m_oMenu.Unk7F06BD38(0);
    ABaseMenuState::OnInsertion();
}
