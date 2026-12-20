// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileWandaStar: the TClass object, GetClass, the functions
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

class AProjectileWandaStar : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileWandaStar();

    AProjectileWandaStar() __asm__("fn_7F15C184");

    TUINT8 m_aUnk[0x2dc];
};

TClass *AProjectileWandaStar::GetClass() const { return &ms_oClass; }
TObject *AProjectileWandaStar::CreateTObject() { return (TObject *)new AProjectileWandaStar(); }
TObject *AProjectileWandaStar::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileWandaStar(); }
void AProjectileWandaStar::InitialiseClass() {}
void AProjectileWandaStar::DeinitialiseClass() {}
TClass AProjectileWandaStar::ms_oClass("AProjectileWandaStar", &AGenericProjectile::ms_oClass, AProjectileWandaStar::CreateTObject, AProjectileWandaStar::CreateTObjectInPlace,
                       AProjectileWandaStar::InitialiseClass, AProjectileWandaStar::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileWandaStar), 16);

AProjectileWandaStar::~AProjectileWandaStar() {}
