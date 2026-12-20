// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileVegieBruteSeedPod: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AProjectileSeedPod : public TObject {
public:
    virtual ~AProjectileSeedPod();
    static TClass ms_oClass;
};

class AProjectileVegieBruteSeedPod : public AProjectileSeedPod {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileVegieBruteSeedPod();

    AProjectileVegieBruteSeedPod() __asm__("fn_7F168718");

    TUINT8 m_aUnk[0x2ec];
};

TClass *AProjectileVegieBruteSeedPod::GetClass() const { return &ms_oClass; }
TObject *AProjectileVegieBruteSeedPod::CreateTObject() { return (TObject *)new AProjectileVegieBruteSeedPod(); }
TObject *AProjectileVegieBruteSeedPod::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileVegieBruteSeedPod(); }
void AProjectileVegieBruteSeedPod::InitialiseClass() {}
void AProjectileVegieBruteSeedPod::DeinitialiseClass() {}
TClass AProjectileVegieBruteSeedPod::ms_oClass("AProjectileVegieBruteSeedPod", &AProjectileSeedPod::ms_oClass, AProjectileVegieBruteSeedPod::CreateTObject, AProjectileVegieBruteSeedPod::CreateTObjectInPlace,
                       AProjectileVegieBruteSeedPod::InitialiseClass, AProjectileVegieBruteSeedPod::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileVegieBruteSeedPod), 16);

AProjectileVegieBruteSeedPod::~AProjectileVegieBruteSeedPod() {}
