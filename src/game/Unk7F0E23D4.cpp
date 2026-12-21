// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFuriousFlora: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

extern const TCHAR lbl_8005D070[] __asm__("lbl_8005D070");
extern TFLOAT lbl_8005D084[] __asm__("lbl_8005D084");

class AModelInstance {
public:
    TINT GetNode(const TCHAR *a_szBone) __asm__("fn_7F0269B4");
};

class TUnkModelRef {
public:
    TUINT8 m_aUnk00[0xc];
    AModelInstance *m_pModel;
};

class AGenericProjectile : public TObject {
public:
    virtual ~AGenericProjectile();
    virtual void Unk03(TFLOAT a_fDeltaTime) __asm__("fn_7F15CD84");
    virtual void Unk04() __asm__("fn_7F15CF50");
    virtual void Unk05(TINT a_iUnk) __asm__("fn_7F15D2D4");
    TUINT8 m_aUnk04[0x2dc];
};

class AFuriousFlora;

class TUnk7F0E31D0 {
public:
    TUnk7F0E31D0(AFuriousFlora *a_pOwner) __asm__("__12TUnk7F0E31D0P18TUnk7F0E31D0Entity");
    TUINT8 m_aUnk[0xf0];
};

class TUnk7F0E35B8 {
public:
    TUnk7F0E35B8(AFuriousFlora *a_pOwner) __asm__("__12TUnk7F0E35B8");
    TUINT8 m_aUnk[0x4c];
};

class AEnemy : public TObject {
public:
    AEnemy() __asm__("fn_7F0CC5E8");
    virtual ~AEnemy();
    void BaseUnk7F0CCA5C(TFLOAT a_fDeltaTime) __asm__("fn_7F0CCA5C");
    void BaseUnk7F0CC740() __asm__("fn_7F0CC740");
    void Unk7F0CD290(TINT a_iState) __asm__("fn_7F0CD290");
    void Unk7F0CE4F0() __asm__("fn_7F0CE4F0");
    void SetState(TINT a_iState) __asm__("fn_7F0C2090");
    static TClass ms_oClass;
};

class TUnkFloraProperties {
public:
    TUINT8 m_aUnk00[0x4];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TUINT8 m_aUnk0C[0x4];
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TINT m_iUnk20;
    TUINT8 m_aUnk24[0x18];
    TFLOAT m_fUnk3C;
    TUINT8 m_aUnk40[0x8];
    TFLOAT m_fUnk48;
    TUINT8 m_aUnk4C[0x78];
    TFLOAT m_fUnkC4;
};

class TUnkFloraHolder {
public:
    TUINT8 m_aUnk00[0x14];
    TUnkFloraProperties *m_pProperties;
};

class AFuriousFlora : public AEnemy {
    TDECLARE_CLASS();

public:
    virtual ~AFuriousFlora();

    AFuriousFlora() __asm__("fn_7F0E2444");

    virtual void Unk7F0E2B8C(TFLOAT a_fDeltaTime);
    virtual void UnkSlot5() __asm__("fn_7F0E2AA0");
    virtual void Unk7F0E24CC();
    virtual void UnkSlot7() __asm__("Unk7F0CC7CC__6AEnemy");
    virtual void UnkSlot8() __asm__("Destroy__11ABaseEntity");
    virtual void UnkSlot9() __asm__("fn_7F0E25D4");
    virtual void UnkSlot10() __asm__("fn_7F0C23A4");
    virtual void UnkSlot11() __asm__("fn_7F0C27FC");
    virtual void UnkSlot12() __asm__("fn_7F0CCBB0");
    virtual void UnkSlot13() __asm__("fn_7F0C4280");
    virtual void UnkSlot14() __asm__("fn_7F0C2870");
    virtual void UnkSlot15() __asm__("fn_7F0C289C");
    virtual TUnkModelRef *UnkSlot16() __asm__("fn_7F0CC3F0");
    virtual void UnkSlot17() __asm__("fn_7F0CC3F8");
    virtual void UnkSlot18() __asm__("Unk7F0C4A00__11ACharEntity");
    virtual void UnkSlot19() __asm__("fn_7F0CC400");
    virtual void UnkSlot20() __asm__("fn_7F0CDE50");
    virtual void UnkSlot21() __asm__("fn_7F0C457C");
    virtual void UnkSlot22() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void UnkSlot23() __asm__("fn_7F0CC1B8");
    virtual void UnkSlot24() __asm__("Unk7F0C4A08__11ACharEntity");
    virtual void UnkSlot25() __asm__("Unk7F0C4A10__11ACharEntity");
    virtual void UnkSlot26() __asm__("fn_7F0CE2BC");
    virtual void UnkSlot27() __asm__("fn_7F0CED54");
    virtual void UnkSlot28() __asm__("fn_7F0C29C4");
    virtual void UnkSlot29() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void UnkSlot30() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void UnkSlot31() __asm__("fn_7F0C29A0");
    virtual void UnkSlot32() __asm__("Unk7F0CF084__6AEnemy");
    virtual void UnkSlot33() __asm__("Unk7F0CF08C__6AEnemy");
    virtual void UnkSlot34() __asm__("fn_7F0C22DC");
    virtual void UnkSlot35() __asm__("fn_7F0CD228");
    virtual void UnkSlot36() __asm__("fn_7F0E26C0");
    virtual void UnkSlot37() __asm__("fn_7F0CC408");
    virtual TINT Unk7F0E25B4();
    virtual void UnkSlot39() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual void UnkSlot40() __asm__("Unk7F0C49F8__11ACharEntity");
    virtual void UnkSlot41() __asm__("Unk7F0C4848__11ACharEntity");
    virtual TFLOAT Unk7F0E2670();
    virtual TFLOAT Unk7F0E2650();
    virtual TFLOAT Unk7F0E2660();
    virtual void UnkSlot45() __asm__("Unk7F0CED24__6AEnemy");
    virtual void UnkSlot46() __asm__("fn_7F0CDC24");
    virtual void UnkSlot47() __asm__("Unk7F0C4A4C__11ACharEntity");
    virtual void UnkSlot48() __asm__("fn_7F0C3DF0");
    virtual void UnkSlot49() __asm__("fn_7F0C3E38");
    virtual TINT Unk7F0E25C4();
    virtual void UnkSlot51() __asm__("Unk7F0C4A5C__11ACharEntity");
    virtual void UnkSlot52() __asm__("fn_7F0C431C");
    virtual void Unk7F0E2A38(TINT a_iState);
    virtual void Unk7F0E2524();
    virtual void Unk7F0E256C();
    virtual void UnkSlot56() __asm__("fn_7F0C2F78");
    virtual void UnkSlot57() __asm__("fn_7F0C3440");
    virtual void UnkSlot58() __asm__("fn_7F0CE280");
    virtual void UnkSlot59() __asm__("fn_7F0C3174");
    virtual void UnkSlot60() __asm__("fn_7F0CDD24");
    virtual void UnkSlot61() __asm__("fn_7F0CE6C0");
    virtual void UnkSlot62() __asm__("fn_7F0C3F20");
    virtual void UnkSlot63() __asm__("fn_7F0C3F50");
    virtual void UnkSlot64() __asm__("fn_7F0CD31C");
    virtual TFLOAT Unk7F0E26A0();
    virtual void UnkSlot66() __asm__("Unk7F0C4A94__11ACharEntity");
    virtual void Unk7F0E2914();
    virtual void UnkSlot68() __asm__("fn_7F0E2944");
    virtual void UnkSlot69() __asm__("fn_7F0CE5BC");
    virtual void UnkSlot70() __asm__("fn_7F0CE5E0");
    virtual void UnkSlot71() __asm__("fn_7F0CE63C");
    virtual void UnkSlot72() __asm__("Unk7F0CF0CC__6AEnemy");
    virtual void UnkSlot73() __asm__("fn_7F0E27C0");
    virtual void UnkSlot74() __asm__("fn_7F0E2844");
    virtual void UnkSlot75() __asm__("fn_7F0C3380");
    virtual void UnkSlot76() __asm__("fn_7F0C33BC");
    virtual void UnkSlot77() __asm__("Unk7F0C4AC8__11ACharEntity");
    virtual void UnkSlot78() __asm__("Unk7F0C4ACC__11ACharEntity");
    virtual void Unk7F0E2A14();
    virtual void UnkSlot80() __asm__("fn_7F0CE7B0");
    virtual TINT Unk7F0E3168();
    virtual void UnkSlot82() __asm__("fn_7F0CC864");
    virtual void UnkSlot83() __asm__("Unk7F0CF07C__6AEnemy");
    virtual void UnkSlot84() __asm__("fn_7F0E2B24");
    virtual void UnkSlot85() __asm__("Unk7F0CF094__6AEnemy");
    virtual TINT Unk7F0E2680();
    virtual TFLOAT Unk7F0E30BC();
    virtual void UnkSlot88() __asm__("Unk7F0CED44__6AEnemy");
    virtual void UnkSlot89() __asm__("fn_7F0CE184");
    virtual void UnkSlot90() __asm__("fn_7F0CF0AC");
    virtual void UnkSlot91() __asm__("Unk7F0CF0BC__6AEnemy");
    virtual void UnkSlot92() __asm__("Unk7F0CF0C4__6AEnemy");
    virtual void UnkSlot93() __asm__("Unk7F0CCE74__6AEnemy");
    virtual void UnkSlot94() __asm__("fn_7F0CCC30");
    virtual void UnkSlot95() __asm__("fn_7F0CCC80");
    virtual void UnkSlot96() __asm__("fn_7F0CE580");
    virtual void UnkSlot97() __asm__("fn_7F0CE5A4");
    virtual void UnkSlot98() __asm__("Unk7F0CF0D4__6AEnemy");
    virtual void UnkSlot99() __asm__("Unk7F0CF0D8__6AEnemy");
    virtual void UnkSlot100() __asm__("Unk7F0CF0E0__6AEnemy");
    virtual void UnkSlot101() __asm__("Unk7F0CF0E4__6AEnemy");
    virtual void UnkSlot102() __asm__("Unk7F0CF0EC__6AEnemy");
    virtual void UnkSlot103() __asm__("Unk7F0CF0F0__6AEnemy");
    virtual void UnkSlot104() __asm__("Unk7F0CF0F8__6AEnemy");
    virtual void UnkSlot105() __asm__("fn_7F0CEB54");
    virtual void UnkSlot106() __asm__("fn_7F0CEB78");
    virtual void UnkSlot107() __asm__("fn_7F0CD4FC");
    virtual void UnkSlot108() __asm__("Unk7F0CF0FC__6AEnemy");
    virtual void UnkSlot109() __asm__("Unk7F0CF108__6AEnemy");
    virtual void UnkSlot110() __asm__("Unk7F0CF114__6AEnemy");
    virtual void UnkSlot111() __asm__("Unk7F0CF120__6AEnemy");
    virtual void UnkSlot112() __asm__("Unk7F0CF12C__6AEnemy");
    virtual void UnkSlot113() __asm__("Unk7F0CF134__6AEnemy");
    virtual TFLOAT Unk7F0E2690();
    virtual void UnkSlot115() __asm__("fn_7F0CE474");
    virtual void UnkSlot116() __asm__("fn_7F0CEC04");
    virtual void UnkSlot117() __asm__("Unk7F0CF138__6AEnemy");
    virtual void UnkSlot118() __asm__("Unk7F0CF140__6AEnemy");
    virtual TFLOAT Unk7F0E26B0();
    virtual void UnkSlot120() __asm__("fn_7F0E2BC0");
    virtual void UnkSlot121() __asm__("fn_7F0E2C28");
    virtual TINT Unk7F0E3170();

    void Unk7F0E3000() __asm__("fn_7F0E3000");

    TUINT8 m_aUnk[0x74];
    TUnkFloraHolder *m_pUnk78;
    TUINT8 m_aUnk7C[0x15c - 0x7c];
    TUnk7F0E31D0 *m_pUnk15C;
    TUnk7F0E35B8 *m_pUnk160;
    TUINT8 m_aUnk164[0x170 - 0x164];
    TUINT32 m_uiUnk170;
    TFLOAT m_fUnk174;
    TUINT8 m_aUnk178[0x1f0 - 0x178];
    TINT m_iUnk1F0;
    AGenericProjectile *m_pUnk1F4;
    TUINT8 m_aUnk1F8[0x200 - 0x1f8];
};

TClass *AFuriousFlora::GetClass() const { return &ms_oClass; }
TObject *AFuriousFlora::CreateTObject() { return (TObject *)new AFuriousFlora(); }
TObject *AFuriousFlora::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AFuriousFlora(); }
void AFuriousFlora::InitialiseClass() {}
void AFuriousFlora::DeinitialiseClass() {}
TClass AFuriousFlora::ms_oClass("AFuriousFlora", &AEnemy::ms_oClass, AFuriousFlora::CreateTObject, AFuriousFlora::CreateTObjectInPlace,
                       AFuriousFlora::InitialiseClass, AFuriousFlora::DeinitialiseClass, 0x10000,
                       sizeof(AFuriousFlora), 16);

AFuriousFlora::AFuriousFlora()
{
    m_iUnk1F0 = -1;
    m_pUnk1F4 = TNULL;
    m_uiUnk170 |= 4;
}

AFuriousFlora::~AFuriousFlora() {}

TINT AFuriousFlora::Unk7F0E25B4() { return m_pUnk78->m_pProperties->m_iUnk04; }
TINT AFuriousFlora::Unk7F0E25C4() { return m_pUnk78->m_pProperties->m_iUnk08; }
TFLOAT AFuriousFlora::Unk7F0E2650() { return m_pUnk78->m_pProperties->m_fUnk14; }
TFLOAT AFuriousFlora::Unk7F0E2660() { return m_pUnk78->m_pProperties->m_fUnk18; }
TFLOAT AFuriousFlora::Unk7F0E2670() { return m_pUnk78->m_pProperties->m_fUnk10; }
TINT AFuriousFlora::Unk7F0E2680() { return m_pUnk78->m_pProperties->m_iUnk20; }
TFLOAT AFuriousFlora::Unk7F0E2690() { return m_pUnk78->m_pProperties->m_fUnk48; }
TFLOAT AFuriousFlora::Unk7F0E26A0() { return m_pUnk78->m_pProperties->m_fUnk1C; }
TINT AFuriousFlora::Unk7F0E3168() { return 10; }
TINT AFuriousFlora::Unk7F0E3170() { return 11; }

void AFuriousFlora::Unk7F0E24CC()
{
    AEnemy::BaseUnk7F0CC740();
    m_iUnk1F0 = UnkSlot16()->m_pModel->GetNode(lbl_8005D070);
}

void AFuriousFlora::Unk7F0E2524()
{
    m_pUnk15C = new TUnk7F0E31D0(this);
}

void AFuriousFlora::Unk7F0E256C()
{
    m_pUnk160 = new TUnk7F0E35B8(this);
}

TFLOAT AFuriousFlora::Unk7F0E26B0()
{
    return m_pUnk78->m_pProperties->m_fUnkC4;
}

void AFuriousFlora::Unk7F0E2914()
{
    m_fUnk174 = lbl_8005D084[0];
    AEnemy::Unk7F0CE4F0();
}

void AFuriousFlora::Unk7F0E2A14()
{
    SetState(0x10);
}

void AFuriousFlora::Unk7F0E2A38(TINT a_iState)
{
    if (m_pUnk1F4 != TNULL) {
        m_pUnk1F4->Unk05(0);
        m_pUnk1F4 = TNULL;
    }
    AEnemy::Unk7F0CD290(a_iState);
}

void AFuriousFlora::Unk7F0E2B8C(TFLOAT a_fDeltaTime)
{
    AEnemy::BaseUnk7F0CCA5C(a_fDeltaTime);
    Unk7F0E3000();
}

TFLOAT AFuriousFlora::Unk7F0E30BC()
{
    return m_pUnk78->m_pProperties->m_fUnk3C * m_pUnk78->m_pProperties->m_fUnk3C;
}
