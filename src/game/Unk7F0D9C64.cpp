// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASandGrunt: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

extern TVector4 lbl_800CFFF0 __asm__("_8TVector4.VEC_ZERO");
extern TUINT8 *lbl_80135258;
extern TUINT8 lbl_800D0010[] __asm__("_8TVector4.VEC_POSY");

struct TUnk80135560 {
    TUINT8 m_aUnk0[0x320];
    TUINT32 m_uiUnk320;
};
extern TUnk80135560 *lbl_80135560;

struct TUnk158 {
    TUINT8 m_aUnk0[0x20];
    TVector4 m_vUnk20;
    TUINT8 m_aUnk30[0x8c - 0x30];
    TINT m_iUnk8C;
};

struct TUnk3F4 {
    TUINT8 m_aUnk0[0x3f4];
    TUINT32 m_uiUnk3F4;
};

class TUnkObjBase {
public:
    TUINT32 m_uiUnk0;
    TUINT32 m_uiUnk4;
};

class TUnkObj : public TUnkObjBase {
public:
    virtual void Unk0();
    virtual void Unk1();
    virtual void Unk2();
    virtual void Unk3();
    virtual void Unk4();
    virtual void Unk5();
    virtual void Unk6(TINT a_iUnk);
    virtual void Unk7();
    virtual void Unk8();
    virtual void Unk9();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual TBOOL Unk13(const TVector4 &a_rVec, TUnk158 *a_pObj, TFLOAT a_fUnk, TINT a_iUnk);
};

void Unk7F0C1170(void *a_pObj, const TVector4 &a_rVec) __asm__("fn_7F0C1170");
TBOOL Unk7F172428(const TVector4 &a_rA, const TVector4 &a_rB) __asm__("IsEqual__C8TVector4RC8TVector4");
TFLOAT Unk7F162694(void *a_pObj, TINT a_iState) __asm__("fn_7F162694");
TFLOAT Unk7F162534(void *a_pObj, TINT a_iState) __asm__("fn_7F162534");
TINT Unk7F07C420(void *a_p1, TVector4 *a_p2, void *a_p3, void *a_p4, TFLOAT a_f,
                 void *a_p5, void *a_p6, void *a_p7, void *a_p8,
                 TINT a_i1, TINT a_i2, TUINT32 a_i3, TINT a_i4) __asm__("fn_7F07C420");

class AEnemy : public TObject {
    TDECLARE_CLASS();

public:
    AEnemy() __asm__("fn_7F0CC5E8");
    virtual ~AEnemy();

    virtual void Unk7F0D9E14(TFLOAT a_fDeltaTime) __asm__("fn_7F0CCA5C");
    virtual void Unk7F0CCCF0() __asm__("fn_7F0CCCF0");
    virtual void Unk7F0CC740() __asm__("fn_7F0CC740");
    virtual void Unk7F0CC7CC() __asm__("Unk7F0CC7CC__6AEnemy");
    virtual void Unk7F0C2130() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0CC7D0() __asm__("fn_7F0CC7D0");
    virtual void Unk7F0C23A4() __asm__("fn_7F0C23A4");
    virtual void Unk7F0C27FC() __asm__("fn_7F0C27FC");
    virtual void Unk7F0CCBB0(TBOOL a_bUnk) __asm__("fn_7F0CCBB0");
    virtual void Unk7F0C4280(const TVector4 &a_rVec) __asm__("fn_7F0C4280");
    virtual void Unk7F0C2870() __asm__("fn_7F0C2870");
    virtual void Unk7F0C289C() __asm__("fn_7F0C289C");
    virtual void Unk7F0CC3F0() __asm__("fn_7F0CC3F0");
    virtual void *Unk7F0CC3F8() __asm__("fn_7F0CC3F8");
    virtual void Unk7F0C4A00() __asm__("Unk7F0C4A00__11ACharEntity");
    virtual void *Unk7F0CC400() __asm__("fn_7F0CC400");
    virtual void Unk7F0CDE50() __asm__("fn_7F0CDE50");
    virtual void Unk7F0C457C() __asm__("fn_7F0C457C");
    virtual void Unk7F0C296C() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk7F0CC1B8() __asm__("fn_7F0CC1B8");
    virtual TUnk158 *Unk7F0C4A08() __asm__("Unk7F0C4A08__11ACharEntity");
    virtual void Unk7F0C4A10() __asm__("Unk7F0C4A10__11ACharEntity");
    virtual void Unk7F0CE2BC() __asm__("fn_7F0CE2BC");
    virtual void Unk7F0CED54() __asm__("fn_7F0CED54");
    virtual void Unk7F0C29C4() __asm__("fn_7F0C29C4");
    virtual void Unk7F0C2990() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void Unk7F0C2998() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void Unk7F0C29A0() __asm__("fn_7F0C29A0");
    virtual void Unk7F0CF084() __asm__("Unk7F0CF084__6AEnemy");
    virtual void Unk7F0CF08C() __asm__("Unk7F0CF08C__6AEnemy");
    virtual void Unk7F0C22DC() __asm__("fn_7F0C22DC");
    virtual void Unk7F0DA12C(TINT a_iUnk) __asm__("fn_7F0CD228");
    virtual void Unk7F0D9F88(TINT a_iUnk) __asm__("fn_7F0CCE84");
    virtual void Unk7F0CC408() __asm__("fn_7F0CC408");
    virtual void UnkPure38() = 0;
    virtual TUnkObj *Unk7F0C49F0() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual TUnkObj *Unk7F0C49F8() __asm__("Unk7F0C49F8__11ACharEntity");
    virtual TUnk3F4 *Unk7F0C4848() __asm__("Unk7F0C4848__11ACharEntity");
    virtual void Unk7F0C4A1C() __asm__("Unk7F0C4A1C__11ACharEntity");
    virtual void Unk7F0C4A28() __asm__("Unk7F0C4A28__11ACharEntity");
    virtual void Unk7F0C4A34() __asm__("Unk7F0C4A34__11ACharEntity");
    virtual void Unk7F0CED24() __asm__("Unk7F0CED24__6AEnemy");
    virtual void Unk7F0D9E90(TINT a_iUnk) __asm__("fn_7F0CDC24");
    virtual void Unk7F0C4A4C() __asm__("Unk7F0C4A4C__11ACharEntity");
    virtual void Unk7F0C3DF0() __asm__("fn_7F0C3DF0");
    virtual void Unk7F0C3E38() __asm__("fn_7F0C3E38");
    virtual void UnkPure50() = 0;
    virtual void Unk7F0C4A5C() __asm__("Unk7F0C4A5C__11ACharEntity");
    virtual void Unk7F0C431C() __asm__("fn_7F0C431C");
    virtual void Unk7F0CD290() __asm__("fn_7F0CD290");
    virtual void UnkPure54() = 0;
    virtual void UnkPure55() = 0;
    virtual void Unk7F0C2F78() __asm__("fn_7F0C2F78");
    virtual void Unk7F0C3440() __asm__("fn_7F0C3440");
    virtual void Unk7F0CE280() __asm__("fn_7F0CE280");
    virtual void Unk7F0C3174() __asm__("fn_7F0C3174");
    virtual void Unk7F0D9F10() __asm__("fn_7F0CDD24");
    virtual void Unk7F0CE6C0() __asm__("fn_7F0CE6C0");
    virtual void Unk7F0C3F20() __asm__("fn_7F0C3F20");
    virtual void Unk7F0C3F50() __asm__("fn_7F0C3F50");
    virtual void Unk7F0CD31C() __asm__("fn_7F0CD31C");
    virtual void Unk7F0C4A88() __asm__("Unk7F0C4A88__11ACharEntity");
    virtual void Unk7F0C4A94() __asm__("Unk7F0C4A94__11ACharEntity");
    virtual void Unk7F0CE4F0() __asm__("fn_7F0CE4F0");
    virtual void Unk7F0CE514() __asm__("fn_7F0CE514");
    virtual void Unk7F0CE5BC() __asm__("fn_7F0CE5BC");
    virtual void Unk7F0CE5E0() __asm__("fn_7F0CE5E0");
    virtual void Unk7F0CE63C() __asm__("fn_7F0CE63C");
    virtual void Unk7F0CF0CC() __asm__("Unk7F0CF0CC__6AEnemy");
    virtual void Unk7F0C4ABC() __asm__("Unk7F0C4ABC__11ACharEntity");
    virtual void Unk7F0C4AC0() __asm__("Unk7F0C4AC0__11ACharEntity");
    virtual void Unk7F0C3380() __asm__("fn_7F0C3380");
    virtual void Unk7F0C33BC() __asm__("fn_7F0C33BC");
    virtual void Unk7F0C4AC8() __asm__("Unk7F0C4AC8__11ACharEntity");
    virtual void Unk7F0C4ACC() __asm__("Unk7F0C4ACC__11ACharEntity");
    virtual void Unk7F0CE758() __asm__("fn_7F0CE758");
    virtual void Unk7F0CE7B0() __asm__("fn_7F0CE7B0");
    virtual void UnkPure81() = 0;
    virtual void Unk7F0D9D4C(void *a_pUnk1, TBOOL a_bUnk2) __asm__("fn_7F0CC864");
    virtual TBOOL Unk7F0D9E54() __asm__("Unk7F0CF07C__6AEnemy");
    virtual void Unk7F0CE208() __asm__("fn_7F0CE208");
    virtual void Unk7F0CF094() __asm__("Unk7F0CF094__6AEnemy");
    virtual void Unk7F0CF098() __asm__("Unk7F0CF098__6AEnemy");
    virtual void Unk7F0CF0A0() __asm__("Unk7F0CF0A0__6AEnemy");
    virtual void Unk7F0CED44() __asm__("Unk7F0CED44__6AEnemy");
    virtual void Unk7F0CE184() __asm__("fn_7F0CE184");
    virtual void Unk7F0CF0AC() __asm__("fn_7F0CF0AC");
    virtual void Unk7F0CF0BC() __asm__("Unk7F0CF0BC__6AEnemy");
    virtual void Unk7F0CF0C4() __asm__("Unk7F0CF0C4__6AEnemy");
    virtual void Unk7F0CCE74() __asm__("Unk7F0CCE74__6AEnemy");
    virtual void Unk7F0CCC30() __asm__("fn_7F0CCC30");
    virtual void Unk7F0CCC80() __asm__("fn_7F0CCC80");
    virtual void Unk7F0CE580() __asm__("fn_7F0CE580");
    virtual void Unk7F0CE5A4() __asm__("fn_7F0CE5A4");
    virtual void Unk7F0CF0D4() __asm__("Unk7F0CF0D4__6AEnemy");
    virtual void Unk7F0CF0D8() __asm__("Unk7F0CF0D8__6AEnemy");
    virtual void Unk7F0DA24C() __asm__("Unk7F0CF0E0__6AEnemy");
    virtual TBOOL Unk7F0DA270() __asm__("Unk7F0CF0E4__6AEnemy");
    virtual void Unk7F0CF0EC() __asm__("Unk7F0CF0EC__6AEnemy");
    virtual void Unk7F0CF0F0() __asm__("Unk7F0CF0F0__6AEnemy");
    virtual void Unk7F0CF0F8() __asm__("Unk7F0CF0F8__6AEnemy");
    virtual void Unk7F0CEB54() __asm__("fn_7F0CEB54");
    virtual void Unk7F0CEB78() __asm__("fn_7F0CEB78");
    virtual void Unk7F0CD4FC() __asm__("fn_7F0CD4FC");
    virtual void Unk7F0CF0FC() __asm__("Unk7F0CF0FC__6AEnemy");
    virtual void Unk7F0CF108() __asm__("Unk7F0CF108__6AEnemy");
    virtual void Unk7F0CF114() __asm__("Unk7F0CF114__6AEnemy");
    virtual void Unk7F0CF120() __asm__("Unk7F0CF120__6AEnemy");
    virtual void Unk7F0CF12C() __asm__("Unk7F0CF12C__6AEnemy");
    virtual void Unk7F0CF134() __asm__("Unk7F0CF134__6AEnemy");
    virtual void Unk7F0CED34() __asm__("Unk7F0CED34__6AEnemy");
    virtual void Unk7F0CE474(TFLOAT a_fUnk) __asm__("fn_7F0CE474");
    virtual void Unk7F0CEC04() __asm__("fn_7F0CEC04");
    virtual void Unk7F0CF138() __asm__("Unk7F0CF138__6AEnemy");
    virtual void Unk7F0CF140() __asm__("Unk7F0CF140__6AEnemy");

    void SetState(TINT a_iState) __asm__("fn_7F0C2090");
    TBOOL Unk7F0C21CC() __asm__("fn_7F0C21CC");

    TUINT8 m_aUnk04[8];               // 0x04..0x0B
    TINT16 m_iState;                  // 0x0C
    TUINT8 m_aUnk0E[0x60 - 0x0E];     // 0x0E..0x5F
    TUINT32 m_uiUnk60;                // 0x60
    TUINT8 m_aUnk64[0x6C - 0x64];     // 0x64..0x6B
    TFLOAT m_fUnk6C;                  // 0x6C
    TUINT8 m_aUnk70[0x150 - 0x70];    // 0x70..0x14F
    TINT m_iUnk150;                   // 0x150
    TUINT8 m_aUnk154[0x158 - 0x154];  // 0x154..0x157
    TUnk158 *m_pUnk158;               // 0x158
    TUINT8 m_aUnk15C[0x170 - 0x15C];  // 0x15C..0x16F
    TUINT32 m_uiUnk170;               // 0x170
    TUINT8 m_aUnk174[0x1F0 - 0x174];  // 0x174..0x1EF
};

class ASandGrunt : public AEnemy {
    TDECLARE_CLASS();

public:
    ASandGrunt();
    virtual ~ASandGrunt();

    virtual void Unk7F0D9E14(TFLOAT a_fDeltaTime) __asm__("fn_7F0D9E14");
    virtual void Unk7F0DA12C(TINT a_iUnk);
    virtual void Unk7F0D9F88(TINT a_iUnk);
    virtual void Unk7F0D9E90(TINT a_iUnk) __asm__("fn_7F0D9E90");
    virtual void Unk7F0D9F10() __asm__("fn_7F0D9F10");
    virtual void Unk7F0D9D4C(void *a_pUnk1, TBOOL a_bUnk2);
    virtual TBOOL Unk7F0D9E54() __asm__("fn_7F0D9E54");
    virtual void Unk7F0DA24C();
    virtual TBOOL Unk7F0DA270();

    virtual void Unk7F0DA350();
    virtual TBOOL Unk7F0DA374();
    virtual void Unk7F0DA73C();
    virtual TBOOL Unk7F0DA7F8();

    TBOOL Unk7F0DA534();
    TBOOL Unk7F0DA53C(const TVector4 &a_rVec);

    TFLOAT m_fUnk1F0;                // 0x1F0
    TINT m_iUnk1F4;                  // 0x1F4
    TUINT8 m_aUnk1F8[0x200 - 0x1F8]; // 0x1F8..0x1FF
    TVector4 m_vUnk200;              // 0x200
    TINT m_iUnk210;                  // 0x210
    TFLOAT m_fUnk214;                // 0x214
    TUINT8 m_aUnk218[0x220 - 0x218]; // 0x218..0x21F
};

TDEFINE_CLASS_NORUNTIME(ASandGrunt, AEnemy, 0x10000, 1);

ASandGrunt::ASandGrunt() {
    m_iUnk1F4 = 0;
    m_fUnk1F0 = 0.0f;
    m_vUnk200 = lbl_800CFFF0;
    m_iUnk210 = 1;
    m_fUnk214 = 0.0f;
    m_uiUnk170 |= 4;
}

ASandGrunt::~ASandGrunt() {}








void ASandGrunt::Unk7F0DA24C() {
    SetState(0x14);
}


void ASandGrunt::Unk7F0DA350() {
    SetState(0x16);
}


TBOOL ASandGrunt::Unk7F0DA534() {
    return TFALSE;
}


void ASandGrunt::Unk7F0DA73C() {
    SetState(0x13);
}

TBOOL ASandGrunt::Unk7F0DA7F8() {
    return TFALSE;
}

void ASandGrunt::Unk7F0D9D4C(void *a_pUnk1, TBOOL a_bUnk2) {
    AEnemy::Unk7F0D9D4C(a_pUnk1, TFALSE);
    m_fUnk214 = 0.0f;
    if (a_pUnk1) {
        if (a_bUnk2) {
            m_iUnk1F4 = 1;
            Unk7F0C49F0()->Unk6(0x1f);
        } else {
            Unk7F0C49F0()->Unk6(0x19);
        }
    }
}

TBOOL ASandGrunt::Unk7F0DA270() {
    if (Unk7F0C21CC() != 0)
        return TTRUE;
    TINT iState = m_iState;
    TFLOAT fUnk;
    if (!(Unk7F162694(Unk7F0CC400(), iState) <= 0.0f))
        fUnk = Unk7F162694(Unk7F0CC400(), iState);
    else
        fUnk = Unk7F162534(Unk7F0CC3F8(), iState);
    Unk7F0CE474(m_fUnk6C / fUnk);
    return TFALSE;
}

void ASandGrunt::Unk7F0DA12C(TINT a_iUnk) {
    switch (a_iUnk) {
    case 0x16:
        Unk7F0CE474(0.0f);
        Unk7F0C1170(Unk7F0C4848(), lbl_800CFFF0);
        break;
    case 0x14:
    case 0x15:
        Unk7F0CE474(1.0f);
        m_vUnk200 = lbl_800CFFF0;
        Unk7F0C1170(Unk7F0C4848(), lbl_800CFFF0);
        break;
    default:
        AEnemy::Unk7F0DA12C(a_iUnk);
        return;
    }
    Unk7F0C4848()->m_uiUnk3F4 |= 0x40;
}

void ASandGrunt::Unk7F0D9F88(TINT a_iUnk) {
    switch (a_iUnk) {
    case 0x13:
        Unk7F0CCBB0(TFALSE);
        m_pUnk158->m_iUnk8C = 0;
        break;
    case 0x14:
        Unk7F0CCBB0(TTRUE);
        Unk7F0CE474(0.0f);
        m_pUnk158->m_iUnk8C = -0xb1;
        break;
    case 0x16:
        Unk7F0CE474(1.0f);
        Unk7F0C1170(Unk7F0C4848(), lbl_800CFFF0);
        break;
    case 0x15:
        Unk7F0CE474(0.0f);
        Unk7F0C1170(Unk7F0C4848(), lbl_800CFFF0);
        if (Unk7F172428(m_vUnk200, lbl_800CFFF0) != TTRUE)
            Unk7F0C4280(m_vUnk200);
        m_fUnk214 = 3.0f;
        break;
    default:
        AEnemy::Unk7F0D9F88(a_iUnk);
        break;
    }
}

TBOOL ASandGrunt::Unk7F0DA374() {
    TBOOL bResult = TFALSE;
    switch (m_iState) {
    case 0x16:
        if (Unk7F0C21CC() != TFALSE)
            SetState(0x15);
        {
            TINT iState = m_iState;
            TFLOAT fUnk;
            if (!(Unk7F162694(Unk7F0CC400(), iState) <= 0.0f))
                fUnk = Unk7F162694(Unk7F0CC400(), iState);
            else
                fUnk = Unk7F162534(Unk7F0CC3F8(), iState);
            Unk7F0CE474(1.0f - m_fUnk6C / fUnk);
        }
        break;
    case 0x15:
        bResult = Unk7F0C21CC();
        if (bResult != TFALSE)
            break;
        {
            TFLOAT fUnk;
            if (!(Unk7F162694(Unk7F0CC400(), m_iState) <= 0.0f))
                fUnk = Unk7F162694(Unk7F0CC400(), m_iState);
            else
                fUnk = Unk7F162534(Unk7F0CC3F8(), m_iState);
            Unk7F0CE474(m_fUnk6C / fUnk);
        }
        break;
    default:
        bResult = TTRUE;
        break;
    }
    return bResult;
}

TBOOL ASandGrunt::Unk7F0DA53C(const TVector4 &a_rVec) {
    lbl_80135560->m_uiUnk320 = 0;
    TVector4 vVec = a_rVec;
    TFLOAT fUnk = Unk7F0C4A08()->m_vUnk20.y;
    vVec.y -= fUnk * 2.0f;
    if (Unk7F0C49F8()->Unk13(vVec, Unk7F0C4A08(), fUnk * 4.0f, 0) == TFALSE)
        return TFALSE;
    TVector4 vVec2 = vVec;
    vVec2.y -= fUnk;
    TFLOAT fUnk2 = 0.1f;
    TVector4 vResult;
    TFLOAT fOut;
    if (Unk7F07C420(lbl_80135258, &vVec2, &Unk7F0C4A08()->m_vUnk20, lbl_800D0010, 0.0f,
                    &fUnk2, &vResult, &fOut, Unk7F0C4A08(), 0, 2, m_uiUnk60, 0x27) != 0)
        return TFALSE;
    m_vUnk200 = vVec;
    return TTRUE;
}
