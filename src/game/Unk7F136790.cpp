// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropGenerator: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TStringManager.h"

class TUnk7F069E78 {
public:
    TBOOL Unk7F0C8D90(TINT *a_pOut, const TCHAR *a_szName) __asm__("Unk7F0C8D90__12TUnk7F069E78PiPCc");
    TBOOL Unk7F0C8E44(TFLOAT *a_pOut, const TCHAR *a_szName) __asm__("Unk7F0C8E44__12TUnk7F069E78PfPCc");
    TBOOL Unk7F0C910C(const TCHAR **a_ppOut, const TCHAR *a_szName) __asm__("Unk7F0C910C__12TUnk7F069E78PPCcPCc");
};

class TUnk7F0933C8 {
public:
    TBOOL Unk7F09350C(const TCHAR *a_szName) __asm__("fn_7F09350C");

    TINT m_iUnk00;         // 0x0
    TUINT8 m_aUnk04[0xcc]; // 0x4..0xcf
};

class TUnk7F013714 {
public:
    const TCHAR *Unk7F013948(const TCHAR *a_szName) __asm__("fn_7F013948");
};

extern TUnk7F013714 *lbl_801350C8;
TINT fn_7F0158A8(const TCHAR *a_szName) __asm__("fn_7F0158A8");

class AProp {
public:
    static TClass ms_oClass;
    virtual TClass *GetClass() const;
    void Unk7F0CB134(TINT a_iAnim, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4) __asm__("fn_7F0CB134");
    TINT Unk7F0CB0E4(const TCHAR *a_szName) __asm__("fn_7F0CB0E4");
    void Unk7F0CAA80(void *a_pProps) __asm__("fn_7F0CAA80");

    TUINT8 m_aUnk[0x13c];
};

class APropGenerator : public AProp {
    TDECLARE_CLASS();

public:
    APropGenerator() __asm__("fn_7F136800");

    void Unk7F136998(void *a_pProps);
    void Unk7F137350(TINT a_iState) __asm__("fn_7F137350");
    TBOOL Unk7F1374F0() __asm__("fn_7F1374F0");
    TBOOL Unk7F1374F8() __asm__("fn_7F1374F8");
    TBOOL Unk7F13750C() __asm__("fn_7F13750C");

    TINT m_iUnk140;   // 0x140
    TINT m_iUnk144;   // 0x144
    TINT m_iUnk148;   // 0x148
    TINT m_iUnk14C;   // 0x14c
    TINT m_iUnk150;   // 0x150
    TINT m_iUnk154;   // 0x154
    TINT m_iUnk158;   // 0x158
    TINT m_iUnk15C;   // 0x15c
    TINT m_iUnk160;   // 0x160
    TINT m_iUnk164;   // 0x164
    TFLOAT m_fUnk168; // 0x168
    TFLOAT m_fUnk16C; // 0x16c
    TFLOAT m_fUnk170; // 0x170
    TFLOAT m_fUnk174; // 0x174
    TINT m_iUnk178;   // 0x178
    TUINT8 m_aUnk17C[4];          // 0x17c..0x17f
    TUnk7F0933C8 m_oUnk180;       // 0x180..0x24f
    TUnk7F0933C8 m_oUnk250;       // 0x250..0x31f
    TINT m_iUnk320;               // 0x320
    TINT m_iUnk324;               // 0x324
    void *m_pUnk328;              // 0x328
    TINT m_iUnk32C;               // 0x32c
    const TCHAR *m_szUnk330;      // 0x330
    const TCHAR *m_szUnk334;      // 0x334
    TUINT8 m_aUnk338[8];          // 0x338..0x33f
};

TClass *APropGenerator::GetClass() const { return &ms_oClass; }
TObject *APropGenerator::CreateTObject() { return (TObject *)new APropGenerator(); }
TObject *APropGenerator::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropGenerator(); }
void APropGenerator::InitialiseClass() {}
void APropGenerator::DeinitialiseClass() {}
TClass APropGenerator::ms_oClass("APropGenerator", &AProp::ms_oClass, APropGenerator::CreateTObject, APropGenerator::CreateTObjectInPlace,
                       APropGenerator::InitialiseClass, APropGenerator::DeinitialiseClass, 0x10000,
                       sizeof(APropGenerator), 16);

void APropGenerator::Unk7F136998(void *a_pProps)
{
    TUnk7F069E78 *pProps = (TUnk7F069E78 *)a_pProps;

    AProp::Unk7F0CAA80(a_pProps);
    m_iUnk14C = Unk7F0CB0E4("anim_spawn");
    m_iUnk150 = Unk7F0CB0E4("anim_idle");
    m_iUnk154 = Unk7F0CB0E4("anim_fire");
    m_iUnk158 = Unk7F0CB0E4("anim_destroy");
    m_iUnk15C = Unk7F0CB0E4("anim_hit");
    pProps->Unk7F0C8D90(&m_iUnk160, "HitPoints");
    m_iUnk164 = m_iUnk160;
    const TCHAR *pStr = TNULL;
    if (m_iUnk160 == -1) {
        m_iUnk140 = 1;
    } else {
        pProps->Unk7F0C910C(&pStr, "ExplosionFX");
        if (TStringManager::String8Length(pStr) != 0)
            m_oUnk180.Unk7F09350C(pStr);
        m_iUnk320 = fn_7F0158A8(lbl_801350C8->Unk7F013948(pStr));
    }
    pProps->Unk7F0C910C(&pStr, "ImpactFX");
    if (TStringManager::String8Length(pStr) != 0)
        m_oUnk250.Unk7F09350C(pStr);
    m_iUnk324 = fn_7F0158A8(lbl_801350C8->Unk7F013948(pStr));
    pProps->Unk7F0C8E44(&m_fUnk168, "DelayRespawn");
    if (!(m_fUnk168 >= 0.0f))
        m_iUnk144 = 0;
    pProps->Unk7F0C8E44(&m_fUnk170, "MissileVelocity");
    pProps->Unk7F0C8E44(&m_fUnk174, "MissileMass");
    pProps->Unk7F0C910C(&m_szUnk330, "LevelCompleteDependency");
    pProps->Unk7F0C910C(&m_szUnk334, "LevelEndDependency");
}

void APropGenerator::Unk7F137350(TINT a_iState)
{
    switch (a_iState) {
    case 0:
        Unk7F0CB134(m_iUnk14C, 0.0f, 0.15f, 1.0f, 1.0f);
        break;
    case 1:
        Unk7F0CB134(m_iUnk150, 0.0f, 0.15f, 1.0f, 1.0f);
        break;
    case 2:
        Unk7F0CB134(m_iUnk154, 0.0f, 0.15f, 1.0f, 1.0f);
        break;
    case 3:
        Unk7F0CB134(m_iUnk158, 0.0f, 0.15f, 1.0f, 1.0f);
        break;
    }
    m_iUnk148 = a_iState;
}

TBOOL APropGenerator::Unk7F1374F0()
{
    return 1;
}

TBOOL APropGenerator::Unk7F1374F8()
{
    return !(m_iUnk148 - 1);
}

TBOOL APropGenerator::Unk7F13750C()
{
    return !(m_iUnk148 - 1);
}
