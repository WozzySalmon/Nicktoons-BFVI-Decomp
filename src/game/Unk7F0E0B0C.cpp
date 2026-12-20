// Stub written by tools/gen_class_stubs.py: only the registration of
// class AVolcanicGruntMissile: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ASandGruntMissile : public TObject {
public:
    virtual ~ASandGruntMissile();
    static TClass ms_oClass;
};

class AVolcanicGruntMissile : public ASandGruntMissile {
    TDECLARE_CLASS();

public:
    virtual ~AVolcanicGruntMissile();

    AVolcanicGruntMissile() __asm__("fn_7F0E0F38");

    TUINT8 m_aUnk[0x22c];
};

TClass *AVolcanicGruntMissile::GetClass() const { return &ms_oClass; }
TObject *AVolcanicGruntMissile::CreateTObject() { return (TObject *)new AVolcanicGruntMissile(); }
TObject *AVolcanicGruntMissile::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AVolcanicGruntMissile(); }
void AVolcanicGruntMissile::InitialiseClass() {}
void AVolcanicGruntMissile::DeinitialiseClass() {}
TClass AVolcanicGruntMissile::ms_oClass("AVolcanicGruntMissile", &ASandGruntMissile::ms_oClass, AVolcanicGruntMissile::CreateTObject, AVolcanicGruntMissile::CreateTObjectInPlace,
                       AVolcanicGruntMissile::InitialiseClass, AVolcanicGruntMissile::DeinitialiseClass, 0x10000,
                       sizeof(AVolcanicGruntMissile), 16);

AVolcanicGruntMissile::~AVolcanicGruntMissile() {}
