// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileSavageCabbageOoze: the TClass object, GetClass, the functions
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

class AProjectileSavageCabbageOoze : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileSavageCabbageOoze();

    AProjectileSavageCabbageOoze() __asm__("fn_7F15A7BC");

    TUINT8 m_aUnk[0x2ec];
};

TClass *AProjectileSavageCabbageOoze::GetClass() const { return &ms_oClass; }
TObject *AProjectileSavageCabbageOoze::CreateTObject() { return (TObject *)new AProjectileSavageCabbageOoze(); }
TObject *AProjectileSavageCabbageOoze::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileSavageCabbageOoze(); }
void AProjectileSavageCabbageOoze::InitialiseClass() {}
void AProjectileSavageCabbageOoze::DeinitialiseClass() {}
TClass AProjectileSavageCabbageOoze::ms_oClass("AProjectileSavageCabbageOoze", &AGenericProjectile::ms_oClass, AProjectileSavageCabbageOoze::CreateTObject, AProjectileSavageCabbageOoze::CreateTObjectInPlace,
                       AProjectileSavageCabbageOoze::InitialiseClass, AProjectileSavageCabbageOoze::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileSavageCabbageOoze), 16);

AProjectileSavageCabbageOoze::~AProjectileSavageCabbageOoze() {}
