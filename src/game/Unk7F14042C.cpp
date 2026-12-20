// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupInvulnerability: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APickupSolid {
public:
    static TClass ms_oClass;
};

class APickupInvulnerability {
    TDECLARE_CLASS();

public:
    APickupInvulnerability() __asm__("fn_7F14049C");

    TUINT8 m_aUnk[0x20c];
};

TClass *APickupInvulnerability::GetClass() const { return &ms_oClass; }
TObject *APickupInvulnerability::CreateTObject() { return (TObject *)new APickupInvulnerability(); }
TObject *APickupInvulnerability::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APickupInvulnerability(); }
void APickupInvulnerability::InitialiseClass() {}
void APickupInvulnerability::DeinitialiseClass() {}
TClass APickupInvulnerability::ms_oClass("APickupInvulnerability", &APickupSolid::ms_oClass, APickupInvulnerability::CreateTObject, APickupInvulnerability::CreateTObjectInPlace,
                       APickupInvulnerability::InitialiseClass, APickupInvulnerability::DeinitialiseClass, 0x10000,
                       sizeof(APickupInvulnerability), 16);
