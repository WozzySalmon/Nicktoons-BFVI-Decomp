// Stub written by tools/gen_class_stubs.py: only the registration of
// class APatrick: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APlayerEntity : public TObject {
public:
    virtual ~APlayerEntity();
    void Unk7F0FF594() __asm__("fn_7F0FF594");
    static TClass ms_oClass;
};

class TUnk7F112648Data {
public:
    TUINT8 m_aUnk00[0x04];
    TFLOAT m_fUnk04;
    TUINT8 m_aUnk08[0x48];
    TFLOAT m_fUnk50;
    TUINT8 m_aUnk54[0x58];
    TINT m_iUnkAC;
    TINT m_iUnkB0;
    TUINT8 m_aUnkB4[0x08];
    TFLOAT m_fUnkBC;
    TFLOAT m_fUnkC0;
    TFLOAT m_fUnkC4;
    TFLOAT m_fUnkC8;
    TFLOAT m_fUnkCC;
    TFLOAT m_fUnkD0;
    TINT m_iUnkD4;
    TINT m_iUnkD8;
};

class TUnk7F112648Object {
public:
    TUINT8 m_aUnk[0x14];
    TUnk7F112648Data *m_pUnk14;
};

class TUnk7F165BF8;
class TUnk7F10F4CC;

class APatrick : public APlayerEntity {
    TDECLARE_CLASS();

public:
    virtual ~APatrick();

    APatrick() __asm__("fn_7F111C4C");

    virtual TBOOL Unk7F1125D8(TINT a_iUnk);
    virtual TBOOL Unk7F1125E8(TINT a_iUnk);
    virtual TBOOL Unk7F1125F8(TINT a_iUnk);
    virtual TINT Unk7F112648();
    TFLOAT Unk7F112658();
    TFLOAT Unk7F112668();
    TFLOAT Unk7F112678();
    TFLOAT Unk7F112688();
    TFLOAT Unk7F112698();
    TFLOAT Unk7F1126A8();
    TFLOAT Unk7F1126B8();
    virtual const TINT *Unk7F1126C8();
    virtual const TINT *Unk7F1126D4();
    TINT Unk7F1126E0();
    TBOOL Unk7F1126F0(TINT a_iUnk);
    TFLOAT Unk7F112704();
    virtual TINT Unk7F112714();
    virtual TINT Unk7F112E64();
    virtual TINT Unk7F112F44();
    virtual TINT Unk7F112F4C();

    void Unk7F111CF4();
    void Unk7F111D2C();
    void Unk7F111D74();
    TINT Unk7F112564(TINT a_iUnk);
    TBOOL Unk7F1125A0(TINT a_iUnk);
    TBOOL Unk7F1125BC(TINT a_iUnk);
    TBOOL Unk7F112608();
    TBOOL Unk7F112628();
    TINT Unk7F112E6C(TINT a_iUnk);
    TBOOL Unk7F112E98(TINT a_iUnk);

    TUINT8 m_aUnk[0x74];                // 0x04..0x77
    TUnk7F112648Object *m_pUnk78;       // 0x78
    TUINT8 m_aUnk7C[0x15c - 0x7c];      // 0x7C..0x15B
    TUnk7F165BF8 *m_pUnk15C;            // 0x15C
    TUnk7F10F4CC *m_pUnk160;            // 0x160
    TUINT8 m_aUnk164[0x1c4 - 0x164];    // 0x164..0x1C3
    TINT8 m_iUnk1C4;                    // 0x1C4
    TUINT8 m_aUnk1C5[0x510 - 0x1c5];    // 0x1C5..0x50F
};

class TUnk7F165BF8 {
public:
    TUnk7F165BF8(APatrick *a_pOwner) __asm__("fn_7F165BF8");

    TUINT8 m_aUnk[0x1110];
};

class TUnk7F10F4CC {
public:
    TUnk7F10F4CC(APatrick *a_pOwner) __asm__("fn_7F10F4CC");

    TUINT8 m_aUnk[0x70];
};

class TUnk8013558C {
public:
    void Unk7F10D4F4(APlayerEntity *a_pEntity) __asm__("fn_7F10D4F4");
};

extern TUnk8013558C *lbl_8013558C __asm__("lbl_8013558C");

extern const TINT lbl_80062DE4[] __asm__("lbl_80062DE4");
extern const TINT lbl_80062EC8[] __asm__("lbl_80062EC8");

TClass *APatrick::GetClass() const { return &ms_oClass; }
TObject *APatrick::CreateTObject() { return (TObject *)new APatrick(); }
TObject *APatrick::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APatrick(); }
void APatrick::InitialiseClass() {}
void APatrick::DeinitialiseClass() {}
TClass APatrick::ms_oClass("APatrick", &APlayerEntity::ms_oClass, APatrick::CreateTObject, APatrick::CreateTObjectInPlace,
                       APatrick::InitialiseClass, APatrick::DeinitialiseClass, 0x10000,
                       sizeof(APatrick), 16);

APatrick::~APatrick() {}

TBOOL APatrick::Unk7F1125D8(TINT a_iUnk)
{
    return a_iUnk == 0x2a;
}

TBOOL APatrick::Unk7F1125E8(TINT a_iUnk)
{
    return a_iUnk == 0x2a;
}

TBOOL APatrick::Unk7F1125F8(TINT a_iUnk)
{
    return a_iUnk == 0x2a;
}

TINT APatrick::Unk7F112648()
{
    return m_pUnk78->m_pUnk14->m_iUnkAC;
}

TFLOAT APatrick::Unk7F112658()
{
    return m_pUnk78->m_pUnk14->m_fUnk04;
}

TFLOAT APatrick::Unk7F112668()
{
    return m_pUnk78->m_pUnk14->m_fUnkBC;
}

TFLOAT APatrick::Unk7F112678()
{
    return m_pUnk78->m_pUnk14->m_fUnkC0;
}

TFLOAT APatrick::Unk7F112688()
{
    return m_pUnk78->m_pUnk14->m_fUnkC8;
}

TFLOAT APatrick::Unk7F112698()
{
    return m_pUnk78->m_pUnk14->m_fUnkCC;
}

TFLOAT APatrick::Unk7F1126A8()
{
    return m_pUnk78->m_pUnk14->m_fUnkD0;
}

TFLOAT APatrick::Unk7F1126B8()
{
    return m_pUnk78->m_pUnk14->m_fUnkC4;
}

const TINT *APatrick::Unk7F1126C8()
{
    return lbl_80062DE4;
}

const TINT *APatrick::Unk7F1126D4()
{
    return lbl_80062EC8;
}

TINT APatrick::Unk7F1126E0()
{
    return m_pUnk78->m_pUnk14->m_iUnkB0;
}

TBOOL APatrick::Unk7F1126F0(TINT a_iUnk)
{
    return a_iUnk == 0x20 || a_iUnk == 0x21;
}

TFLOAT APatrick::Unk7F112704()
{
    return m_pUnk78->m_pUnk14->m_fUnk50;
}

TINT APatrick::Unk7F112714()
{
    return 0x20;
}

TINT APatrick::Unk7F112E64()
{
    return 2;
}

TINT APatrick::Unk7F112F44()
{
    return 2;
}

TINT APatrick::Unk7F112F4C()
{
    return 1;
}

void APatrick::Unk7F111CF4()
{
    APlayerEntity::Unk7F0FF594();
    lbl_8013558C->Unk7F10D4F4(this);
}

void APatrick::Unk7F111D2C()
{
    m_pUnk15C = new TUnk7F165BF8(this);
}

void APatrick::Unk7F111D74()
{
    m_pUnk160 = new TUnk7F10F4CC(this);
}

TINT APatrick::Unk7F112564(TINT a_iUnk)
{
    if (m_iUnk1C4 > 3)
        return 0x28;
    if (a_iUnk == 0x22)
        return 0x25;
    if (a_iUnk == 0x25)
        return 0x22;
    return -1;
}

TBOOL APatrick::Unk7F1125A0(TINT a_iUnk)
{
    return a_iUnk == 0x24 || a_iUnk == 0x27;
}

TBOOL APatrick::Unk7F1125BC(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
        return 1;
    }
    return 0;
}

TBOOL APatrick::Unk7F112608()
{
    return m_pUnk78->m_pUnk14->m_iUnkD8 != 0;
}

TBOOL APatrick::Unk7F112628()
{
    return m_pUnk78->m_pUnk14->m_iUnkD4 != 0;
}

TINT APatrick::Unk7F112E6C(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0:
        return 0x4e;
    case 1:
        return 0x4f;
    }
    return -1;
}

TBOOL APatrick::Unk7F112E98(TINT a_iUnk)
{
    return a_iUnk == 0x4e || a_iUnk == 0x4f;
}
