// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASandMonster: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

class ASandGrunt {
public:
    static TClass ms_oClass;
};

struct TUnk7F0D7CD8Data {
    TUINT8 m_aUnk00[0x04];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TUINT8 m_aUnk0C[0x0C];
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TFLOAT m_fUnk20;
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TINT m_iUnk2C;
    TUINT8 m_aUnk30[0x84];
    TFLOAT m_fUnkB4;
    TFLOAT m_fUnkB8;
    TFLOAT m_fUnBBC;
};

class TUnk7F163B80 {
public:
    void Unk7F163B80() __asm__("fn_7F163B80");
    void Unk7F163BA0(TFLOAT a_fValue) __asm__("fn_7F163BA0");
    TBOOL Unk7F164524() __asm__("fn_7F164524");
    TBOOL Unk7F1640E8() __asm__("fn_7F1640E8");
    void Unk7F164048(const TVector4 &a_rVec) __asm__("fn_7F164048");
};

struct TUnk7F0D7CD8Mid {
    TUINT8 m_aUnk00[0x14];
    TUnk7F0D7CD8Data *m_pUnk14;
};

struct TUnk7F0D7CFlags {
    TUINT32 m_uiFlags;
};

class ASandMonster;

class TUnk7F0D93E4 {
public:
    TUnk7F0D93E4(ASandMonster *a_pOwner) __asm__("fn_7F0D93E4");
    TUINT8 m_aUnk[0xF0];
};

class TUnk7F0D98B4 {
public:
    TUnk7F0D98B4(ASandMonster *a_pOwner) __asm__("fn_7F0D98B4");
    TUINT8 m_aUnk[0x4C];
};

class TUnkObj;
struct TUnk158;
struct TUnk3F4;

class ASandMonster : public TObject {
    TDECLARE_CLASS();

public:
    ASandMonster() __asm__("fn_7F0D791C");
    virtual ~ASandMonster();

    virtual void Unk7F0D82CC(TFLOAT a_fDeltaTime); virtual void Unk7F0CCCF0() __asm__("fn_7F0CCCF0"); virtual void Unk7F0CC740() __asm__("fn_7F0CC740"); virtual void Unk7F0CC7CC() __asm__("Unk7F0CC7CC__6AEnemy"); virtual void Unk7F0C2130() __asm__("Destroy__11ABaseEntity"); virtual void Unk7F0CC7D0() __asm__("fn_7F0CC7D0");
    virtual void Unk7F0C23A4() __asm__("fn_7F0C23A4"); virtual void Unk7F0C27FC() __asm__("fn_7F0C27FC"); virtual void Unk7F0CCBB0(TBOOL a_bUnk) __asm__("fn_7F0CCBB0"); virtual void Unk7F0C4280(const TVector4 &a_rVec) __asm__("fn_7F0C4280"); virtual void Unk7F0C2870() __asm__("fn_7F0C2870"); virtual void Unk7F0C289C() __asm__("fn_7F0C289C");
    virtual void Unk7F0CC3F0() __asm__("fn_7F0CC3F0"); virtual void * Unk7F0CC3F8() __asm__("fn_7F0CC3F8"); virtual void Unk7F0C4A00() __asm__("Unk7F0C4A00__11ACharEntity"); virtual void * Unk7F0CC400() __asm__("fn_7F0CC400"); virtual void Unk7F0CDE50() __asm__("fn_7F0CDE50"); virtual void Unk7F0C457C() __asm__("fn_7F0C457C");
    virtual void Unk7F0C296C() __asm__("OnTouched__11ABaseEntityPvN21"); virtual void Unk7F0CC1B8() __asm__("fn_7F0CC1B8"); virtual TUnk158 * Unk7F0C4A08() __asm__("Unk7F0C4A08__11ACharEntity"); virtual void Unk7F0C4A10() __asm__("Unk7F0C4A10__11ACharEntity"); virtual void Unk7F0CE2BC() __asm__("fn_7F0CE2BC"); virtual void Unk7F0CED54() __asm__("fn_7F0CED54");
    virtual void Unk7F0C29C4() __asm__("fn_7F0C29C4"); virtual void Unk7F0C2990() __asm__("Unk7F0C2990__11ABaseEntity"); virtual void Unk7F0C2998() __asm__("Unk7F0C2998__11ABaseEntity"); virtual void Unk7F0C29A0() __asm__("fn_7F0C29A0"); virtual void Unk7F0CF084() __asm__("Unk7F0CF084__6AEnemy"); virtual void Unk7F0CF08C() __asm__("Unk7F0CF08C__6AEnemy");
    virtual void Unk7F0C22DC() __asm__("fn_7F0C22DC"); virtual void Unk7F0D82AC(TINT a_iState); virtual void Unk7F0D9F88(TINT a_iUnk) __asm__("fn_7F0CCE84"); virtual void Unk7F0CC408() __asm__("fn_7F0CC408"); virtual TINT Unk7F0D7CD8() const; virtual TUnkObj * Unk7F0C49F0() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual TUnkObj * Unk7F0C49F8() __asm__("Unk7F0C49F8__11ACharEntity"); virtual TUnk3F4 * Unk7F0C4848() __asm__("Unk7F0C4848__11ACharEntity"); virtual TFLOAT Unk7F0D7D18() const; virtual TFLOAT Unk7F0D7CF8() const; virtual TFLOAT Unk7F0D7D08() const; virtual void Unk7F0CED24() __asm__("Unk7F0CED24__6AEnemy");
    virtual void Unk7F0D9E90(TINT a_iUnk) __asm__("fn_7F0CDC24"); virtual void Unk7F0C4A4C() __asm__("Unk7F0C4A4C__11ACharEntity"); virtual void Unk7F0C3DF0() __asm__("fn_7F0C3DF0"); virtual void Unk7F0C3E38() __asm__("fn_7F0C3E38"); virtual TINT Unk7F0D7CE8() const; virtual TBOOL Unk7F0D8BBC();
    virtual void Unk7F0C431C() __asm__("fn_7F0C431C"); virtual void Unk7F0CD290() __asm__("fn_7F0CD290"); virtual void Unk7F0D7C48(); virtual void Unk7F0D7C90(); virtual void Unk7F0C2F78() __asm__("fn_7F0C2F78"); virtual void Unk7F0C3440() __asm__("fn_7F0C3440");
    virtual TBOOL Unk7F0D8008(ASandMonster *a_pEntity); virtual void Unk7F0C3174() __asm__("fn_7F0C3174"); virtual void Unk7F0D9F10() __asm__("fn_7F0CDD24"); virtual void Unk7F0CE6C0() __asm__("fn_7F0CE6C0"); virtual void Unk7F0C3F20() __asm__("fn_7F0C3F20"); virtual void Unk7F0C3F50() __asm__("fn_7F0C3F50");
    virtual void Unk7F0CD31C() __asm__("fn_7F0CD31C"); virtual TFLOAT Unk7F0D7D78() const; virtual void Unk7F0C4A94() __asm__("Unk7F0C4A94__11ACharEntity"); virtual void Unk7F0D8610(); virtual TBOOL Unk7F0D8674(TFLOAT a_fValue); virtual void Unk7F0CE5BC() __asm__("fn_7F0CE5BC");
    virtual void Unk7F0CE5E0() __asm__("fn_7F0CE5E0"); virtual void Unk7F0CE63C() __asm__("fn_7F0CE63C"); virtual void Unk7F0CF0CC() __asm__("Unk7F0CF0CC__6AEnemy"); virtual void Unk7F0C4ABC() __asm__("Unk7F0C4ABC__11ACharEntity"); virtual void Unk7F0C4AC0() __asm__("Unk7F0C4AC0__11ACharEntity"); virtual void Unk7F0C3380() __asm__("fn_7F0C3380");
    virtual void Unk7F0C33BC() __asm__("fn_7F0C33BC"); virtual void Unk7F0C4AC8() __asm__("Unk7F0C4AC8__11ACharEntity"); virtual void Unk7F0C4ACC() __asm__("Unk7F0C4ACC__11ACharEntity"); virtual void Unk7F0CE758() __asm__("fn_7F0CE758"); virtual void Unk7F0CE7B0() __asm__("fn_7F0CE7B0"); virtual TINT Unk7F0D937C() const;
    virtual void Unk7F0D9D4C(void *a_pUnk1, TBOOL a_bUnk2) __asm__("fn_7F0CC864"); virtual TBOOL Unk7F0D7FC8(); virtual void Unk7F0CE208() __asm__("fn_7F0CE208"); virtual void Unk7F0CF094() __asm__("Unk7F0CF094__6AEnemy"); virtual TINT Unk7F0D7D28() const; virtual void Unk7F0CF0A0() __asm__("Unk7F0CF0A0__6AEnemy");
    virtual void Unk7F0CED44() __asm__("Unk7F0CED44__6AEnemy"); virtual void Unk7F0CE184() __asm__("fn_7F0CE184"); virtual void Unk7F0CF0AC() __asm__("fn_7F0CF0AC"); virtual TINT Unk7F0D9384() const; virtual void Unk7F0CF0C4() __asm__("Unk7F0CF0C4__6AEnemy"); virtual void Unk7F0CCE74() __asm__("Unk7F0CCE74__6AEnemy");
    virtual void Unk7F0CCC30() __asm__("fn_7F0CCC30"); virtual void Unk7F0CCC80() __asm__("fn_7F0CCC80"); virtual void Unk7F0CE580() __asm__("fn_7F0CE580"); virtual void Unk7F0CE5A4() __asm__("fn_7F0CE5A4"); virtual void Unk7F0CF0D4() __asm__("Unk7F0CF0D4__6AEnemy"); virtual void Unk7F0CF0D8() __asm__("Unk7F0CF0D8__6AEnemy");
    virtual void Unk7F0DA24C() __asm__("Unk7F0CF0E0__6AEnemy"); virtual TBOOL Unk7F0DA270() __asm__("Unk7F0CF0E4__6AEnemy"); virtual void Unk7F0D87AC(); virtual void Unk7F0CF0F0() __asm__("Unk7F0CF0F0__6AEnemy"); virtual void Unk7F0CF0F8() __asm__("Unk7F0CF0F8__6AEnemy"); virtual void Unk7F0CEB54() __asm__("fn_7F0CEB54");
    virtual void Unk7F0CEB78() __asm__("fn_7F0CEB78"); virtual void Unk7F0CD4FC() __asm__("fn_7F0CD4FC"); virtual void Unk7F0CF0FC() __asm__("Unk7F0CF0FC__6AEnemy"); virtual void Unk7F0CF108() __asm__("Unk7F0CF108__6AEnemy"); virtual void Unk7F0CF114() __asm__("Unk7F0CF114__6AEnemy"); virtual void Unk7F0CF120() __asm__("Unk7F0CF120__6AEnemy");
    virtual void Unk7F0CF12C() __asm__("Unk7F0CF12C__6AEnemy"); virtual void Unk7F0CF134() __asm__("Unk7F0CF134__6AEnemy"); virtual void Unk7F0CED34() __asm__("Unk7F0CED34__6AEnemy"); virtual void Unk7F0CE474(TFLOAT a_fUnk) __asm__("fn_7F0CE474"); virtual void Unk7F0CEC04() __asm__("fn_7F0CEC04"); virtual void Unk7F0CF138() __asm__("Unk7F0CF138__6AEnemy");
    virtual void Unk7F0CF140() __asm__("Unk7F0CF140__6AEnemy"); virtual void Unk7F0DA350(); virtual TBOOL Unk7F0DA374(); virtual void Unk7F0DA73C(); virtual TBOOL Unk7F0DA7F8(); virtual TFLOAT Unk7F0D7D48() const;
    virtual TFLOAT Unk7F0D7D58() const; virtual TFLOAT Unk7F0D7D68() const;

    TFLOAT Unk7F0D7D38() const;
    void Unk7F0D8BD4();
    TBOOL Unk7F0D920C();
    TBOOL Unk7F0D9268();
    void Unk7F0D9294();
    void Unk7F0D92B8();
    TBOOL Unk7F0D9234();
    void Unk7F0D8B6C(TINT a_iState);
    void Unk7F0C2090(TINT a_iState) __asm__("fn_7F0C2090");
    void Unk7F0DA12C(TINT a_iState) __asm__("fn_7F0DA12C");
    void Unk7F0D9E14(TFLOAT a_fDeltaTime) __asm__("fn_7F0D9E14");
    TBOOL Unk7F0D9E54() __asm__("fn_7F0D9E54");
    TBOOL Unk7F0CE514(TFLOAT a_fValue) __asm__("fn_7F0CE514");

    TUINT8 m_aUnk04[0x08];
    TINT16 m_iState;
    TUINT8 m_aUnk0E[0x32];
    TVector4 m_vUnk40;
    TUINT8 m_aUnk50[0x20];
    TUnk7F0D7CFlags *m_pUnk70;
    TUINT8 m_aUnk74[0x04];
    TUnk7F0D7CD8Mid *m_pUnk78;
    TUINT8 m_aUnk7C[0xA8];
    TINT m_iUnk124;
    TUINT8 m_aUnk128[0x34];
    TUnk7F0D93E4 *m_pUnk15C;
    TUnk7F0D98B4 *m_pUnk160;
    TUINT8 m_aUnk164[0x04];
    TBOOL m_bUnk168;
    TUINT8 m_aUnk16C[0x18C];
    TUnk7F163B80 *m_pUnk2F8;
    TFLOAT m_fUnk2FC;
    TINT m_iUnk300;
    TUINT8 m_aUnk304[0x04];
    TINT m_iUnk308;
    TUINT8 m_aUnk30C[0x10];
    TUINT8 m_aUnk31C[0x04];
};

TClass *ASandMonster::GetClass() const { return &ms_oClass; }
TObject *ASandMonster::CreateTObject() { return (TObject *)new ASandMonster(); }
TObject *ASandMonster::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASandMonster(); }
void ASandMonster::InitialiseClass() {}
void ASandMonster::DeinitialiseClass() {}
TClass ASandMonster::ms_oClass("ASandMonster", &ASandGrunt::ms_oClass, ASandMonster::CreateTObject, ASandMonster::CreateTObjectInPlace,
                       ASandMonster::InitialiseClass, ASandMonster::DeinitialiseClass, 0x10000,
                       sizeof(ASandMonster), 16);

TINT ASandMonster::Unk7F0D7CD8() const { return m_pUnk78->m_pUnk14->m_iUnk04; }
TINT ASandMonster::Unk7F0D7CE8() const { return m_pUnk78->m_pUnk14->m_iUnk08; }
TFLOAT ASandMonster::Unk7F0D7CF8() const { return m_pUnk78->m_pUnk14->m_fUnk1C; }
TFLOAT ASandMonster::Unk7F0D7D08() const { return m_pUnk78->m_pUnk14->m_fUnk20; }
TFLOAT ASandMonster::Unk7F0D7D18() const { return m_pUnk78->m_pUnk14->m_fUnk18; }
TINT ASandMonster::Unk7F0D7D28() const { return m_pUnk78->m_pUnk14->m_iUnk2C; }
TFLOAT ASandMonster::Unk7F0D7D38() const { return m_pUnk78->m_pUnk14->m_fUnk28; }
TFLOAT ASandMonster::Unk7F0D7D48() const { return m_pUnk78->m_pUnk14->m_fUnkB4; }
TFLOAT ASandMonster::Unk7F0D7D58() const { return m_pUnk78->m_pUnk14->m_fUnkB8; }
TFLOAT ASandMonster::Unk7F0D7D68() const { return m_pUnk78->m_pUnk14->m_fUnBBC; }
TFLOAT ASandMonster::Unk7F0D7D78() const { return m_pUnk78->m_pUnk14->m_fUnk24; }
void ASandMonster::Unk7F0D82AC(TINT a_iState) { Unk7F0DA12C(a_iState); }
void ASandMonster::Unk7F0D87AC() { Unk7F0C2090(0x20); }
TBOOL ASandMonster::Unk7F0D8BBC() {
    if (m_iUnk124 <= 0)
        return TTRUE;
    return TFALSE;
}
void ASandMonster::Unk7F0D8BD4() {}
TBOOL ASandMonster::Unk7F0D920C() {
    if (m_bUnk168 != TFALSE) {
        m_bUnk168 = TFALSE;
        return TTRUE;
    }
    return TFALSE;
}
TBOOL ASandMonster::Unk7F0D9268() { return m_pUnk2F8->Unk7F164524() == TFALSE; }
void ASandMonster::Unk7F0D9294() { m_pUnk2F8->Unk7F163B80(); }
TINT ASandMonster::Unk7F0D937C() const { return 2; }
TINT ASandMonster::Unk7F0D9384() const { return m_iUnk300; }

void ASandMonster::Unk7F0D7C48() { m_pUnk15C = new TUnk7F0D93E4(this); }
void ASandMonster::Unk7F0D7C90() { m_pUnk160 = new TUnk7F0D98B4(this); }


void ASandMonster::Unk7F0D82CC(TFLOAT a_fDeltaTime) {
    if (m_pUnk2F8 != TNULL)
        m_pUnk2F8->Unk7F163BA0(a_fDeltaTime);
    Unk7F0D9E14(a_fDeltaTime);
}

void ASandMonster::Unk7F0D8B6C(TINT a_iState) {
    m_iUnk300 = a_iState;
    if (a_iState == 0)
        m_iUnk124 = Unk7F0D7CE8();
}

void ASandMonster::Unk7F0D8610() {
    if (Unk7F0D9384() != 0)
        Unk7F0C2090(0x20);
    else
        Unk7F0C2090(0);
}

TBOOL ASandMonster::Unk7F0D8674(TFLOAT a_fValue) {
    if (Unk7F0D9384() == 0)
        return Unk7F0CE514(a_fValue);
    return TTRUE;
}

void ASandMonster::Unk7F0D92B8() { m_pUnk2F8->Unk7F164048(m_vUnk40); }

TBOOL ASandMonster::Unk7F0D9234() {
    if (m_pUnk2F8 != TNULL)
        return m_pUnk2F8->Unk7F1640E8();
    return TTRUE;
}
