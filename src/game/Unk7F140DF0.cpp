// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWildBoar: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemy : public TObject {
public:
    virtual ~AEnemy();
    static TClass ms_oClass;
};

struct TUnk7F140DF0Sub {
    TUINT8 m_aUnk00[0x4];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TUINT8 m_aUnk0C[0x4];
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TFLOAT m_fUnk20;
};

struct TUnk7F140DF0Ref {
    TUINT8 m_aUnk00[0x14];
    TUnk7F140DF0Sub *m_pUnk14;
};

class AWildBoar : public AEnemy {
    TDECLARE_CLASS();

public:
    virtual ~AWildBoar();
    virtual TINT Unk7F141928();
    virtual TINT Unk7F141938();
    virtual TFLOAT Unk7F1419A8();
    virtual TINT Unk7F1419B8();
    virtual TFLOAT Unk7F1419C0();
    virtual TFLOAT Unk7F1419D0();
    virtual TFLOAT Unk7F1419E0();
    virtual TINT Unk7F141F84();
    virtual TINT Unk7F142230();
    virtual TINT Unk7F142238();

    AWildBoar() __asm__("fn_7F141674");

    TUINT8 m_aUnk04[0x74];
    TUnk7F140DF0Ref *m_pUnk78;
    TUINT8 m_aUnk7C[0x194];
};

TClass *AWildBoar::GetClass() const { return &ms_oClass; }
TObject *AWildBoar::CreateTObject() { return (TObject *)new AWildBoar(); }
TObject *AWildBoar::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWildBoar(); }
void AWildBoar::InitialiseClass() {}
void AWildBoar::DeinitialiseClass() {}
TClass AWildBoar::ms_oClass("AWildBoar", &AEnemy::ms_oClass, AWildBoar::CreateTObject, AWildBoar::CreateTObjectInPlace,
                       AWildBoar::InitialiseClass, AWildBoar::DeinitialiseClass, 0x10000,
                       sizeof(AWildBoar), 16);

AWildBoar::~AWildBoar() {}

TINT AWildBoar::Unk7F141928()
{
    return m_pUnk78->m_pUnk14->m_iUnk04;
}

TINT AWildBoar::Unk7F141938()
{
    return m_pUnk78->m_pUnk14->m_iUnk08;
}

TFLOAT AWildBoar::Unk7F1419A8()
{
    return m_pUnk78->m_pUnk14->m_fUnk10;
}

TINT AWildBoar::Unk7F1419B8()
{
    return 0;
}

TFLOAT AWildBoar::Unk7F1419C0()
{
    return m_pUnk78->m_pUnk14->m_fUnk20;
}

TFLOAT AWildBoar::Unk7F1419D0()
{
    return m_pUnk78->m_pUnk14->m_fUnk14;
}

TFLOAT AWildBoar::Unk7F1419E0()
{
    return 0.0f;
}

TINT AWildBoar::Unk7F141F84()
{
    return 1;
}

TINT AWildBoar::Unk7F142230()
{
    return 0;
}

TINT AWildBoar::Unk7F142238()
{
    return 0x16;
}
