// Stub written by tools/gen_class_stubs.py: only the registration of
// class ADamnBird: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"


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
    virtual TBOOL Unk13(const TVector4 &a_rVec, void *a_pObj, TFLOAT a_fUnk, TINT a_iUnk);
};

class TUnk7F0C4848 {
public:
    TUINT8 m_aUnk00[0x4];
    TINT m_iUnk04;
    TUINT8 m_aUnk08[0x40];
    TINT m_iUnk48;
    TFLOAT m_fUnk4C;

    TBOOL Unk7F0BF3E0(TFLOAT a_fUnk) __asm__("fn_7F0BF3E0");
};

class TUnk7F0E6664Data {
public:
    TUINT8 m_aUnk00[0x4];   // 0x00..0x03
    void *m_pUnk04;         // 0x04
    void *m_pUnk08;         // 0x08
    TVector4 *m_pVec0C;     // 0x0C
    TFLOAT m_fUnk10;        // 0x10
    TFLOAT m_fUnk14;        // 0x14
    TFLOAT m_fUnk18;        // 0x18
    TFLOAT m_fUnk1C;        // 0x1C
    void *m_pUnk20;         // 0x20
    TUINT8 m_aUnk24[0x18];  // 0x24..0x3B
    TFLOAT m_fUnk3C;        // 0x3C
    TUINT8 m_aUnk40[0x8];   // 0x40..0x47
    TFLOAT m_fUnk48;        // 0x48
    TUINT8 m_aUnk4C[0x28];  // 0x4C..0x73
    TFLOAT m_fUnk74;        // 0x74
    TUINT8 m_aUnk78[0x4];   // 0x78..0x7B
    TINT m_iUnk7C;          // 0x7C
    TINT m_iUnk80;          // 0x80
    TUINT8 m_aUnk84[0xC];   // 0x84..0x8F
    TFLOAT m_fUnk90;        // 0x90
    TUINT8 m_aUnk94[0x8];   // 0x94..0x9B
    TFLOAT m_fUnk9C;        // 0x9C
};

class TUnk7F0E6664TypeData {
public:
    TUINT8 m_aUnk00[0x14];         // 0x00..0x13
    TUnk7F0E6664Data *m_pUnk14;    // 0x14
};

class ADamnBird;

class TUnk7F0E722C {
public:
    TUnk7F0E722C(ADamnBird *a_pOwner) __asm__("fn_7F0E722C");

    void Unk7F0E7588(TINT a_iUnk) __asm__("fn_7F0E7588");
    void Unk7F0E77A8(TVector4 &a_rVec) __asm__("fn_7F0E77A8");

    TUINT8 m_aUnk[0x40];
};

class AEnemy : public TObject {
public:
    static TClass ms_oClass;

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
    virtual void *Unk7F0CC3F8() __asm__("fn_7F0CC3F8");
    virtual void Unk7F0C4A00() __asm__("Unk7F0C4A00__11ACharEntity");
    virtual void *Unk7F0CC400() __asm__("fn_7F0CC400");
    virtual void Unk7F0CDE50() __asm__("fn_7F0CDE50");
    virtual void Unk7F0C457C() __asm__("fn_7F0C457C");
    virtual void Unk7F0C296C() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk7F0CC1B8() __asm__("fn_7F0CC1B8");
    virtual void *Unk7F0C4A08() __asm__("Unk7F0C4A08__11ACharEntity");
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
    virtual void *Unk7F0E7F20() = 0;
    virtual TUnkObj *Unk7F0C49F0() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual TUnkObj *Unk7F0C49F8() __asm__("Unk7F0C49F8__11ACharEntity");
    virtual TUnk7F0C4848 *Unk7F0C4848() __asm__("Unk7F0C4848__11ACharEntity");
    virtual TFLOAT Unk7F0E7F60() __asm__("Unk7F0C4A1C__11ACharEntity");
    virtual TFLOAT Unk7F0E7F40() __asm__("Unk7F0C4A28__11ACharEntity");
    virtual TFLOAT Unk7F0E7F50() __asm__("Unk7F0C4A34__11ACharEntity");
    virtual void Unk7F0CED24() __asm__("Unk7F0CED24__6AEnemy");
    virtual void Unk7F0D9E90(TINT a_iUnk) __asm__("fn_7F0CDC24");
    virtual void Unk7F0C4A4C() __asm__("Unk7F0C4A4C__11ACharEntity");
    virtual void Unk7F0C3DF0() __asm__("fn_7F0C3DF0");
    virtual void Unk7F0C3E38() __asm__("fn_7F0C3E38");
    virtual void *Unk7F0E7F30() = 0;
    virtual void Unk7F0C4A5C() __asm__("Unk7F0C4A5C__11ACharEntity");
    virtual void Unk7F0C431C() __asm__("fn_7F0C431C");
    virtual void Unk7F0CD290() __asm__("fn_7F0CD290");
    virtual void Unk7F0E7E48() = 0;
    virtual void Unk7F0E7E90() = 0;
    virtual void Unk7F0C2F78() __asm__("fn_7F0C2F78");
    virtual void Unk7F0C3440(TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4,
                              TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3,
                              TFLOAT a_f4, TFLOAT a_f5) __asm__("fn_7F0C3440");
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
    virtual TINT Unk7F0E8084() = 0;
    virtual void Unk7F0D9D4C(void *a_pUnk1, TBOOL a_bUnk2) __asm__("fn_7F0CC864");
    virtual TBOOL Unk7F0D9E54() __asm__("Unk7F0CF07C__6AEnemy");
    virtual void Unk7F0CE208() __asm__("fn_7F0CE208");
    virtual void Unk7F0CF094() __asm__("Unk7F0CF094__6AEnemy");
    virtual void *Unk7F0E7F70() __asm__("Unk7F0CF098__6AEnemy");
    virtual TFLOAT Unk7F0E7FA8() __asm__("Unk7F0CF0A0__6AEnemy");
    virtual TFLOAT Unk7F0CED44() __asm__("Unk7F0CED44__6AEnemy");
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
    TBOOL Unk7F0C471C() __asm__("fn_7F0C471C");

    TUINT8 m_aUnk04[0x8];               // 0x04..0x0B
    TINT16 m_iState;                    // 0x0C
    TUINT8 m_aUnk0E[0x54 - 0x0E];       // 0x0E..0x53
    TFLOAT m_fUnk54;                    // 0x54
    TUINT8 m_aUnk58[0x60 - 0x58];       // 0x58..0x5F
    TUINT32 m_uiUnk60;                  // 0x60
    TUINT8 m_aUnk64[0x6C - 0x64];       // 0x64..0x6B
    TFLOAT m_fUnk6C;                    // 0x6C
    TUINT8 m_aUnk70[0x8];               // 0x70..0x77
    TUnk7F0E6664TypeData *m_pUnk78;     // 0x78
    TUINT8 m_aUnk7C[0x150 - 0x7C];      // 0x7C..0x14F
    TINT m_iUnk150;                     // 0x150
    TUINT8 m_aUnk154[0x170 - 0x154];    // 0x154..0x16F
    TUINT32 m_uiUnk170;                 // 0x170
    TUINT8 m_aUnk174[0x4];              // 0x174..0x177
    TINT m_iUnk178;                     // 0x178
    TUINT8 m_aUnk17C[0x1F0 - 0x17C];    // 0x17C..0x1EF
};

class ADamnBird : public AEnemy {
    TDECLARE_CLASS();

public:
    ADamnBird() __asm__("fn_7F0E66D4");

    virtual void Unk7F0E7DCC() __asm__("fn_7F0E6D70");
    virtual void Unk7F0D9F88(TINT a_iUnk) __asm__("fn_7F0E696C");
    virtual void Unk7F0CE5BC() __asm__("fn_7F0E6C68");
    virtual void Unk7F0D9D4C(void *a_pUnk1, TBOOL a_bUnk2) __asm__("fn_7F0E67A8");
    virtual TBOOL Unk7F0DA270() __asm__("fn_7F0E6B9C");
    virtual void Unk7F0E7E48() __asm__("fn_7F0E6830");
    virtual void Unk7F0E7E90() __asm__("fn_7F0E6878");
    virtual void *Unk7F0E7F20() __asm__("Unk7F0E6D50__9ADamnBird");
    virtual void *Unk7F0E7F30() __asm__("Unk7F0E6D60__9ADamnBird");
    virtual TINT Unk7F0E8084() __asm__("Unk7F0E6F08__9ADamnBird");

    TFLOAT Unk7F0E6D48();
    TFLOAT Unk7F0E6DEC();
    TFLOAT Unk7F0E6DFC();
    TFLOAT Unk7F0E6E0C();
    void *Unk7F0E6E1C();
    TFLOAT Unk7F0E6E2C();
    TFLOAT Unk7F0E6E3C();
    TFLOAT Unk7F0E6E4C();
    TFLOAT Unk7F0E6E5C();

private:
    TUnk7F0E722C *m_pUnk1F0;            // 0x1F0
    TUINT8 m_aUnk1F4[0xC];              // 0x1F4..0x1FF
};

TClass *ADamnBird::GetClass() const { return &ms_oClass; }
TObject *ADamnBird::CreateTObject() { return (TObject *)new ADamnBird(); }
TObject *ADamnBird::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ADamnBird(); }
void ADamnBird::InitialiseClass() {}
void ADamnBird::DeinitialiseClass() {}
TClass ADamnBird::ms_oClass("ADamnBird", &AEnemy::ms_oClass, ADamnBird::CreateTObject, ADamnBird::CreateTObjectInPlace,
                       ADamnBird::InitialiseClass, ADamnBird::DeinitialiseClass, 0x10000,
                       sizeof(ADamnBird), 16);

void ADamnBird::Unk7F0E7DCC()
{
    Unk7F0CED54(*m_pUnk78->m_pUnk14->m_pVec0C);
    AEnemy::Unk7F0E7DCC();
}

void ADamnBird::Unk7F0D9D4C(void *a_pUnk1, TBOOL a_bUnk2)
{
    AEnemy::Unk7F0D9D4C(a_pUnk1, TFALSE);
    m_pUnk1F0->Unk7F0E7588(-1);
    if (a_pUnk1 != TNULL && m_iUnk178 != 0) {
        Unk7F0C49F0()->Unk6(0x19);
    }
}

TFLOAT ADamnBird::Unk7F0E6D48() { return m_fUnk6C; }

void *ADamnBird::Unk7F0E7F20() { return m_pUnk78->m_pUnk14->m_pUnk04; }

void *ADamnBird::Unk7F0E7F30() { return m_pUnk78->m_pUnk14->m_pUnk08; }

TFLOAT ADamnBird::Unk7F0E6DEC() { return m_pUnk78->m_pUnk14->m_fUnk14; }

TFLOAT ADamnBird::Unk7F0E6DFC() { return m_pUnk78->m_pUnk14->m_fUnk18; }

TFLOAT ADamnBird::Unk7F0E6E0C() { return m_pUnk78->m_pUnk14->m_fUnk10; }

void *ADamnBird::Unk7F0E6E1C() { return m_pUnk78->m_pUnk14->m_pUnk20; }

TFLOAT ADamnBird::Unk7F0E6E2C() { return m_pUnk78->m_pUnk14->m_fUnk48; }

TFLOAT ADamnBird::Unk7F0E6E3C() { return m_pUnk78->m_pUnk14->m_fUnk1C; }

TFLOAT ADamnBird::Unk7F0E6E4C() { return m_pUnk78->m_pUnk14->m_fUnk74; }

TFLOAT ADamnBird::Unk7F0E6E5C()
{
    TFLOAT fValue = m_pUnk78->m_pUnk14->m_fUnk3C;
    return fValue * fValue;
}

TINT ADamnBird::Unk7F0E8084() { return 12; }
