#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TModelInstance.h"

struct TUnk158;
class TUnkObj;
class AOozeSandGrunt;

class TAnimation {
public:
    TINT GetNode(const TCHAR *a_pName) __asm__("fn_7F0269B4");
};

class TUnk7F0E7CCCInner {
public:
    TUINT8 m_aUnk00[0x4];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TVector4 *m_pVec0C;
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TINT m_iUnk20;
    TUINT8 m_aUnk24[0x18];
    TFLOAT m_fUnk3C;
    TUINT8 m_aUnk40[0x8];
    TFLOAT m_fUnk48;
    TUINT8 m_aUnk4C[0x2C];
    TINT m_iUnk78;
    TINT m_iUnk7C;
};

class TUnk7F0E7CCCNode {
public:
    TUINT8 m_aUnk00[0x14];
    TUnk7F0E7CCCInner *m_pUnk14;
};

class TUnk7F0E80E4 {
public:
    TUnk7F0E80E4(AOozeSandGrunt *a_pOwner) __asm__("__23AOozeSandGruntBehaviourP11ABaseEntity");
    TUINT8 m_aUnk[0xF0];
};

class TUnk7F0E83A8 {
public:
    TUnk7F0E83A8(AOozeSandGrunt *a_pOwner) __asm__("__22AOozeSandGruntScheduleP11ABaseEntity");
    TUINT8 m_aUnk[0x4C];
};

class TUnk7F0E7ED8Target {
public:
    TUINT8 m_aUnk00[0x54];
    TINT m_iUnk54;
    TINT m_iUnk58;
    TINT m_iUnk5C;
    TFLOAT m_fUnk60;
};

class AEnemy : public TObject {
    TDECLARE_CLASS();

public:
    AEnemy() __asm__("fn_7F0CC5E8");
    virtual ~AEnemy();

    virtual void Unk7F0D9E14(TFLOAT a_fDeltaTime) __asm__("fn_7F0CCA5C");
    virtual void Unk7F0CCCF0() __asm__("fn_7F0CCCF0");
    virtual void Unk7F0E7D74() __asm__("fn_7F0CC740");
    virtual void Unk7F0CC7CC() __asm__("Unk7F0CC7CC__6AEnemy");
    virtual void Unk7F0C2130() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0E7DCC() __asm__("fn_7F0CC7D0");
    virtual void Unk7F0C23A4() __asm__("fn_7F0C23A4");
    virtual void Unk7F0C27FC() __asm__("fn_7F0C27FC");
    virtual void Unk7F0CCBB0(TBOOL a_bUnk) __asm__("Unk7F0CCBB0__6AEnemyi");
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
    virtual TUnk158 *Unk7F0C4A08() __asm__("Unk7F0C4A08__11ACharEntity");
    virtual void Unk7F0C4A10() __asm__("Unk7F0C4A10__11ACharEntity");
    virtual void Unk7F0CE2BC() __asm__("Unk7F0CE2BC__6AEnemy");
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
    virtual TINT Unk7F0E7F20() = 0;
    virtual TUnkObj *Unk7F0C49F0() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual TUnkObj *Unk7F0C49F8() __asm__("Unk7F0C49F8__11ACharEntity");
    virtual void *Unk7F0C4848() __asm__("Unk7F0C4848__11ACharEntity");
    virtual TFLOAT Unk7F0E7F60() __asm__("Unk7F0C4A1C__11ACharEntity");
    virtual TFLOAT Unk7F0E7F40() __asm__("Unk7F0C4A28__11ACharEntity");
    virtual TFLOAT Unk7F0E7F50() __asm__("Unk7F0C4A34__11ACharEntity");
    virtual void Unk7F0CED24() __asm__("Unk7F0CED24__6AEnemy");
    virtual void Unk7F0D9E90(TINT a_iUnk) __asm__("fn_7F0CDC24");
    virtual void Unk7F0C4A4C() __asm__("Unk7F0C4A4C__11ACharEntity");
    virtual void Unk7F0C3DF0() __asm__("HandleTaskFailed__11ACharEntityi");
    virtual void Unk7F0C3E38() __asm__("HandleTaskFinished__11ACharEntityii");
    virtual TINT Unk7F0E7F30() = 0;
    virtual void Unk7F0C4A5C() __asm__("Unk7F0C4A5C__11ACharEntity");
    virtual void Unk7F0C431C() __asm__("fn_7F0C431C");
    virtual void Unk7F0CD290() __asm__("fn_7F0CD290");
    virtual void Unk7F0E7E48() = 0;
    virtual void Unk7F0E7E90() = 0;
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
    virtual void Unk7F0CE4F0() __asm__("Unk7F0CE4F0__6AEnemy");
    virtual void Unk7F0CE514() __asm__("fn_7F0CE514");
    virtual void Unk7F0CE5BC() __asm__("Unk7F0CE5BC__6AEnemy");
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
    virtual TINT Unk7F0E8084() = 0;
    virtual void Unk7F0D9D4C(void *a_pUnk1, TBOOL a_bUnk2) __asm__("fn_7F0CC864");
    virtual TBOOL Unk7F0D9E54() __asm__("Unk7F0CF07C__6AEnemy");
    virtual void Unk7F0CE208() __asm__("fn_7F0CE208");
    virtual void Unk7F0CF094() __asm__("Unk7F0CF094__6AEnemy");
    virtual TINT Unk7F0E7F70() __asm__("Unk7F0CF098__6AEnemy");
    virtual TFLOAT Unk7F0E7FA8() __asm__("Unk7F0CF0A0__6AEnemy");
    virtual void Unk7F0CED44() __asm__("Unk7F0CED44__6AEnemy");
    virtual void Unk7F0CE184() __asm__("fn_7F0CE184");
    virtual void Unk7F0CF0AC() __asm__("Unk7F0CF0AC__6AEnemyi");
    virtual void Unk7F0CF0BC() __asm__("Unk7F0CF0BC__6AEnemy");
    virtual void Unk7F0CF0C4() __asm__("Unk7F0CF0C4__6AEnemy");
    virtual void Unk7F0CCE74() __asm__("Unk7F0CCE74__6AEnemy");
    virtual void Unk7F0CCC30() __asm__("fn_7F0CCC30");
    virtual void Unk7F0CCC80() __asm__("fn_7F0CCC80");
    virtual void Unk7F0CE580() __asm__("Unk7F0CE580__6AEnemy");
    virtual void Unk7F0CE5A4() __asm__("Unk7F0CE5A4__6AEnemy");
    virtual void Unk7F0CF0D4() __asm__("Unk7F0CF0D4__6AEnemy");
    virtual void Unk7F0CF0D8() __asm__("Unk7F0CF0D8__6AEnemy");
    virtual void Unk7F0DA24C() __asm__("Unk7F0CF0E0__6AEnemy");
    virtual TBOOL Unk7F0DA270() __asm__("Unk7F0CF0E4__6AEnemy");
    virtual void Unk7F0CF0EC() __asm__("Unk7F0CF0EC__6AEnemy");
    virtual void Unk7F0CF0F0() __asm__("Unk7F0CF0F0__6AEnemy");
    virtual void Unk7F0CF0F8() __asm__("Unk7F0CF0F8__6AEnemy");
    virtual void Unk7F0CEB54() __asm__("Unk7F0CEB54__6AEnemy");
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

    TUINT8 m_aUnk04[8];               // 0x04..0x0B
    TINT16 m_iState;                  // 0x0C
    TUINT8 m_aUnk0E[0x60 - 0x0E];     // 0x0E..0x5F
    TUINT32 m_uiUnk60;                // 0x60
    TUINT8 m_aUnk64[0x6C - 0x64];     // 0x64..0x6B
    TFLOAT m_fUnk6C;                  // 0x6C
    TUINT8 m_aUnk70[0x8];             // 0x70..0x77
    TUnk7F0E7CCCNode *m_pUnk78;       // 0x78
    TUINT8 m_aUnk7C[0x150 - 0x7C];    // 0x7C..0x14F
    TINT m_iUnk150;                   // 0x150
    TUINT8 m_aUnk154[0x158 - 0x154];  // 0x154..0x157
    TUnk158 *m_pUnk158;               // 0x158
    TUnk7F0E80E4 *m_pUnk15C;          // 0x15C
    TUnk7F0E83A8 *m_pUnk160;          // 0x160
    TUINT8 m_aUnk164[0x170 - 0x164];  // 0x164..0x16F
    TUINT32 m_uiUnk170;               // 0x170
    TUINT8 m_aUnk174[0x1F0 - 0x174];  // 0x174..0x1EF
};


class ASandGrunt : public AEnemy {
    TDECLARE_CLASS();

public:
    ASandGrunt();
    virtual ~ASandGrunt();

    virtual void Unk7F0D9E14(TFLOAT a_fDeltaTime) __asm__("fn_7F0D9E14");
    virtual void Unk7F0DA12C(TINT a_iUnk) __asm__("fn_7F0DA12C");
    virtual void Unk7F0D9F88(TINT a_iUnk) __asm__("Unk7F0D9F88__10ASandGrunti");
    virtual void Unk7F0D9E90(TINT a_iUnk) __asm__("fn_7F0D9E90");
    virtual void Unk7F0D9F10() __asm__("fn_7F0D9F10");
    virtual void Unk7F0D9D4C(void *a_pUnk1, TBOOL a_bUnk2) __asm__("Unk7F0D9D4C__10ASandGruntPvi");
    virtual TBOOL Unk7F0D9E54() __asm__("fn_7F0D9E54");
    virtual void Unk7F0DA24C() __asm__("Unk7F0DA24C__10ASandGrunt");
    virtual TBOOL Unk7F0DA270() __asm__("Unk7F0DA270__10ASandGrunt");

    virtual void Unk7F0DA350() __asm__("Unk7F0DA350__10ASandGrunt");
    virtual TBOOL Unk7F0DA374() __asm__("Unk7F0DA374__10ASandGrunt");
    virtual void Unk7F0DA73C() __asm__("Unk7F0DA73C__10ASandGrunt");
    virtual TBOOL Unk7F0DA7F8() __asm__("Unk7F0DA7F8__10ASandGrunt");

    TBOOL Unk7F0DA534();

    TFLOAT m_fUnk1F0;                // 0x1F0
    TINT m_iUnk1F4;                  // 0x1F4
    TUINT8 m_aUnk1F8[0x200 - 0x1F8]; // 0x1F8..0x1FF
    TVector4 m_vUnk200;              // 0x200
    TINT m_iUnk210;                  // 0x210
    TFLOAT m_fUnk214;                // 0x214
    TUINT8 m_aUnk218[0x220 - 0x218]; // 0x218..0x21F
};


class ASandGruntMissile : public ASandGrunt {
    TDECLARE_CLASS();

public:
    ASandGruntMissile() __asm__("fn_7F0DBAA0");
    virtual ~ASandGruntMissile();

    virtual void Unk7F0D9E14(TFLOAT a_fDeltaTime) __asm__("fn_7F0DBCD0");
    virtual void Unk7F0CCCF0() __asm__("Unk7F0CCCF0__17ASandGruntMissilei");
    virtual void Unk7F0E7D74() __asm__("Unk7F0E7D74__17ASandGruntMissile");
    virtual void Unk7F0E7DCC() __asm__("Unk7F0E7DCC__17ASandGruntMissile");
    virtual void Unk7F0D9F88(TINT a_iUnk) __asm__("fn_7F0DBE88");
    virtual TINT Unk7F0E7F20() __asm__("Unk7F0DC56C__17ASandGruntMissile");
    virtual TFLOAT Unk7F0E7F60() __asm__("Unk7F0DC5AC__17ASandGruntMissile");
    virtual TFLOAT Unk7F0E7F40() __asm__("Unk7F0DC58C__17ASandGruntMissile");
    virtual TFLOAT Unk7F0E7F50() __asm__("Unk7F0DC59C__17ASandGruntMissile");
    virtual void Unk7F0D9E90(TINT a_iUnk) __asm__("fn_7F0DBF74");
    virtual TINT Unk7F0E7F30() __asm__("Unk7F0DC57C__17ASandGruntMissile");
    virtual void Unk7F0E7E48() __asm__("fn_7F0DBBF0");
    virtual void Unk7F0E7E90() __asm__("fn_7F0DBC38");
    virtual void Unk7F0D9F10() __asm__("fn_7F0DBFB8");
    virtual TFLOAT Unk7F0E7F90() __asm__("Unk7F0DC5DC__17ASandGruntMissile");
    virtual void Unk7F0CE4F0() __asm__("fn_7F0DBFEC");
    virtual void Unk7F0CE514() __asm__("Unk7F0CE514__17ASandGruntMissilef");
    virtual void Unk7F0C4ABC() __asm__("Unk7F0DC0D0__17ASandGruntMissile");
    virtual void Unk7F0C4AC0() __asm__("Unk7F0C4AC0__17ASandGruntMissile");
    virtual void Unk7F0C3380() __asm__("fn_7F0DC1B4");
    virtual TINT Unk7F0E8084() __asm__("Unk7F0DC6A0__17ASandGruntMissile");
    virtual void Unk7F0CE208() __asm__("Unk7F0CE208__17ASandGruntMissilePv");
    virtual TINT Unk7F0E7F70() __asm__("Unk7F0DC5BC__17ASandGruntMissile");
    virtual TFLOAT Unk7F0E7FA8() __asm__("Unk7F0DC5F4__17ASandGruntMissile");
    virtual TFLOAT Unk7F0E7F80() __asm__("Unk7F0DC5CC__17ASandGruntMissile");

    virtual TINT Unk7F0E7FA0() __asm__("Unk7F0DC5EC__17ASandGruntMissile");
    virtual void Unk7F0E7ED8() __asm__("fn_7F0DC524");
    virtual void Unk7F0DC2A0() __asm__("fn_7F0DC2A0");

    TINT m_iUnk220;                       // 0x220
    TUnk7F0E7ED8Target *m_pUnk224;        // 0x224
    TUINT8 m_aUnk228[0x230 - 0x228];      // 0x228..0x22F
};

class AOozeSandGrunt : public ASandGruntMissile {
    TDECLARE_CLASS();

public:
    virtual ~AOozeSandGrunt() {};

    virtual void Unk7F0E7D74();
    virtual void Unk7F0E7DCC();
    virtual TINT Unk7F0E7F20();
    virtual TINT Unk7F0E7F30();
    virtual TFLOAT Unk7F0E7F40();
    virtual TFLOAT Unk7F0E7F50();
    virtual TFLOAT Unk7F0E7F60();
    virtual TINT Unk7F0E7F70();
    virtual TFLOAT Unk7F0E7F80();
    virtual TFLOAT Unk7F0E7F90();
    virtual TINT Unk7F0E7FA0();
    virtual TINT Unk7F0E8084();
    virtual void Unk7F0E7E48();
    virtual void Unk7F0E7E90();
    virtual TFLOAT Unk7F0E7FA8();
    virtual void Unk7F0E7ED8();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

TClass *AOozeSandGrunt::GetClass() const { return &ms_oClass; }
TObject *AOozeSandGrunt::CreateTObject() { return (TObject *)new AOozeSandGrunt(); }
TObject *AOozeSandGrunt::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AOozeSandGrunt(); }
void AOozeSandGrunt::InitialiseClass() {}
void AOozeSandGrunt::DeinitialiseClass() {}
TClass AOozeSandGrunt::ms_oClass("AOozeSandGrunt", &ASandGruntMissile::ms_oClass, AOozeSandGrunt::CreateTObject, AOozeSandGrunt::CreateTObjectInPlace,
                       AOozeSandGrunt::InitialiseClass, AOozeSandGrunt::DeinitialiseClass, 0x10000,
                       sizeof(AOozeSandGrunt), 16);

void AOozeSandGrunt::Unk7F0E7D74()
{
    AEnemy::Unk7F0E7D74();
    m_iUnk220 = Unk7F0CC3F0()->m_pAnimation->GetNode("Locator_Ball");
}

void AOozeSandGrunt::Unk7F0E7DCC()
{
    Unk7F0CED54(*m_pUnk78->m_pUnk14->m_pVec0C);
    AEnemy::Unk7F0E7DCC();
}

void AOozeSandGrunt::Unk7F0E7E48()
{
    m_pUnk15C = new TUnk7F0E80E4(this);
}

void AOozeSandGrunt::Unk7F0E7E90()
{
    m_pUnk160 = new TUnk7F0E83A8(this);
}

void AOozeSandGrunt::Unk7F0E7ED8()
{
    m_pUnk224->m_iUnk58 = m_pUnk78->m_pUnk14->m_iUnk78;
    m_pUnk224->m_iUnk54 = 0x26;
    m_pUnk224->m_iUnk5C = m_pUnk78->m_pUnk14->m_iUnk7C;
    m_pUnk224->m_fUnk60 = 1.0f;
}

TINT AOozeSandGrunt::Unk7F0E7F20() { return m_pUnk78->m_pUnk14->m_iUnk04; }
TINT AOozeSandGrunt::Unk7F0E7F30() { return m_pUnk78->m_pUnk14->m_iUnk08; }
TFLOAT AOozeSandGrunt::Unk7F0E7F40() { return m_pUnk78->m_pUnk14->m_fUnk14; }
TFLOAT AOozeSandGrunt::Unk7F0E7F50() { return m_pUnk78->m_pUnk14->m_fUnk18; }
TFLOAT AOozeSandGrunt::Unk7F0E7F60() { return m_pUnk78->m_pUnk14->m_fUnk10; }
TINT AOozeSandGrunt::Unk7F0E7F70() { return m_pUnk78->m_pUnk14->m_iUnk20; }
TFLOAT AOozeSandGrunt::Unk7F0E7F80() { return m_pUnk78->m_pUnk14->m_fUnk48; }
TFLOAT AOozeSandGrunt::Unk7F0E7F90() { return m_pUnk78->m_pUnk14->m_fUnk1C; }
TINT AOozeSandGrunt::Unk7F0E7FA0() { return 0x12; }
TFLOAT AOozeSandGrunt::Unk7F0E7FA8()
{
    TFLOAT f = m_pUnk78->m_pUnk14->m_fUnk3C;
    return f * f;
}
inline TINT AOozeSandGrunt::Unk7F0E8084() { return 0xd; }

TFLOAT AOozeSandGrunt::UnkStripped() { return -1.0f; }
