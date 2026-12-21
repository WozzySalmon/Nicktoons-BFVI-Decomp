// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileTurretOoze: the TClass object, GetClass, the functions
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

class AProjectileTurretOoze {
    TDECLARE_CLASS();

public:
    AProjectileTurretOoze() __asm__("fn_7F1684F8");

    TUINT8 m_aUnk[0x2ec];
};

TClass *AProjectileTurretOoze::GetClass() const { return &ms_oClass; }
TObject *AProjectileTurretOoze::CreateTObject() { return (TObject *)new AProjectileTurretOoze(); }
TObject *AProjectileTurretOoze::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileTurretOoze(); }
void AProjectileTurretOoze::InitialiseClass() {}
void AProjectileTurretOoze::DeinitialiseClass() {}
TClass AProjectileTurretOoze::ms_oClass("AProjectileTurretOoze", &AProjectileTurretMissile::ms_oClass, AProjectileTurretOoze::CreateTObject, AProjectileTurretOoze::CreateTObjectInPlace,
                       AProjectileTurretOoze::InitialiseClass, AProjectileTurretOoze::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileTurretOoze), 16);
