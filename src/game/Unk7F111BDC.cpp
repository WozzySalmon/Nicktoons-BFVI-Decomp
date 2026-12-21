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

    TUINT8 m_aUnk[0x74];                // 0x04..0x77
    TUnk7F112648Object *m_pUnk78;       // 0x78
    TUINT8 m_aUnk7C[0x50c - 0x74 - 4];  // 0x7C..0x50F
};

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
