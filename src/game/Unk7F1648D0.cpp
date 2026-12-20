// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileOozeSpit: the TClass object, GetClass, the functions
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

class AProjectileOozeSpit : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileOozeSpit();

    AProjectileOozeSpit() __asm__("fn_7F167D98");

    TUINT8 m_aUnk[0x2dc];
};

TClass *AProjectileOozeSpit::GetClass() const { return &ms_oClass; }
TObject *AProjectileOozeSpit::CreateTObject() { return (TObject *)new AProjectileOozeSpit(); }
TObject *AProjectileOozeSpit::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileOozeSpit(); }
void AProjectileOozeSpit::InitialiseClass() {}
void AProjectileOozeSpit::DeinitialiseClass() {}
TClass AProjectileOozeSpit::ms_oClass("AProjectileOozeSpit", &AGenericProjectile::ms_oClass, AProjectileOozeSpit::CreateTObject, AProjectileOozeSpit::CreateTObjectInPlace,
                       AProjectileOozeSpit::InitialiseClass, AProjectileOozeSpit::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileOozeSpit), 16);

AProjectileOozeSpit::~AProjectileOozeSpit() {}
