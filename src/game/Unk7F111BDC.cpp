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
    TUINT8 m_aUnk[0xac];
    TINT m_iUnkAC;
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
    virtual const TINT *Unk7F1126C8();
    virtual const TINT *Unk7F1126D4();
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

const TINT *APatrick::Unk7F1126C8()
{
    return lbl_80062DE4;
}

const TINT *APatrick::Unk7F1126D4()
{
    return lbl_80062EC8;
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
