// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileTurretCrystal: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"

class AProjectileTurretMissile {
public:
    static TClass ms_oClass;
};

class AProjectileTurretCrystal {
    TDECLARE_CLASS();

public:
    AProjectileTurretCrystal() __asm__("fn_7F168108");

    TUINT8 m_aUnk[0x2ec];
};

TClass *AProjectileTurretCrystal::GetClass() const { return &ms_oClass; }
TObject *AProjectileTurretCrystal::CreateTObject() { return (TObject *)new AProjectileTurretCrystal(); }
TObject *AProjectileTurretCrystal::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileTurretCrystal(); }
void AProjectileTurretCrystal::InitialiseClass() {}
void AProjectileTurretCrystal::DeinitialiseClass() {}
TClass AProjectileTurretCrystal::ms_oClass("AProjectileTurretCrystal", &AProjectileTurretMissile::ms_oClass, AProjectileTurretCrystal::CreateTObject, AProjectileTurretCrystal::CreateTObjectInPlace,
                       AProjectileTurretCrystal::InitialiseClass, AProjectileTurretCrystal::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileTurretCrystal), 16);
