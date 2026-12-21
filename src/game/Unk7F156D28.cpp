// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileCrustyBoomerang: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"

class AGenericProjectile : public TObject {
public:
    virtual ~AGenericProjectile();
    static TClass ms_oClass;
};

class AProjectileCrustyBoomerang : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileCrustyBoomerang();

    AProjectileCrustyBoomerang() __asm__("fn_7F156D98");

    TUINT8 m_aUnk[0x33c];
};

TClass *AProjectileCrustyBoomerang::GetClass() const { return &ms_oClass; }
TObject *AProjectileCrustyBoomerang::CreateTObject() { return (TObject *)new AProjectileCrustyBoomerang(); }
TObject *AProjectileCrustyBoomerang::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileCrustyBoomerang(); }
void AProjectileCrustyBoomerang::InitialiseClass() {}
void AProjectileCrustyBoomerang::DeinitialiseClass() {}
TClass AProjectileCrustyBoomerang::ms_oClass("AProjectileCrustyBoomerang", &AGenericProjectile::ms_oClass, AProjectileCrustyBoomerang::CreateTObject, AProjectileCrustyBoomerang::CreateTObjectInPlace,
                       AProjectileCrustyBoomerang::InitialiseClass, AProjectileCrustyBoomerang::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileCrustyBoomerang), 16);

AProjectileCrustyBoomerang::~AProjectileCrustyBoomerang() {}
