// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGreatCarapaceBack: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ABaseEntity {
public:
    static TClass ms_oClass;
};

class AGreatCarapaceBack {
    TDECLARE_CLASS();

public:
    AGreatCarapaceBack() __asm__("fn_7F0ECFC0");

    TUINT8 m_aUnk[0x10c];
};

TClass *AGreatCarapaceBack::GetClass() const { return &ms_oClass; }
TObject *AGreatCarapaceBack::CreateTObject() { return (TObject *)new AGreatCarapaceBack(); }
TObject *AGreatCarapaceBack::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGreatCarapaceBack(); }
void AGreatCarapaceBack::InitialiseClass() {}
void AGreatCarapaceBack::DeinitialiseClass() {}
TClass AGreatCarapaceBack::ms_oClass("AGreatCarapaceBack", &ABaseEntity::ms_oClass, AGreatCarapaceBack::CreateTObject, AGreatCarapaceBack::CreateTObjectInPlace,
                       AGreatCarapaceBack::InitialiseClass, AGreatCarapaceBack::DeinitialiseClass, 0x10000,
                       sizeof(AGreatCarapaceBack), 16);
