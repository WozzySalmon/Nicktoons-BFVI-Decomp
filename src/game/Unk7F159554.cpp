// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileRipZipper: the TClass object, GetClass, the functions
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

class AProjectileRipZipper : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileRipZipper();

    AProjectileRipZipper() __asm__("fn_7F1595C4");

    TUINT8 m_aUnk[0x2dc];
};

TClass *AProjectileRipZipper::GetClass() const { return &ms_oClass; }
TObject *AProjectileRipZipper::CreateTObject() { return (TObject *)new AProjectileRipZipper(); }
TObject *AProjectileRipZipper::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileRipZipper(); }
void AProjectileRipZipper::InitialiseClass() {}
void AProjectileRipZipper::DeinitialiseClass() {}
TClass AProjectileRipZipper::ms_oClass("AProjectileRipZipper", &AGenericProjectile::ms_oClass, AProjectileRipZipper::CreateTObject, AProjectileRipZipper::CreateTObjectInPlace,
                       AProjectileRipZipper::InitialiseClass, AProjectileRipZipper::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileRipZipper), 16);

AProjectileRipZipper::~AProjectileRipZipper() {}
