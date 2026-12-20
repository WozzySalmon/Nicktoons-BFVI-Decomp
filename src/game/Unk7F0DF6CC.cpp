// Stub written by tools/gen_class_stubs.py: only the registration of
// class AVolcanicGruntMelee: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ASandGruntMelee : public TObject {
public:
    virtual ~ASandGruntMelee();
    static TClass ms_oClass;
};

class AVolcanicGruntMelee : public ASandGruntMelee {
    TDECLARE_CLASS();

public:
    virtual ~AVolcanicGruntMelee();

    AVolcanicGruntMelee() __asm__("fn_7F0E06E8");

    TUINT8 m_aUnk[0x22c];
};

TClass *AVolcanicGruntMelee::GetClass() const { return &ms_oClass; }
TObject *AVolcanicGruntMelee::CreateTObject() { return (TObject *)new AVolcanicGruntMelee(); }
TObject *AVolcanicGruntMelee::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AVolcanicGruntMelee(); }
void AVolcanicGruntMelee::InitialiseClass() {}
void AVolcanicGruntMelee::DeinitialiseClass() {}
TClass AVolcanicGruntMelee::ms_oClass("AVolcanicGruntMelee", &ASandGruntMelee::ms_oClass, AVolcanicGruntMelee::CreateTObject, AVolcanicGruntMelee::CreateTObjectInPlace,
                       AVolcanicGruntMelee::InitialiseClass, AVolcanicGruntMelee::DeinitialiseClass, 0x10000,
                       sizeof(AVolcanicGruntMelee), 16);

AVolcanicGruntMelee::~AVolcanicGruntMelee() {}
