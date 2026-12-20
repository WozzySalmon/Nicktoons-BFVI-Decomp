// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASandGruntMelee: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ASandGrunt {
public:
    static TClass ms_oClass;
};

class ASandGruntMelee {
    TDECLARE_CLASS();

public:
    ASandGruntMelee() __asm__("fn_7F0DAF14");

    TUINT8 m_aUnk[0x22c];
};

TClass *ASandGruntMelee::GetClass() const { return &ms_oClass; }
TObject *ASandGruntMelee::CreateTObject() { return (TObject *)new ASandGruntMelee(); }
TObject *ASandGruntMelee::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASandGruntMelee(); }
void ASandGruntMelee::InitialiseClass() {}
void ASandGruntMelee::DeinitialiseClass() {}
TClass ASandGruntMelee::ms_oClass("ASandGruntMelee", &ASandGrunt::ms_oClass, ASandGruntMelee::CreateTObject, ASandGruntMelee::CreateTObjectInPlace,
                       ASandGruntMelee::InitialiseClass, ASandGruntMelee::DeinitialiseClass, 0x10000,
                       sizeof(ASandGruntMelee), 16);
