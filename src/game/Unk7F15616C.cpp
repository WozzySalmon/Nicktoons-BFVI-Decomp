// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileBubble: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AGenericProjectile : public TObject {
public:
    virtual ~AGenericProjectile();
    static TClass ms_oClass;
};

class AProjectileBubble : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileBubble();

    AProjectileBubble() __asm__("fn_7F156590");

    TUINT8 m_aUnk[0x2dc];
};

TClass *AProjectileBubble::GetClass() const { return &ms_oClass; }
TObject *AProjectileBubble::CreateTObject() { return (TObject *)new AProjectileBubble(); }
TObject *AProjectileBubble::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileBubble(); }
void AProjectileBubble::InitialiseClass() {}
void AProjectileBubble::DeinitialiseClass() {}
TClass AProjectileBubble::ms_oClass("AProjectileBubble", &AGenericProjectile::ms_oClass, AProjectileBubble::CreateTObject, AProjectileBubble::CreateTObjectInPlace,
                       AProjectileBubble::InitialiseClass, AProjectileBubble::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileBubble), 16);

AProjectileBubble::~AProjectileBubble() {}
