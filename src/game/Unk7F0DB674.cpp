// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASandGruntMissile: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TRandom.h"
#include "toshi/TSingleton.h"
#include "toshi/TVector4.h"

class TUnkObj;
class ASandGruntMissile;

class ARandom : public TObject, public TSingleton<ARandom> {
public:
    TRandom m_oRandom;
};

extern ARandom *lbl_801350B8;

class TAnimation {
public:
    TINT GetNode(const TCHAR *a_pName) __asm__("fn_7F0269B4");
};

class TModelInstance {
public:
    TUINT8 m_aUnk00[0xC];
    TAnimation *m_pAnimation;
};

class TUnkObj {
public:
    void Unk7F0D2400(TINT a_iUnk1, TFLOAT a_fUnk2, TINT a_iUnk3) __asm__("fn_7F0D2400");
};

class TUnk7F0DB674Target {
public:
    void Unk7F158C30() __asm__("fn_7F158C30");
};

struct TUnk7F0DB674Data {
    TUINT8 m_aUnk00[4];
    TUINT32 m_u04;
    TUINT32 m_u08;
    TVector4 *m_pVec0C;
    TFLOAT m_f10;
    TFLOAT m_f14;
    TFLOAT m_f18;
    TFLOAT m_f1C;
    TUINT32 m_u20;
    TFLOAT m_f24;
    TFLOAT m_f28;
    TFLOAT m_f2C;
    TFLOAT m_f30;
    TUINT8 m_aUnk34[8];
    TFLOAT m_f3C;
    TINT m_i40;
    TINT m_i44;
    TFLOAT m_f48;
    TINT m_i4C;
    TFLOAT m_f50;
    TFLOAT m_f54;
    TFLOAT m_f58;
    TFLOAT m_f5C;
    TFLOAT m_f60;
    TFLOAT m_f64;
    TINT m_i68;
    TINT m_i6C;
    TINT m_i70;
    TUINT8 m_aUnk74[0x80 - 0x74];
    TFLOAT m_f80;
    TFLOAT m_f84;
    TFLOAT m_f88;
    TFLOAT m_f8C;
    TFLOAT m_f90;
    TFLOAT m_f94;
};

struct TUnk7F0DB674Holder {
    TUINT8 m_aUnk00[0x14];
    TUnk7F0DB674Data *m_p14;
};

struct TUnk7F0DB674Flags {
    TUINT32 m_uiFlags;
};

struct TUnk7F0DB674Owner {
    TUINT8 m_aUnk00[0x78];
    TUnk7F0DB674Holder *m_pUnk78;
};

class AEnemy : public TObject {
    TDECLARE_CLASS();

public:
    AEnemy() __asm__("fn_7F0CC5E8");
    virtual ~AEnemy();

    virtual void Unk7F0D9E14(TFLOAT a_fDeltaTime) __asm__("fn_7F0CCA5C");
    virtual void Unk7F0CCCF0(TINT a_iState) __asm__("fn_7F0CCCF0");
    virtual void Unk7F0E7D74() __asm__("fn_7F0CC740");
    virtual void Unk7F0CC7CC() __asm__("Unk7F0CC7CC__6AEnemy");
    virtual void Unk7F0C2130() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0E7DCC() __asm__("fn_7F0CC7D0");
    virtual void Unk7F0C23A4() __asm__("fn_7F0C23A4");
    virtual void Unk7F0C27FC() __asm__("fn_7F0C27FC");
    virtual void Unk7F0CCBB0(TBOOL a_bUnk) __asm__("fn_7F0CCBB0");
    virtual void Unk7F0C4280(const TVector4 &a_rVec) __asm__("fn_7F0C4280");
    virtual void Unk7F0C2870() __asm__("fn_7F0C2870");
    virtual void Unk7F0C289C() __asm__("fn_7F0C289C");
    virtual TModelInstance *Unk7F0CC3F0() __asm__("fn_7F0CC3F0");
    virtual void *Unk7F0CC3F8() __asm__("fn_7F0CC3F8");
    virtual void Unk7F0C4A00() __asm__("Unk7F0C4A00__11ACharEntity");
    virtual void *Unk7F0CC400() __asm__("fn_7F0CC400");
    virtual void Unk7F0CDE50() __asm__("fn_7F0CDE50");
    virtual void Unk7F0C457C() __asm__("fn_7F0C457C");
    virtual void Unk7F0C296C() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk7F0CC1B8() __asm__("fn_7F0CC1B8");
    virtual TUnk7F0DB674Target *Unk7F0C4A08() __asm__("Unk7F0C4A08__11ACharEntity");
    virtual void Unk7F0C4A10() __asm__("Unk7F0C4A10__11ACharEntity");
    virtual void Unk7F0CE2BC() __asm__("fn_7F0CE2BC");
    virtual void Unk7F0CED54(TVector4 a_v) __asm__("fn_7F0CED54");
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
    virtual TINT Unk7F0E7F20() __asm__("fn_7F0DB674");
    virtual TUnkObj *Unk7F0C49F0() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual TUnkObj *Unk7F0C49F8() __asm__("Unk7F0C49F8__11ACharEntity");
    virtual void *Unk7F0C4848() __asm__("Unk7F0C4848__11ACharEntity");
    virtual TFLOAT Unk7F0E7F60() __asm__("Unk7F0C4A1C__11ACharEntity");
    virtual TFLOAT Unk7F0E7F40() __asm__("Unk7F0C4A28__11ACharEntity");
    virtual TFLOAT Unk7F0E7F50() __asm__("Unk7F0C4A34__11ACharEntity");
    virtual void Unk7F0CED24() __asm__("Unk7F0CED24__6AEnemy");
    virtual void Unk7F0D9E90(TINT a_iUnk) __asm__("fn_7F0CDC24");
    virtual void Unk7F0C4A4C() __asm__("Unk7F0C4A4C__11ACharEntity");
    virtual void Unk7F0C3DF0() __asm__("fn_7F0C3DF0");
    virtual void Unk7F0C3E38() __asm__("fn_7F0C3E38");
    virtual TINT Unk7F0E7F30() __asm__("fn_7F0DB674");
    virtual void Unk7F0C4A5C() __asm__("Unk7F0C4A5C__11ACharEntity");
    virtual void Unk7F0C431C() __asm__("fn_7F0C431C");
    virtual void Unk7F0CD290() __asm__("fn_7F0CD290");
    virtual void Unk7F0E7E48() __asm__("fn_7F0DB674");
    virtual void Unk7F0E7E90() __asm__("fn_7F0DB674");
    virtual void Unk7F0C2F78() __asm__("fn_7F0C2F78");
    virtual void Unk7F0C3440() __asm__("fn_7F0C3440");
    virtual void Unk7F0CE280() __asm__("fn_7F0CE280");
    virtual void Unk7F0C3174() __asm__("fn_7F0C3174");
    virtual void Unk7F0D9F10() __asm__("fn_7F0CDD24");
    virtual void Unk7F0CE6C0() __asm__("fn_7F0CE6C0");
    virtual void Unk7F0C3F20() __asm__("fn_7F0C3F20");
    virtual void Unk7F0C3F50() __asm__("fn_7F0C3F50");
    virtual void Unk7F0CD31C() __asm__("fn_7F0CD31C");
    virtual TFLOAT Unk7F0E7F90() __asm__("Unk7F0C4A88__11ACharEntity");
    virtual void Unk7F0C4A94() __asm__("Unk7F0C4A94__11ACharEntity");
    virtual void Unk7F0CE4F0() __asm__("fn_7F0CE4F0");
    virtual TBOOL Unk7F0CE514(TFLOAT a_fDelta) __asm__("fn_7F0CE514");
    virtual void Unk7F0CE5BC() __asm__("fn_7F0CE5BC");
    virtual void Unk7F0CE5E0() __asm__("fn_7F0CE5E0");
    virtual void Unk7F0CE63C() __asm__("fn_7F0CE63C");
    virtual void Unk7F0CF0CC() __asm__("Unk7F0CF0CC__6AEnemy");
    virtual void Unk7F0C4ABC() __asm__("Unk7F0C4ABC__11ACharEntity");
    virtual TBOOL Unk7F0C4AC0() __asm__("Unk7F0C4AC0__11ACharEntity");
    virtual void Unk7F0C3380() __asm__("fn_7F0C3380");
    virtual void Unk7F0C33BC() __asm__("fn_7F0C33BC");
    virtual void Unk7F0C4AC8() __asm__("Unk7F0C4AC8__11ACharEntity");
    virtual void Unk7F0C4ACC() __asm__("Unk7F0C4ACC__11ACharEntity");
    virtual void Unk7F0CE758() __asm__("fn_7F0CE758");
    virtual void Unk7F0CE7B0() __asm__("fn_7F0CE7B0");
    virtual TINT Unk7F0E8084() __asm__("fn_7F0DB674");
    virtual void Unk7F0D9D4C(void *a_pUnk1, TBOOL a_bUnk2) __asm__("fn_7F0CC864");
    virtual TBOOL Unk7F0D9E54() __asm__("Unk7F0CF07C__6AEnemy");
    virtual void Unk7F0CE208(void *a_pMsg) __asm__("fn_7F0CE208");
    virtual void Unk7F0CF094() __asm__("Unk7F0CF094__6AEnemy");
    virtual TINT Unk7F0E7F70() __asm__("Unk7F0CF098__6AEnemy");
    virtual TFLOAT Unk7F0E7FA8() __asm__("Unk7F0CF0A0__6AEnemy");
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
    virtual TFLOAT Unk7F0E7F80() __asm__("Unk7F0CED34__6AEnemy");
    virtual void Unk7F0CE474(TFLOAT a_fUnk) __asm__("fn_7F0CE474");
    virtual void Unk7F0CEC04() __asm__("fn_7F0CEC04");
    virtual void Unk7F0CF138() __asm__("Unk7F0CF138__6AEnemy");
    virtual void Unk7F0CF140() __asm__("Unk7F0CF140__6AEnemy");

    void SetState(TINT a_iState) __asm__("fn_7F0C2090");
    TBOOL Unk7F0C21CC() __asm__("fn_7F0C21CC");

    TUINT8 m_aUnk04[8];
    TINT16 m_iState;
    TUINT8 m_aUnk0E[0x60 - 0x0E];
    TUINT32 m_uiUnk60;
    TUINT8 m_aUnk64[0x6C - 0x64];
    TFLOAT m_fUnk6C;
    TUnk7F0DB674Flags *m_pUnk70;
    TUINT8 m_aUnk74[0x78 - 0x74];
    TUnk7F0DB674Holder *m_pUnk78;
    TUINT8 m_aUnk7C[0x174 - 0x7C];
    TFLOAT m_fUnk174;
    TUINT8 m_aUnk178[0x1F0 - 0x178];
};

class ASandGrunt : public AEnemy {
public:
    virtual ~ASandGrunt();
    static TClass ms_oClass;

    TFLOAT m_fUnk1F0;
    TINT m_iUnk1F4;
    TUINT8 m_aUnk1F8[0x200 - 0x1F8];
    TVector4 m_vUnk200;
    TINT m_iUnk210;
    TFLOAT m_fUnk214;
    TUINT8 m_aUnk218[0x220 - 0x218];
};

class ASandGruntMissile : public ASandGrunt {
    TDECLARE_CLASS();

public:
    virtual ~ASandGruntMissile();

    ASandGruntMissile() __asm__("fn_7F0DBAA0");

    virtual void Unk7F0E7D74();
    virtual void Unk7F0E7DCC();
    virtual void Unk7F0CCCF0(TINT a_iState);
    virtual void Unk7F0CE208(void *a_pMsg);
    virtual TBOOL Unk7F0CE514(TFLOAT a_fDelta);
    virtual TBOOL Unk7F0C4AC0();
    TBOOL Unk7F0DC220();

    void Unk7F0DC0D0();
    void Unk7F0DC1FC();
    TFLOAT Unk7F0DC5F4();
    void SetState(TINT a_iState) __asm__("fn_7F0C2090");

    TUINT32 Unk7F0DC56C();
    TUINT32 Unk7F0DC57C();
    TFLOAT Unk7F0DC58C();
    TFLOAT Unk7F0DC59C();
    TFLOAT Unk7F0DC5AC();
    TUINT32 Unk7F0DC5BC();
    TFLOAT Unk7F0DC5CC();
    TFLOAT Unk7F0DC5DC();
    TBOOL Unk7F0DC5EC();
    TBOOL Unk7F0DC6A0();

    TINT m_iUnk220;
    TUnk7F0DB674Target *m_pUnk224;
    TUINT8 m_aUnk228[0x230 - 0x228];
};

TClass *ASandGruntMissile::GetClass() const { return &ms_oClass; }
TObject *ASandGruntMissile::CreateTObject() { return (TObject *)new ASandGruntMissile(); }
TObject *ASandGruntMissile::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASandGruntMissile(); }
void ASandGruntMissile::InitialiseClass() {}
void ASandGruntMissile::DeinitialiseClass() {}
TClass ASandGruntMissile::ms_oClass("ASandGruntMissile", &ASandGrunt::ms_oClass, ASandGruntMissile::CreateTObject, ASandGruntMissile::CreateTObjectInPlace,
                       ASandGruntMissile::InitialiseClass, ASandGruntMissile::DeinitialiseClass, 0x10000,
                       sizeof(ASandGruntMissile), 16);

ASandGruntMissile::~ASandGruntMissile() {}

void ASandGruntMissile::Unk7F0E7D74()
{
    AEnemy::Unk7F0E7D74();
    m_iUnk220 = Unk7F0CC3F0()->m_pAnimation->GetNode("Locator_Ball");
}

void ASandGruntMissile::Unk7F0E7DCC()
{
    Unk7F0CED54(*m_pUnk78->m_p14->m_pVec0C);
    AEnemy::Unk7F0E7DCC();
}

void ASandGruntMissile::Unk7F0CCCF0(TINT a_iState)
{
    if (((m_pUnk70->m_uiFlags & 0xE00) != a_iState) && a_iState == 0x200 && m_pUnk224 != TNULL) {
        m_pUnk224->Unk7F158C30();
        m_pUnk224 = TNULL;
    }
    AEnemy::Unk7F0CCCF0(a_iState);
}

void ASandGruntMissile::Unk7F0CE208(void *a_pMsg)
{
    if (m_pUnk224 != TNULL) {
        m_pUnk224->Unk7F158C30();
        m_pUnk224 = TNULL;
    }
    AEnemy::Unk7F0CE208(a_pMsg);
}

TBOOL ASandGruntMissile::Unk7F0CE514(TFLOAT a_fDelta)
{
    if (m_iState == 0) {
        m_fUnk174 -= a_fDelta;
        if (!(m_fUnk174 > 0.0f)) {
            if (m_pUnk224 != TNULL) {
                TINT iState;
                if (lbl_801350B8->m_oRandom.GetInt(1) == 0)
                    iState = 1;
                else
                    iState = 0x1b;
                SetState(iState);
            }
        }
    } else if (Unk7F0C21CC()) {
        m_fUnk174 = 0.2f;
        SetState(0);
    }
    return TFALSE;
}

TBOOL ASandGruntMissile::Unk7F0C4AC0()
{
    if (m_pUnk224 == TNULL)
        return TTRUE;
    TBOOL bResult = TFALSE;
    switch (m_iState) {
    case 0x17:
        Unk7F0C49F8()->Unk7F0D2400(0, 0.5f, 0);
        if (Unk7F0C21CC() != 0)
            SetState(m_iState + 1);
        break;
    case 0x18:
        bResult = Unk7F0C21CC();
        break;
    default:
        bResult = TTRUE;
        break;
    }
    return bResult;
}

TBOOL ASandGruntMissile::Unk7F0DC220()
{
    TBOOL bResult = TFALSE;
    switch (m_iState) {
    case 0x19:
        if (Unk7F0C21CC() != 0)
            SetState(m_iState + 1);
        break;
    case 0x1a:
        bResult = Unk7F0C21CC();
        break;
    default:
        bResult = TTRUE;
        break;
    }
    return bResult;
}

void ASandGruntMissile::Unk7F0DC0D0()
{
    SetState(0x17);
}

void ASandGruntMissile::Unk7F0DC1FC()
{
    SetState(0x19);
}

TFLOAT ASandGruntMissile::Unk7F0DC5F4()
{
    return m_pUnk78->m_p14->m_f3C * m_pUnk78->m_p14->m_f3C;
}

TUINT32 ASandGruntMissile::Unk7F0DC56C() { return m_pUnk78->m_p14->m_u04; }
TUINT32 ASandGruntMissile::Unk7F0DC57C() { return m_pUnk78->m_p14->m_u08; }
TFLOAT ASandGruntMissile::Unk7F0DC58C() { return m_pUnk78->m_p14->m_f14; }
TFLOAT ASandGruntMissile::Unk7F0DC59C() { return m_pUnk78->m_p14->m_f18; }
TFLOAT ASandGruntMissile::Unk7F0DC5AC() { return m_pUnk78->m_p14->m_f10; }
TUINT32 ASandGruntMissile::Unk7F0DC5BC() { return m_pUnk78->m_p14->m_u20; }
TFLOAT ASandGruntMissile::Unk7F0DC5CC() { return m_pUnk78->m_p14->m_f48; }
TFLOAT ASandGruntMissile::Unk7F0DC5DC() { return m_pUnk78->m_p14->m_f1C; }
TBOOL ASandGruntMissile::Unk7F0DC5EC() { return 0; }
TBOOL ASandGruntMissile::Unk7F0DC6A0() { return 1; }

struct TUnk7F0DB674Root {
    TUnk7F0DB674Owner *m_pOwner;
    TINT m_iUnk04;
};

class TUnk7F0DB674 : public TUnk7F0DB674Root {
public:
    TUINT8 m_aUnk0C[0x24 - 0x08];
    TINT m_iUnk24;

    virtual TINT Unk7F0DB6E0();
    virtual TINT Unk7F0DB6F4();
    virtual TINT Unk7F0DB708();
    virtual TINT Unk7F0DB71C();
    virtual TINT Unk7F0DB730();
    virtual TFLOAT Unk7F0DB85C();
    virtual TFLOAT Unk7F0DB870();
    virtual TFLOAT Unk7F0DB884();
    virtual TINT Unk7F0DB898();

    TBOOL Unk7F15F8C4(TFLOAT *a_pOut0, TFLOAT *a_pOut1) __asm__("fn_7F15F8C4");
    TBOOL Unk7F15F8DC(TFLOAT *a_pOut0, TFLOAT *a_pOut1) __asm__("fn_7F15F8DC");
    TBOOL Unk7F0DB744(TFLOAT *a_pOut0, TFLOAT *a_pOut1, TINT a_iIndex);
    TBOOL Unk7F0DB7B0(TFLOAT *a_pOut0, TFLOAT *a_pOut1, TINT a_iIndex);
    void Unk7F0DB8AC(TFLOAT *a_p0, TFLOAT *a_p1, TFLOAT *a_p2, TFLOAT *a_p3, TFLOAT *a_p4, TFLOAT *a_p5);
};

TBOOL TUnk7F0DB674::Unk7F0DB744(TFLOAT *a_pOut0, TFLOAT *a_pOut1, TINT a_iIndex)
{
    if (a_iIndex == -1)
        a_iIndex = m_iUnk24;
    if (a_iIndex == 0) {
        *a_pOut0 = m_pOwner->m_pUnk78->m_p14->m_f80;
        *a_pOut1 = m_pOwner->m_pUnk78->m_p14->m_f84;
        return 1;
    }
    return Unk7F15F8C4(a_pOut0, a_pOut1);
}

TBOOL TUnk7F0DB674::Unk7F0DB7B0(TFLOAT *a_pOut0, TFLOAT *a_pOut1, TINT a_iIndex)
{
    if (a_iIndex == -1)
        a_iIndex = m_iUnk24;
    if (a_iIndex == 0) {
        *a_pOut0 = m_pOwner->m_pUnk78->m_p14->m_f88;
        *a_pOut1 = m_pOwner->m_pUnk78->m_p14->m_f8C;
        return 1;
    }
    return Unk7F15F8DC(a_pOut0, a_pOut1);
}

void TUnk7F0DB674::Unk7F0DB8AC(TFLOAT *a_p0, TFLOAT *a_p1, TFLOAT *a_p2, TFLOAT *a_p3, TFLOAT *a_p4, TFLOAT *a_p5)
{
    *a_p0 = m_pOwner->m_pUnk78->m_p14->m_f50;
    *a_p1 = m_pOwner->m_pUnk78->m_p14->m_f60;
    *a_p2 = m_pOwner->m_pUnk78->m_p14->m_f54;
    *a_p3 = m_pOwner->m_pUnk78->m_p14->m_f64;
    *a_p4 = m_pOwner->m_pUnk78->m_p14->m_f58;
    *a_p5 = m_pOwner->m_pUnk78->m_p14->m_f5C;
}

TINT TUnk7F0DB674::Unk7F0DB6E0() { return m_pOwner->m_pUnk78->m_p14->m_i68; }
TINT TUnk7F0DB674::Unk7F0DB6F4() { return m_pOwner->m_pUnk78->m_p14->m_i6C; }
TINT TUnk7F0DB674::Unk7F0DB708() { return m_pOwner->m_pUnk78->m_p14->m_i70; }
TINT TUnk7F0DB674::Unk7F0DB71C() { return m_pOwner->m_pUnk78->m_p14->m_i40; }
TINT TUnk7F0DB674::Unk7F0DB730() { return m_pOwner->m_pUnk78->m_p14->m_i44; }
TFLOAT TUnk7F0DB674::Unk7F0DB85C() { return m_pOwner->m_pUnk78->m_p14->m_f24; }
TFLOAT TUnk7F0DB674::Unk7F0DB870() { return m_pOwner->m_pUnk78->m_p14->m_f28; }
TFLOAT TUnk7F0DB674::Unk7F0DB884() { return m_pOwner->m_pUnk78->m_p14->m_f2C; }
TINT TUnk7F0DB674::Unk7F0DB898() { return m_pOwner->m_pUnk78->m_p14->m_i4C; }

class TUnk7F0DB938 {
public:
    TUnk7F0DB674Owner *m_pOwner;
    TINT m_iUnk04;

    virtual TFLOAT Unk7F0DB9E8();
};

TFLOAT TUnk7F0DB938::Unk7F0DB9E8() { return m_pOwner->m_pUnk78->m_p14->m_f30; }
