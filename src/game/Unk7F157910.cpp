// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileDebris: the TClass object, GetClass, the functions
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

class AProjectileDebris : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileDebris();

    AProjectileDebris() __asm__("fn_7F157980");

    TUINT8 m_aUnk[0x2fc];
};

TClass *AProjectileDebris::GetClass() const { return &ms_oClass; }
TObject *AProjectileDebris::CreateTObject() { return (TObject *)new AProjectileDebris(); }
TObject *AProjectileDebris::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileDebris(); }
void AProjectileDebris::InitialiseClass() {}
void AProjectileDebris::DeinitialiseClass() {}
TClass AProjectileDebris::ms_oClass("AProjectileDebris", &AGenericProjectile::ms_oClass, AProjectileDebris::CreateTObject, AProjectileDebris::CreateTObjectInPlace,
                       AProjectileDebris::InitialiseClass, AProjectileDebris::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileDebris), 16);

AProjectileDebris::~AProjectileDebris() {}
