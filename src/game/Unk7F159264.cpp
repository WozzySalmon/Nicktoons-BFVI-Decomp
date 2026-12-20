// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectilePeeler: the TClass object, GetClass, the functions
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

class AProjectilePeeler : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectilePeeler();

    AProjectilePeeler() __asm__("fn_7F1592D4");

    TUINT8 m_aUnk[0x2dc];
};

TClass *AProjectilePeeler::GetClass() const { return &ms_oClass; }
TObject *AProjectilePeeler::CreateTObject() { return (TObject *)new AProjectilePeeler(); }
TObject *AProjectilePeeler::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectilePeeler(); }
void AProjectilePeeler::InitialiseClass() {}
void AProjectilePeeler::DeinitialiseClass() {}
TClass AProjectilePeeler::ms_oClass("AProjectilePeeler", &AGenericProjectile::ms_oClass, AProjectilePeeler::CreateTObject, AProjectilePeeler::CreateTObjectInPlace,
                       AProjectilePeeler::InitialiseClass, AProjectilePeeler::DeinitialiseClass, 0x10000,
                       sizeof(AProjectilePeeler), 16);

AProjectilePeeler::~AProjectilePeeler() {}
