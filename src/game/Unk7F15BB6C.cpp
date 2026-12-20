// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileVortexOozeBall: the TClass object, GetClass, the functions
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

class AProjectileVortexOozeBall : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileVortexOozeBall();

    AProjectileVortexOozeBall() __asm__("fn_7F15BBDC");

    TUINT8 m_aUnk[0x2ec];
};

TClass *AProjectileVortexOozeBall::GetClass() const { return &ms_oClass; }
TObject *AProjectileVortexOozeBall::CreateTObject() { return (TObject *)new AProjectileVortexOozeBall(); }
TObject *AProjectileVortexOozeBall::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileVortexOozeBall(); }
void AProjectileVortexOozeBall::InitialiseClass() {}
void AProjectileVortexOozeBall::DeinitialiseClass() {}
TClass AProjectileVortexOozeBall::ms_oClass("AProjectileVortexOozeBall", &AGenericProjectile::ms_oClass, AProjectileVortexOozeBall::CreateTObject, AProjectileVortexOozeBall::CreateTObjectInPlace,
                       AProjectileVortexOozeBall::InitialiseClass, AProjectileVortexOozeBall::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileVortexOozeBall), 16);

AProjectileVortexOozeBall::~AProjectileVortexOozeBall() {}
