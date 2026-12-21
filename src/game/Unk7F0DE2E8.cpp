// Stub written by tools/gen_class_stubs.py: only the registration of
// class ARockMonster: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

extern TUINT8 lbl_800CD7C0[0x14];
extern TFLOAT lbl_8005B6C0[];
struct TUnk158 {
    TUINT8 m_aUnk00[0x8c];
    TINT m_iUnk8C;
};

struct TUnk3F4 {
    TUINT8 m_aUnk00[0x40];
    TFLOAT m_fUnk40;
};

struct TUnk7F0CFlags {
    TUINT32 m_uFlags;
};

struct TUnk7F1269CMsg {
    TINT m_iType;
    void *m_pData;

    TUnk7F1269CMsg(TINT a_iType, void *a_pData)
        : m_iType(a_iType)
        , m_pData(a_pData)
    {
    }
};

class TUnk7F0DE2E8Inner {
public:
    TUINT8 m_aUnk00[0x4];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TVector4 *m_pVec0C;
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TUINT8 m_aUnk1C[0x4];
    TFLOAT m_fUnk20;
    TFLOAT m_fUnk24;
    TUINT8 m_aUnk28[0x4];
    TFLOAT m_fUnk2C;
    TINT m_iUnk30;
    TUINT8 m_aUnk34[0x78 - 0x34];
    TFLOAT m_fUnk78;
    TUINT8 m_aUnk7C[0xBC - 0x7C];
    TFLOAT m_fUnkBC;
    TFLOAT m_fUnkC0;
    TUINT8 m_aUnkC4[0xC8 - 0xC4];
    TFLOAT m_fUnkC8;
    TUINT8 m_aUnkCC[0xD0 - 0xCC];
    TFLOAT m_fUnkD0;
};

class TUnk7F0DE2E8Outer {
public:
    TUINT8 m_aUnk00[0x14];
    TUnk7F0DE2E8Inner *m_pUnk14;
};

class ARockMonster;
class TUnk7F0DF6CC;
class TUnk7F0DFC54;

class AEnemy : public TObject {
public:
    virtual ~AEnemy();

    virtual void Unk7F0D9E14(TFLOAT a_fDeltaTime) __asm__("fn_7F0CCA5C");
    virtual void Unk7F0CCCF0() __asm__("fn_7F0CCCF0");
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
    virtual void Unk7F0CC3F0() __asm__("fn_7F0CC3F0");
    virtual void Unk7F0CC3F8() __asm__("fn_7F0CC3F8");
    virtual void Unk7F0C4A00() __asm__("Unk7F0C4A00__11ACharEntity");
    virtual void Unk7F0CC400() __asm__("fn_7F0CC400");
    virtual void Unk7F0CDE50() __asm__("fn_7F0CDE50");
    virtual void Unk7F0C457C() __asm__("fn_7F0C457C");
    virtual void Unk7F0C296C() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk7F0CC1B8() __asm__("fn_7F0CC1B8");
    virtual TUnk158 *Unk7F0C4A08() __asm__("Unk7F0C4A08__11ACharEntity");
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
    virtual TINT Unk7F0DF388() = 0;
    virtual void Unk7F0C49F0() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual void Unk7F0C49F8() __asm__("Unk7F0C49F8__11ACharEntity");
    virtual TUnk3F4 *Unk7F0C4848() __asm__("Unk7F0C4848__11ACharEntity");
    virtual void Unk7F0C4A1C() __asm__("Unk7F0C4A1C__11ACharEntity");
    virtual void Unk7F0C4A28() __asm__("Unk7F0C4A28__11ACharEntity");
    virtual TFLOAT Unk7F0C4A34() __asm__("Unk7F0C4A34__11ACharEntity");
    virtual void Unk7F0CED24() __asm__("Unk7F0CED24__6AEnemy");
    virtual void Unk7F0D9E90(TINT a_iUnk) __asm__("fn_7F0CDC24");
    virtual void Unk7F0C4A4C() __asm__("Unk7F0C4A4C__11ACharEntity");
    virtual void Unk7F0C3DF0() __asm__("fn_7F0C3DF0");
    virtual void Unk7F0C3E38() __asm__("fn_7F0C3E38");
    virtual TINT Unk7F0DF398() = 0;
    virtual void Unk7F0C4A5C() __asm__("Unk7F0C4A5C__11ACharEntity");
    virtual void Unk7F0C431C() __asm__("fn_7F0C431C");
    virtual void Unk7F0CD290() __asm__("fn_7F0CD290");
    virtual void Unk7F0DE42C() = 0;
    virtual void Unk7F0DE474() = 0;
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
    virtual TINT Unk7F0DF66C() = 0;
    virtual void Unk7F0D9D4C(void *a_pUnk1, TBOOL a_bUnk2) __asm__("fn_7F0CC864");
    virtual TBOOL Unk7F0D9E54() __asm__("Unk7F0CF07C__6AEnemy");
    virtual void Unk7F0CE208(const TUnk7F1269CMsg &a_rMsg) __asm__("fn_7F0CE208");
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
    virtual void Unk7F0DA270() __asm__("Unk7F0CF0E4__6AEnemy");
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
    virtual TFLOAT Unk7F0CED34() __asm__("Unk7F0CED34__6AEnemy");
    virtual void Unk7F0CE474(TFLOAT a_fUnk) __asm__("fn_7F0CE474");
    virtual void Unk7F0CEC04() __asm__("fn_7F0CEC04");
    virtual void Unk7F0CF138() __asm__("Unk7F0CF138__6AEnemy");
    virtual void Unk7F0CF140() __asm__("Unk7F0CF140__6AEnemy");

    void SetState(TINT a_iState) __asm__("fn_7F0C2090");
    TBOOL Unk7F0C471C() __asm__("fn_7F0C471C");

    TUINT8 m_aUnk04[8];               // 0x04..0x0B
    TINT16 m_iUnk0C;                  // 0x0C
    TUINT8 m_aUnk0E[0x60 - 0x0E];     // 0x0E..0x5F
    TUINT32 m_uiUnk60;                // 0x60
    TUINT8 m_aUnk64[0x6C - 0x64];     // 0x64..0x6B
    TFLOAT m_fUnk6C;                  // 0x6C
    TUnk7F0CFlags *m_pUnk70;          // 0x70
    TUINT8 m_aUnk74[0x78 - 0x74];     // 0x74..0x77
    TUnk7F0DE2E8Outer *m_pUnk78;      // 0x78
    TUINT8 m_aUnk7C[0x150 - 0x7C];    // 0x7C..0x14F
    TINT m_iUnk150;                   // 0x150
    TUINT8 m_aUnk154[0x158 - 0x154];  // 0x154..0x157
    TUINT8 *m_pUnk158;                // 0x158

    static TClass ms_oClass;
};

class TUnk7F0DF6CC {
public:
    TUnk7F0DF6CC(ARockMonster *a_pOwner) __asm__("fn_7F0DF6CC");
    TBOOL Unk7F15FBAC() __asm__("fn_7F15FBAC");

    TUINT8 m_aUnk[0x100];
};

class TUnk7F0DFC54 {
public:
    TUnk7F0DFC54(ARockMonster *a_pOwner) __asm__("fn_7F0DFC54");

    TUINT8 m_aUnk[0x60];
};

class ARockMonster : public AEnemy {
    TDECLARE_CLASS();

public:
    virtual ~ARockMonster() {};

    ARockMonster() __asm__("fn_7F0DE358");
    virtual void Unk7F0DA12C(TINT a_iUnk) __asm__("fn_7F0DE6C4");

    void *Unk7F0DEE04();
    TFLOAT Unk7F0DEF90();
    TINT Unk7F0DF388();
    TINT Unk7F0DF398();
    TFLOAT Unk7F0DF424();
    TFLOAT Unk7F0DF434();
    TFLOAT Unk7F0DF444();
    TFLOAT Unk7F0DF454();
    TINT Unk7F0DF464();
    void Unk7F0DF07C();
    TBOOL Unk7F0DEED0();
    void Unk7F0DE968();
    void Unk7F0DEEAC();
    void Unk7F0DEEF0();
    TFLOAT Unk7F0DF474();
    TFLOAT Unk7F0DF510();
    TFLOAT Unk7F0DF520();
    TFLOAT Unk7F0DF530();
    TFLOAT Unk7F0DF540();
    TINT Unk7F0DF66C();

    TINT Unk7F0DF058();
    void Unk7F0DE934();
    TBOOL Unk7F0DF30C();
    TBOOL Unk7F0DF34C(AEnemy *a_pEntity);
    TFLOAT Unk7F0DF4D4();
    void Unk7F0DE8F4(TINT a_iUnk);
    void Unk7F0DE42C();
    void Unk7F0DE474();
    void Unk7F0DEFA0();
    TFLOAT Unk7F0DF484();
    TBOOL Unk7F0DEF14() __asm__("fn_7F0DEF14");
    void Unk7F0DF3A8();

    TUnk7F0DF6CC *m_pUnk15C;          // 0x15C
    TUnk7F0DFC54 *m_pUnk160;          // 0x160
    TUINT8 m_aUnk164[0x1F0 - 0x164];  // 0x164..0x1EF
    TINT m_iUnk1F0;                   // 0x1F0
    TINT m_iUnk1F4;                   // 0x1F4
    TINT m_iUnk1F8;                   // 0x1F8
    TINT m_iUnk1FC;                   // 0x1FC
    TFLOAT m_fUnk200;                 // 0x200
    TUINT8 m_aUnk204[0x210 - 0x204];  // 0x204..0x20F
};

TClass *ARockMonster::GetClass() const { return &ms_oClass; }
TObject *ARockMonster::CreateTObject() { return (TObject *)new ARockMonster(); }
TObject *ARockMonster::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ARockMonster(); }
void ARockMonster::InitialiseClass() {}
void ARockMonster::DeinitialiseClass() {}
TClass ARockMonster::ms_oClass("ARockMonster", &AEnemy::ms_oClass, ARockMonster::CreateTObject, ARockMonster::CreateTObjectInPlace,
                       ARockMonster::InitialiseClass, ARockMonster::DeinitialiseClass, 0x10000,
                       sizeof(ARockMonster), 16);

void ARockMonster::Unk7F0DA12C(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x21: {
        TUnk3F4 *p = Unk7F0C4848();
        p->m_fUnk40 = Unk7F0C4A34();
        break;
    }
    case 0x18:
    case 0x19:
    case 0x1e:
        m_uiUnk60 = m_iUnk1F4;
        Unk7F0C4A08()->m_iUnk8C = m_iUnk1F8;
        break;
    default:
        AEnemy::Unk7F0DA12C(a_iUnk);
        break;
    }
}

void *ARockMonster::Unk7F0DEE04() { return lbl_800CD7C0; }
TFLOAT ARockMonster::Unk7F0DEF90() { return m_pUnk78->m_pUnk14->m_fUnk2C; }
TINT ARockMonster::Unk7F0DF388() { return m_pUnk78->m_pUnk14->m_iUnk04; }
TINT ARockMonster::Unk7F0DF398() { return m_pUnk78->m_pUnk14->m_iUnk08; }
TFLOAT ARockMonster::Unk7F0DF424() { return m_pUnk78->m_pUnk14->m_fUnk14; }
TFLOAT ARockMonster::Unk7F0DF434() { return m_pUnk78->m_pUnk14->m_fUnk18; }
TFLOAT ARockMonster::Unk7F0DF444() { return m_pUnk78->m_pUnk14->m_fUnk20; }
TFLOAT ARockMonster::Unk7F0DF454() { return m_pUnk78->m_pUnk14->m_fUnk10; }
TINT ARockMonster::Unk7F0DF464() { return m_pUnk78->m_pUnk14->m_iUnk30; }
void ARockMonster::Unk7F0DF07C()
{
    m_iUnk1FC = 0;
    m_fUnk200 = 0.0f;
}
TBOOL ARockMonster::Unk7F0DEED0() { return Unk7F0C471C(); }
void ARockMonster::Unk7F0DE968() { SetState(0x1e); }
void ARockMonster::Unk7F0DEEAC() { SetState(0x20); }
void ARockMonster::Unk7F0DEEF0() { SetState(0x21); }
TFLOAT ARockMonster::Unk7F0DF474() { return m_pUnk78->m_pUnk14->m_fUnk24; }
TFLOAT ARockMonster::Unk7F0DF510() { return m_pUnk78->m_pUnk14->m_fUnkD0; }
TFLOAT ARockMonster::Unk7F0DF520() { return m_pUnk78->m_pUnk14->m_fUnkBC; }
TFLOAT ARockMonster::Unk7F0DF530() { return m_pUnk78->m_pUnk14->m_fUnkC0; }
TFLOAT ARockMonster::Unk7F0DF540() { return m_pUnk78->m_pUnk14->m_fUnkC8; }
TINT ARockMonster::Unk7F0DF66C() { return 6; }

TINT ARockMonster::Unk7F0DF058()
{
    m_fUnk200 = lbl_8005B6C0[0];
    m_iUnk1FC++;
    return 0;
}

void ARockMonster::Unk7F0DE934()
{
    if (m_iUnk150 != 2) {
        AEnemy::Unk7F0D9F10();
    } else {
        Unk7F0DEF14();
    }
}

TBOOL ARockMonster::Unk7F0DF30C()
{
    switch (m_iUnk0C) {
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x1e:
    case 0x20:
    case 0x21:
        return TTRUE;
    default:
        return TFALSE;
    }
}

TBOOL ARockMonster::Unk7F0DF34C(AEnemy *a_pEntity)
{
    TUINT32 uiFlags = a_pEntity->m_pUnk70->m_uFlags;
    if ((uiFlags & 0x20) != 0) {
        return TTRUE;
    }
    if ((uiFlags & 0x10) != 0) {
        return TTRUE;
    }
    if ((uiFlags & 0x08) != 0) {
        return TTRUE;
    }
    return TFALSE;
}

TFLOAT ARockMonster::Unk7F0DF4D4()
{
    switch (m_iUnk0C) {
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x20:
    case 0x21:
    case 0x22:
        return 0.2f;
    default:
        return 0.2f;
    }
}

void ARockMonster::Unk7F0DE8F4(TINT a_iUnk)
{
    AEnemy::Unk7F0D9E90(a_iUnk);
    if (a_iUnk == 2) {
        Unk7F0DEEF0();
    }
}

void ARockMonster::Unk7F0DE42C()
{
    m_pUnk15C = new TUnk7F0DF6CC(this);
}

void ARockMonster::Unk7F0DE474()
{
    m_pUnk160 = new TUnk7F0DFC54(this);
}

void ARockMonster::Unk7F0DEFA0()
{
    TUnk7F1269CMsg msg(0xe, TNULL);
    Unk7F0CE208(msg);
}

TFLOAT ARockMonster::Unk7F0DF484()
{
    if (m_pUnk15C->Unk7F15FBAC()) {
        return 0.0f;
    }
    return m_pUnk78->m_pUnk14->m_fUnk78;
}

void ARockMonster::Unk7F0DF3A8()
{
    Unk7F0CED54(*m_pUnk78->m_pUnk14->m_pVec0C);
    AEnemy::Unk7F0E7DCC();
}
