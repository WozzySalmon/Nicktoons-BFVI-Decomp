// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileEctoBolt: the TClass object, GetClass, the functions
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

class AProjectileEctoBolt : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileEctoBolt();

    AProjectileEctoBolt() __asm__("fn_7F157CF8");

    TUINT8 m_aUnk[0x2dc];
};

TClass *AProjectileEctoBolt::GetClass() const { return &ms_oClass; }
TObject *AProjectileEctoBolt::CreateTObject() { return (TObject *)new AProjectileEctoBolt(); }
TObject *AProjectileEctoBolt::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileEctoBolt(); }
void AProjectileEctoBolt::InitialiseClass() {}
void AProjectileEctoBolt::DeinitialiseClass() {}
TClass AProjectileEctoBolt::ms_oClass("AProjectileEctoBolt", &AGenericProjectile::ms_oClass, AProjectileEctoBolt::CreateTObject, AProjectileEctoBolt::CreateTObjectInPlace,
                       AProjectileEctoBolt::InitialiseClass, AProjectileEctoBolt::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileEctoBolt), 16);

AProjectileEctoBolt::~AProjectileEctoBolt() {}
