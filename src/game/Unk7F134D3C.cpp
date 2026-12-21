// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropHUBBuilding: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TString8.h"

struct TUnk7F1353C8Float {
    TUINT8 m_aUnk[4];
    TFLOAT m_fUnk4;
};

struct TUnk7F1353C8Obj {
    TUINT8 m_aUnk[0x14];
    TUnk7F1353C8Float *m_pUnk14;
};

struct TUnk7F13509CData {
    TUINT8 m_aUnk[0x8c];
    TINT m_iUnk8C;
};

struct TUnk7F1353C8Global {
    TUINT8 m_aUnk[0x26c];
    TFLOAT m_fUnk26c;
};

extern TUnk7F1353C8Global *lbl_80135248 __asm__("lbl_80135248");
extern void *lbl_8013558C __asm__("lbl_8013558C");
extern void *fn_7F10E1D4(void *, void *, TFLOAT, TINT) __asm__("fn_7F10E1D4");
extern void fn_7F0765B8(void *, TINT, TFLOAT) __asm__("fn_7F0765B8");

struct AEntityIOPacket {
    TINT m_iType;
    void *m_pData;
};

class ABaseEntity;

class TUnk7F046B4D4StateMgr {
public:
    void *fn_7F04640C() __asm__("fn_7F04640C");
    void fn_7F0460C0(void *a_pState) __asm__("fn_7F0460C0");
};

class TUnk7F004000 {
public:
    void fn_7F004CA0(TINT a_iArg) __asm__("fn_7F004CA0");

    TUINT8 m_aUnk[0x40];
};

class ABaseMenuState : public TObject {
public:
    void Unk7F050CE4(TINT a_iKind) __asm__("Unk7F050CE4__14ABaseMenuStatei");
};

class AArtMenuState : public ABaseMenuState {
public:
    AArtMenuState() __asm__("fn_7F046CF4");

    TUINT8 m_aUnk[0x1678];
};

class ACutSceneBrowserState : public ABaseMenuState {
public:
    ACutSceneBrowserState() __asm__("fn_7F04A2E8");

    TUINT8 m_aUnk[0x15d0];
};

class ATrophyViewerState : public ABaseMenuState {
public:
    ATrophyViewerState() __asm__("fn_7F05275C");

    TUINT8 m_aUnk[0x108];
};

class AConfirmLoadLevelState : public ABaseMenuState {
public:
    AConfirmLoadLevelState(const TCHAR *a_szName) __asm__("fn_7F03D4BC");

    TUINT8 m_aUnk[0x15d4];
};

extern TUnk7F046B4D4StateMgr *lbl_801351C8 __asm__("lbl_801351C8");
extern TUnk7F004000 lbl_800AD55C __asm__("lbl_800AD55C");
extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");
extern const TCHAR lbl_8006AA7C[] __asm__("lbl_8006AA7C");
extern const TCHAR lbl_8006AA84[] __asm__("lbl_8006AA84");
extern const TCHAR lbl_8006AA8C[] __asm__("lbl_8006AA8C");
extern const TCHAR lbl_8006AA94[] __asm__("lbl_8006AA94");
extern const TCHAR lbl_8006AA9C[] __asm__("lbl_8006AA9C");
extern const TCHAR lbl_8006AAA4[] __asm__("lbl_8006AAA4");
extern const TCHAR lbl_8006AAAC[] __asm__("lbl_8006AAAC");
extern const TCHAR lbl_8006AAB4[] __asm__("lbl_8006AAB4");
extern const TCHAR lbl_8006AABC[] __asm__("lbl_8006AABC");
extern const TCHAR lbl_8006AAC4[] __asm__("lbl_8006AAC4");
extern const TCHAR lbl_8006AACC[] __asm__("lbl_8006AACC");
extern const TCHAR lbl_8006AAD4[] __asm__("lbl_8006AAD4");

class AVisibleEntity : public TObject {
public:
    virtual ~AVisibleEntity();
    virtual void Unk7F1353C8(TFLOAT) __asm__("fn_7F0CC0A4");
    virtual void Unk7F135488(TINT) __asm__("fn_7F0CC204");
    virtual void UnkSlot5() __asm__("fn_7F0CBEE0");
    virtual void Unk7F13509C() __asm__("PostCreate__11ABaseEntity");
    virtual void UnkSlot7() __asm__("Destroy__11ABaseEntity");
    virtual void UnkSlot8() __asm__("OnDataLoad__11ABaseEntity");
    virtual void Unk7F134E44(void *) __asm__("fn_7F0C23A4");
    virtual void UnkSlot10() __asm__("fn_7F0C27FC");
    virtual void UnkSlot11(TINT) __asm__("fn_7F0CC2B0");
    virtual void UnkSlot12() __asm__("fn_7F0C2838");
    virtual void UnkSlot13() __asm__("fn_7F0C2870");
    virtual void UnkSlot14() __asm__("fn_7F0C289C");
    virtual void UnkSlot15() __asm__("fn_7F0CC3F0");
    virtual void UnkSlot16() __asm__("fn_7F0CC3F8");
    virtual void UnkSlot17() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual void UnkSlot18() __asm__("fn_7F0CC400");
    virtual void Unk7F13511C(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket) __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void UnkSlot20() __asm__("fn_7F0C293C");
    virtual void UnkSlot21() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void UnkSlot22() __asm__("fn_7F0CC1B8");
    virtual TUnk7F13509CData *UnkSlot23() __asm__("Unk7F0C2974__11ABaseEntity");
    virtual void UnkSlot24() __asm__("fn_7F0C297C");
    virtual void UnkSlot25() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void UnkSlot26() __asm__("fn_7F0C2284");
    virtual void UnkSlot27() __asm__("fn_7F0C29C4");
    virtual TBOOL Unk7F135524() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void UnkSlot29() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual TFLOAT Unk7F13554C() __asm__("fn_7F0C29A0");
    virtual void UnkSlot31() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void UnkSlot32() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual void UnkSlot33() __asm__("fn_7F0C22DC");
    virtual void UnkSlot34() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void UnkSlot35() __asm__("OnEnterState__11ABaseEntityi");
    virtual void UnkSlot36() __asm__("fn_7F0CC408");
    virtual TINT Unk7F135080();

    TUINT8 m_aUnk04[0x3c];
    TUINT8 m_aUnk40[0x38];
    TUnk7F1353C8Obj *m_pUnk78;
    TUINT8 m_aUnk7C[0x120 - 0x7c];
};

class TUnk7F0CB4CCBase {
public:
    void *m_pUnk0;
};

class TUnk7F0CB4CC : public TUnk7F0CB4CCBase {
public:
    virtual ~TUnk7F0CB4CC();
    virtual void Unk7F134E44(void *) __asm__("fn_7F0CB868");
    virtual void Unk7F13509C() __asm__("fn_7F0CB8DC");
    virtual void UnkSlot3() __asm__("fn_7F0CBAC4");
    virtual void UnkSlot4() __asm__("fn_7F0CBC24");
    virtual void UnkTUnk7F0CBD18() __asm__("fn_7F0CBD18");
};

class AProp : public AVisibleEntity, public TUnk7F0CB4CC {
public:
    static TClass ms_oClass;
    AProp();
    virtual ~AProp();
    virtual void Unk7F1353C8(TFLOAT) __asm__("Unk7F0CB0C4__5APropf");
    virtual void UnkSlot5() __asm__("Unk7F0CAA60__5AProp");
    virtual void Unk7F13509C() __asm__("Unk7F0CAAF0__5AProp");
    virtual void Unk7F134E44(void *) __asm__("fn_7F0CAA80");
    virtual void UnkSlot12() __asm__("fn_7F0CAD70");
    virtual void UnkSlot14() __asm__("fn_7F0CAF30");
    virtual TUnk7F13509CData *UnkSlot23() __asm__("Unk7F0CB45C__5AProp");
    virtual void UnkSlot26() __asm__("Unk7F0CACCC__5APropG8TVector4");
    virtual void UnkSlot27() __asm__("fn_7F0CAEA8");
    virtual void UnkSlot32() __asm__("Unk7F0CB46C__5AProp");
    virtual TINT Unk7F135080() __asm__("Unk7F0CB464__5AProp");
    virtual void UnkSlot38() __asm__("fn_7F0CAB14");

    TUINT8 m_aUnk128[0x8];
    TINT m_iUnk130;
    TINT m_iUnk134;
    TUnk7F13509CData *m_pUnk138;
    TINT m_iUnk13c;

    void Unk7F0C2134(TINT) __asm__("fn_7F0C2134");
};

class APropHUBBuilding : public AProp {
    TDECLARE_CLASS();

public:
    APropHUBBuilding();
    virtual ~APropHUBBuilding();
    virtual void Unk7F1353C8(TFLOAT);
    virtual void Unk7F135488(TINT);
    virtual void Unk7F13509C();
    virtual void Unk7F134E44(void *) __asm__("fn_7F134E44");
    virtual void Unk7F13511C(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket);
    virtual TBOOL Unk7F135524();
    virtual TFLOAT Unk7F13554C();
    virtual TINT Unk7F135080();

    TINT m_iState140;
    TINT m_iMesh144;
    TINT m_iUnk148;
    TINT m_iUnk14c;
    TINT m_iUnk150;
    TINT m_iUnk154;
    TINT m_iUnk158;
    TFLOAT m_fInteractionRadius15c;
    TINT m_iInteractionType160;
    TINT m_iDescriptionID164;
    TINT m_iUpgradedDescriptionID168;
    TINT m_iUnk16c;
};

TClass *APropHUBBuilding::GetClass() const { return &ms_oClass; }
TObject *APropHUBBuilding::CreateTObject() { return (TObject *)new APropHUBBuilding(); }
TObject *APropHUBBuilding::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropHUBBuilding(); }
void APropHUBBuilding::InitialiseClass() {}
void APropHUBBuilding::DeinitialiseClass() {}
TClass APropHUBBuilding::ms_oClass("APropHUBBuilding", &AProp::ms_oClass, APropHUBBuilding::CreateTObject, APropHUBBuilding::CreateTObjectInPlace,
                       APropHUBBuilding::InitialiseClass, APropHUBBuilding::DeinitialiseClass, 0x10000,
                       sizeof(APropHUBBuilding), 16);

APropHUBBuilding::APropHUBBuilding() {
    m_iState140 = 1;
    m_iDescriptionID164 = 0;
    m_iUpgradedDescriptionID168 = 0;
    m_iUnk16c = 0;
}

APropHUBBuilding::~APropHUBBuilding() {}

void APropHUBBuilding::Unk7F135488(TINT) {}

TINT APropHUBBuilding::Unk7F135080() {
    if (m_iState140 == 2) {
        return m_iMesh144;
    }
    return m_iUnk130;
}

TBOOL APropHUBBuilding::Unk7F135524() {
    return m_iState140 == 2 || m_iInteractionType160 == 0xe;
}

TFLOAT APropHUBBuilding::Unk7F13554C() {
    return m_fInteractionRadius15c;
}

void APropHUBBuilding::Unk7F1353C8(TFLOAT a_f) {
    AProp::Unk7F1353C8(a_f);
    if (m_iState140 != 0) {
        void *pResult = fn_7F10E1D4(lbl_8013558C, &m_aUnk40, m_fInteractionRadius15c, 1);
        if (pResult != TNULL) {
            if (m_iUnk16c == 0) {
                TINT desc;
                TUnk7F1353C8Global *pGlobal = lbl_80135248;
                if (m_iState140 == 1 && m_iInteractionType160 != 0xe) {
                    desc = m_iDescriptionID164;
                } else {
                    desc = m_iUpgradedDescriptionID168;
                }
                fn_7F0765B8(pGlobal, desc, m_pUnk78->m_pUnk14->m_fUnk4);
            } else {
                lbl_80135248->m_fUnk26c = m_pUnk78->m_pUnk14->m_fUnk4;
            }
            m_iUnk16c = 1;
        } else {
            m_iUnk16c = 0;
        }
    }
}

void APropHUBBuilding::Unk7F13509C() {
    if (m_iState140 == 0) {
        UnkSlot11(0);
        AProp::Unk7F0C2134(0);
        UnkSlot23()->m_iUnk8C = 0;
    }
    AProp::Unk7F13509C();
}

void APropHUBBuilding::Unk7F13511C(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket)
{
    if (a_rPacket.m_iType != 2)
        return;

    lbl_801351C8->fn_7F04640C();
    TString8 oName;
    switch (m_iInteractionType160) {
    case 0: oName = lbl_8006AA7C; break;
    case 1: oName = lbl_8006AA84; break;
    case 2: oName = lbl_8006AA8C; break;
    case 3: oName = lbl_8006AA94; break;
    case 4: oName = lbl_8006AA9C; break;
    case 5: oName = lbl_8006AAA4; break;
    case 6: oName = lbl_8006AAAC; break;
    case 7: oName = lbl_8006AAB4; break;
    case 8: oName = lbl_8006AABC; break;
    case 9: oName = lbl_8006AAC4; break;
    case 10: oName = lbl_8006AACC; break;
    case 11: oName = lbl_8006AAD4; break;
    case 12: {
        lbl_800AD55C.fn_7F004CA0(1);
        AArtMenuState *pState = new (lbl_801361A0) AArtMenuState();
        pState->Unk7F050CE4(0x11);
        return;
    }
    case 13: {
        lbl_800AD55C.fn_7F004CA0(1);
        ACutSceneBrowserState *pState = new (lbl_801361A0) ACutSceneBrowserState();
        pState->Unk7F050CE4(0x13);
        return;
    }
    case 14: {
        lbl_800AD55C.fn_7F004CA0(1);
        lbl_801351C8->fn_7F0460C0(new (lbl_801361A0) ATrophyViewerState());
        return;
    }
    default:
        return;
    }
    TString8 &rName = oName;
    lbl_800AD55C.fn_7F004CA0(1);
    lbl_801351C8->fn_7F0460C0(new (lbl_801361A0) AConfirmLoadLevelState(rName.m_pBuffer));
}
