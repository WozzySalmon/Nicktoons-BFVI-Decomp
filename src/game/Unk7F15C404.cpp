// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGenericProjectile: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AProjectile : public TObject {
public:
    static TClass ms_oClass;
};

class AGenericProjectile;
class TUnk7F15C448Result {
public:
    void *m_pUnk0;
    TUINT8 m_aUnk4[0x2c];
};

class AGenericProjectile : public AProjectile {
    TDECLARE_CLASS();

public:
    virtual void Unk7F15DC34(TUnk7F15C448Result *a_pResult);
    virtual void Unk7F15DC38(TUnk7F15C448Result *a_pResult);
    virtual void Unk7F15DC3C(TUnk7F15C448Result *a_pResult);
    virtual void Unk7F15DC40(TUnk7F15C448Result *a_pResult);
    void Unk7F15D4B8(void *a_pActor) __asm__("fn_7F15D4B8");
    void Unk7F15D494(TUnk7F15C448Result *a_pResult);
    static void Unk7F15D7A8(void *a_pEvent, AGenericProjectile *a_pOwner);

    TUINT8 m_aUnk4[0x68];
    void *m_pUnk6C;
    TUINT8 m_aUnk70[0x270];
};

class TUnk7F15C428 {
public:
    TUnk7F15C428(AGenericProjectile *a_pOwner, TINT a_iUnk8, TINT a_iUnk4);
    virtual ~TUnk7F15C428() {}
    virtual TBOOL Unk7F15C7A4(const void *a_pPos, const void *a_pDir,
                              TUnk7F15C448Result *a_pResult) = 0;

    AGenericProjectile *m_pUnk0;
    TINT m_iUnk4;
    TINT m_iUnk8;
};

class TUnk7F15C758 : public TUnk7F15C428 {
public:
    TUnk7F15C758(AGenericProjectile *a_pOwner, TINT a_iUnk8, TINT a_iUnk4);
    virtual ~TUnk7F15C758();
    virtual TBOOL Unk7F15C7A4(const void *a_pPos, const void *a_pDir,
                              TUnk7F15C448Result *a_pResult) = 0;

    TFLOAT m_fUnk10;
};

class TUnk7F15C568 : public TUnk7F15C428 {
public:
    TUnk7F15C568(AGenericProjectile *a_pOwner, TINT a_iUnk8, TINT a_iUnk4);
    virtual ~TUnk7F15C568();
    virtual TBOOL Unk7F15C7A4(const void *a_pPos, const void *a_pDir,
                              TUnk7F15C448Result *a_pResult) = 0;
};

class TUnk7F15C994 : public TUnk7F15C428 {
public:
    TUnk7F15C994(AGenericProjectile *a_pOwner, TINT a_iUnk8, TINT a_iUnk4);
    virtual ~TUnk7F15C994();
    virtual TBOOL Unk7F15C7A4(const void *a_pPos, const void *a_pDir,
                              TUnk7F15C448Result *a_pResult) = 0;
};

TDEFINE_CLASS_NORUNTIME(AGenericProjectile, AProjectile, 0x0, 1);

void AGenericProjectile::Unk7F15DC34(TUnk7F15C448Result *a_pResult) {}
void AGenericProjectile::Unk7F15DC38(TUnk7F15C448Result *a_pResult) {}
void AGenericProjectile::Unk7F15DC3C(TUnk7F15C448Result *a_pResult) {}
void AGenericProjectile::Unk7F15DC40(TUnk7F15C448Result *a_pResult) {}

void AGenericProjectile::Unk7F15D494(TUnk7F15C448Result *a_pResult)
{
    Unk7F15D4B8(a_pResult->m_pUnk0);
}

void AGenericProjectile::Unk7F15D7A8(void *a_pEvent, AGenericProjectile *a_pOwner)
{
    if (a_pOwner->m_pUnk6C == a_pEvent)
        a_pOwner->m_pUnk6C = TNULL;
}

TUnk7F15C428::TUnk7F15C428(AGenericProjectile *a_pOwner, TINT a_iUnk8, TINT a_iUnk4)
{
    m_pUnk0 = a_pOwner;
    m_iUnk4 = a_iUnk4;
    m_iUnk8 = a_iUnk8;
}

TUnk7F15C758::~TUnk7F15C758() {}
TUnk7F15C568::~TUnk7F15C568() {}
TUnk7F15C994::~TUnk7F15C994() {}
