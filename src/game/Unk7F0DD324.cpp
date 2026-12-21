#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TRandom.h"
#include "toshi/TSingleton.h"
#include "toshi/TVector4.h"

class TClass;
class TObject;
class ATurfGruntMelee;

class TUnk7F0DD324Data {
public:
    TUINT8 m_aUnk00[0x4];
    TUINT32 m_uiUnk04;
    TUINT32 m_uiUnk08;
    TVector4 *m_pVec0C;
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TUINT32 m_uiUnk20;
    TUINT8 m_aUnk24[0x18];
    TFLOAT m_fUnk3C;
    TUINT8 m_aUnk40[0x8];
    TFLOAT m_fUnk48;
    TUINT8 m_aUnk4C[0x78 - 0x4c];
    TINT m_iUnk78;
    TINT m_iUnk7C;
    TUINT8 m_aUnk80[0xa0 - 0x80];
    TFLOAT m_fUnkA0;
    TUINT8 m_aUnkA4[0x4];
    TFLOAT m_fUnkA8;
    TFLOAT m_fUnkAC;
};

class ARandom : public TObject, public TSingleton<ARandom> {
public:
    TRandom m_oRandom;
};

extern ARandom *lbl_801350B8;

class TUnk7F0DD324Ref {
public:
    TUINT8 m_aUnk00[0x14];
    TUnk7F0DD324Data *m_pUnk14;
};

class TAnim {
public:
    TINT GetNode(const TCHAR *a_szName) __asm__("fn_7F0269B4");
};

class TModelInstance {
public:
    TUINT8 m_aUnk0[0xc];
    TAnim *m_pUnk0C;
};

class TUnk7F0DD94C {
public:
    TUnk7F0DD94C(ATurfGruntMelee *a_pOwner) __asm__("fn_7F0DD94C");
    TUINT8 m_aUnk[0xf0];
};

class TUnk7F0DDC88 {
public:
    TUnk7F0DDC88(ATurfGruntMelee *a_pOwner) __asm__("fn_7F0DDC88");
    TUINT8 m_aUnk[0x4c];
};

class AEnemy : public TObject {
public:
    AEnemy() __asm__("fn_7F0CC5E8");

    virtual ~AEnemy();
    virtual void UnkSlot4() __asm__("fn_7F0CCA5C");
    virtual void UnkSlot5() __asm__("fn_7F0CCCF0");
    virtual void Unk7F0DD414() __asm__("fn_7F0CC740");
    virtual void UnkSlot7() __asm__("Unk7F0CC7CC__6AEnemy");
    virtual void UnkSlot8() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0CC7D0() __asm__("fn_7F0CC7D0");
    virtual void UnkSlot10() __asm__("fn_7F0C23A4");
    virtual void UnkSlot11() __asm__("fn_7F0C27FC");
    virtual void Unk12(TBOOL a_bUnk) __asm__("fn_7F0CCBB0");
    virtual void UnkSlot13() __asm__("fn_7F0C4280");
    virtual void UnkSlot14() __asm__("fn_7F0C2870");
    virtual void UnkSlot15() __asm__("fn_7F0C289C");
    virtual TModelInstance *Unk7F0CC3F0() __asm__("fn_7F0CC3F0");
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
    virtual void UnkSlot27(TVector4 a_v) __asm__("fn_7F0CED54");
    virtual void UnkSlot28() __asm__("fn_7F0C29C4");
    virtual void UnkSlot29() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void UnkSlot30() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void UnkSlot31() __asm__("fn_7F0C29A0");
    virtual void UnkSlot32() __asm__("Unk7F0CF084__6AEnemy");
    virtual void UnkSlot33() __asm__("Unk7F0CF08C__6AEnemy");
    virtual void UnkSlot34() __asm__("fn_7F0C22DC");
    virtual void Unk7F0DD190(TINT a_iUnk) __asm__("fn_7F0CD228");
    virtual void Unk7F0DD0F4(TINT a_iUnk) __asm__("fn_7F0CCE84");
    virtual void UnkSlot37() __asm__("fn_7F0CC408");
    virtual TUINT32 Unk7F0DD578() = 0;
    virtual void *Unk39() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual void UnkSlot40() __asm__("Unk7F0C49F8__11ACharEntity");
    virtual void UnkSlot41() __asm__("Unk7F0C4848__11ACharEntity");
    virtual TFLOAT Unk7F0DD5B8() __asm__("Unk7F0C4A1C__11ACharEntity");
    virtual TFLOAT Unk7F0DD598() __asm__("Unk7F0C4A28__11ACharEntity");
    virtual TFLOAT Unk7F0DD5A8() __asm__("Unk7F0C4A34__11ACharEntity");
    virtual void UnkSlot45() __asm__("Unk7F0CED24__6AEnemy");
    virtual void Unk7F0DD050(TINT a_iUnk) __asm__("fn_7F0CDC24");
    virtual void UnkSlot47() __asm__("Unk7F0C4A4C__11ACharEntity");
    virtual void UnkSlot48() __asm__("fn_7F0C3DF0");
    virtual void UnkSlot49() __asm__("fn_7F0C3E38");
    virtual TUINT32 Unk7F0DD588() = 0;
    virtual void UnkSlot51() __asm__("Unk7F0C4A5C__11ACharEntity");
    virtual void UnkSlot52() __asm__("fn_7F0C431C");
    virtual void UnkSlot53() __asm__("fn_7F0CD290");
    virtual void Unk7F0DD4E8() = 0;
    virtual void Unk7F0DD530() = 0;
    virtual void UnkSlot56() __asm__("fn_7F0C2F78");
    virtual void UnkSlot57(TINT a_iUnk1, TINT a_iUnk2, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3, TINT a_iUnk3, TINT a_iUnk4, TFLOAT a_fUnk4, TFLOAT a_fUnk5) __asm__("fn_7F0C3440");
    virtual void UnkSlot58() __asm__("fn_7F0CE280");
    virtual void UnkSlot59() __asm__("fn_7F0C3174");
    virtual void Unk7F0DD0A8() __asm__("fn_7F0CDD24");
    virtual void UnkSlot61() __asm__("fn_7F0CE6C0");
    virtual void UnkSlot62() __asm__("fn_7F0C3F20");
    virtual void UnkSlot63() __asm__("fn_7F0C3F50");
    virtual void UnkSlot64() __asm__("fn_7F0CD31C");
    virtual TFLOAT Unk7F0DD5E8() __asm__("Unk7F0C4A88__11ACharEntity");
    virtual void UnkSlot66() __asm__("Unk7F0C4A94__11ACharEntity");
    virtual void Unk7F0DD654() __asm__("fn_7F0CE4F0");
    virtual TBOOL UnkSlot68(TFLOAT a_fUnk) __asm__("fn_7F0CE514");
    virtual void UnkSlot69() __asm__("fn_7F0CE5BC");
    virtual void UnkSlot70() __asm__("fn_7F0CE5E0");
    virtual void UnkSlot71() __asm__("fn_7F0CE63C");
    virtual void UnkSlot72() __asm__("Unk7F0CF0CC__6AEnemy");
    virtual void Unk7F0DD74C() __asm__("Unk7F0C4ABC__11ACharEntity");
    virtual TBOOL Unk7F0DD770() __asm__("Unk7F0C4AC0__11ACharEntity");
    virtual void UnkSlot75() __asm__("fn_7F0C3380");
    virtual void UnkSlot76() __asm__("fn_7F0C33BC");
    virtual void UnkSlot77() __asm__("Unk7F0C4AC8__11ACharEntity");
    virtual void UnkSlot78() __asm__("Unk7F0C4ACC__11ACharEntity");
    virtual void UnkSlot79() __asm__("fn_7F0CE758");
    virtual void UnkSlot80() __asm__("fn_7F0CE7B0");
    virtual TINT Unk7F0DD8EC() = 0;
    virtual void Unk7F0DCF60(TINT a_iUnk, TBOOL a_bUnk) __asm__("fn_7F0CC864");
    virtual TBOOL Unk7F0DD01C();
    virtual void UnkSlot84() __asm__("fn_7F0CE208");
    virtual void UnkSlot85() __asm__("Unk7F0CF094__6AEnemy");
    virtual TUINT32 Unk7F0DD5C8() __asm__("Unk7F0CF098__6AEnemy");
    virtual TFLOAT Unk7F0DD840() __asm__("Unk7F0CF0A0__6AEnemy");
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
    virtual void Unk7F0DD1C4();
    virtual TBOOL Unk7F0DD1E8() __asm__("fn_7F0C21CC");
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
    virtual TFLOAT Unk7F0DD5D8() __asm__("Unk7F0CED34__6AEnemy");
    virtual void UnkSlot115() __asm__("fn_7F0CE474");
    virtual void UnkSlot116() __asm__("fn_7F0CEC04");
    virtual void UnkSlot117() __asm__("Unk7F0CF138__6AEnemy");
    virtual void UnkSlot118() __asm__("Unk7F0CF140__6AEnemy");
    virtual void Unk7F0DD208();
    virtual TBOOL Unk7F0DD2C4();

    void UnkInit() __asm__("fn_7F0CC5E8");
    void Unk7F0C2090(TINT a_iUnk) __asm__("fn_7F0C2090");
    TBOOL Unk7F0C21CC() __asm__("fn_7F0C21CC");

    static TClass ms_oClass;

    TUINT8 m_aUnk04[8];
    TINT16 m_iUnk0C;
    TUINT8 m_aUnk0E[0x54 - 0x0E];
    TFLOAT m_fUnk54;
    TUINT8 m_aUnk58[0x78 - 0x58];
    TUnk7F0DD324Ref *m_pUnk78;
    TUINT8 m_aUnk7C[0x150 - 0x7C];
    TINT m_iUnk150;
    TUINT8 m_aUnk154[4];
    TUINT8 m_aUnk158[4];
    TUnk7F0DD94C *m_pUnk15C;
    TUnk7F0DDC88 *m_pUnk160;
    TUINT8 m_aUnk164[0x174 - 0x164];
    TFLOAT m_fUnk174;
    TUINT8 m_aUnk178[0x1F0 - 0x178];
};

class ATurfGrunt : public AEnemy {
public:
    ATurfGrunt();
    virtual ~ATurfGrunt();
    virtual void Unk7F0DD0F4(TINT a_iUnk);

    TINT m_iUnk1F0;
    TUINT8 m_aUnk1F4[0xc];
};

class ATurfGruntMelee : public ATurfGrunt {
    TDECLARE_CLASS();

public:
    ATurfGruntMelee();
    virtual ~ATurfGruntMelee();

    virtual void Unk7F0DD414();
    virtual void Unk7F0CC7D0();
    virtual void Unk7F0DD4E8();
    virtual void Unk7F0DD530();
    virtual void Unk7F0DD0F4(TINT a_iUnk);
    virtual void Unk7F0DD654();
    virtual TBOOL UnkSlot68(TFLOAT a_fUnk);
    virtual void Unk7F0DD74C();
    virtual TFLOAT Unk7F0DD840();
    virtual void Unk7F0DD7D8();

    virtual TUINT32 Unk7F0DD578();
    virtual TUINT32 Unk7F0DD588();
    virtual TFLOAT Unk7F0DD598();
    virtual TFLOAT Unk7F0DD5A8();
    virtual TFLOAT Unk7F0DD5B8();
    virtual TUINT32 Unk7F0DD5C8();
    virtual TFLOAT Unk7F0DD5D8();
    virtual TFLOAT Unk7F0DD5E8();
    virtual TINT Unk7F0DD8EC();
    TFLOAT Unk7F0DD5F8();

    TINT m_iUnk200;
    TFLOAT m_fUnk204;
    TUINT8 m_aUnk208[0x8];
};

TClass *ATurfGruntMelee::GetClass() const { return &ms_oClass; }
TObject *ATurfGruntMelee::CreateTObject() { return (TObject *)new ATurfGruntMelee(); }
TObject *ATurfGruntMelee::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATurfGruntMelee(); }
void ATurfGruntMelee::InitialiseClass() {}
void ATurfGruntMelee::DeinitialiseClass() {}
TClass ATurfGruntMelee::ms_oClass("ATurfGruntMelee", &AEnemy::ms_oClass, ATurfGruntMelee::CreateTObject, ATurfGruntMelee::CreateTObjectInPlace,
                       ATurfGruntMelee::InitialiseClass, ATurfGruntMelee::DeinitialiseClass, 0x10000,
                       sizeof(ATurfGruntMelee), 16);

ATurfGruntMelee::ATurfGruntMelee()
{
    m_iUnk200 = -1;
    m_fUnk204 = 0.0f;
}

ATurfGruntMelee::~ATurfGruntMelee() {}

void ATurfGruntMelee::Unk7F0DD414()
{
    AEnemy::Unk7F0DD414();
    m_iUnk200 = Unk7F0CC3F0()->m_pUnk0C->GetNode("CB_HandR");
}

void ATurfGruntMelee::Unk7F0CC7D0()
{
    UnkSlot27(*m_pUnk78->m_pUnk14->m_pVec0C);
    AEnemy::Unk7F0CC7D0();
}

TBOOL ATurfGruntMelee::UnkSlot68(TFLOAT a_fUnk)
{
    if (m_iUnk0C == 0) {
        m_fUnk174 -= a_fUnk;
        if (!(m_fUnk174 > 0.0f)) {
            TINT iState;
            if (lbl_801350B8->m_oRandom.GetInt(2) == 0)
                iState = 1;
            else
                iState = 0x18;
            Unk7F0C2090(iState);
        }
    } else if (Unk7F0C21CC()) {
        m_fUnk174 = 1.0f;
        Unk7F0C2090(0);
    }
    return TFALSE;
}

void ATurfGruntMelee::Unk7F0DD4E8()
{
    m_pUnk15C = new TUnk7F0DD94C(this);
}

void ATurfGruntMelee::Unk7F0DD530()
{
    m_pUnk160 = new TUnk7F0DDC88(this);
}

TUINT32 ATurfGruntMelee::Unk7F0DD578() { return m_pUnk78->m_pUnk14->m_uiUnk04; }
TUINT32 ATurfGruntMelee::Unk7F0DD588() { return m_pUnk78->m_pUnk14->m_uiUnk08; }
TFLOAT ATurfGruntMelee::Unk7F0DD598() { return m_pUnk78->m_pUnk14->m_fUnk14; }
TFLOAT ATurfGruntMelee::Unk7F0DD5A8() { return m_pUnk78->m_pUnk14->m_fUnk18; }
TFLOAT ATurfGruntMelee::Unk7F0DD5B8() { return m_pUnk78->m_pUnk14->m_fUnk10; }
TUINT32 ATurfGruntMelee::Unk7F0DD5C8() { return m_pUnk78->m_pUnk14->m_uiUnk20; }
TFLOAT ATurfGruntMelee::Unk7F0DD5D8() { return m_pUnk78->m_pUnk14->m_fUnk48; }
TFLOAT ATurfGruntMelee::Unk7F0DD5E8() { return m_pUnk78->m_pUnk14->m_fUnk1C; }
TFLOAT ATurfGruntMelee::Unk7F0DD5F8() { return m_pUnk78->m_pUnk14->m_fUnkA0; }

void ATurfGruntMelee::Unk7F0DD0F4(TINT a_iUnk)
{
    if (a_iUnk == 0x16)
        Unk7F0DD7D8();
    else
        ATurfGrunt::Unk7F0DD0F4(a_iUnk);
}

void ATurfGruntMelee::Unk7F0DD654()
{
    if (m_iUnk0C < 0 || (m_iUnk0C > 1 && m_iUnk0C != 0x18)) {
        m_fUnk174 = 1.0f;
        AEnemy::Unk7F0DD654();
    }
}

void ATurfGruntMelee::Unk7F0DD74C()
{
    Unk7F0C2090(0x15);
}

void ATurfGruntMelee::Unk7F0DD7D8()
{
    UnkSlot57(6, 0x1a, 0.0f, m_pUnk78->m_pUnk14->m_fUnkAC, m_pUnk78->m_pUnk14->m_fUnkA8,
              m_pUnk78->m_pUnk14->m_iUnk78, m_pUnk78->m_pUnk14->m_iUnk7C,
              m_fUnk54 * 2.0f, 0.0f);
}

TFLOAT ATurfGruntMelee::Unk7F0DD840()
{
    return m_pUnk78->m_pUnk14->m_fUnk3C * m_pUnk78->m_pUnk14->m_fUnk3C;
}

TINT ATurfGruntMelee::Unk7F0DD8EC() { return 3; }
