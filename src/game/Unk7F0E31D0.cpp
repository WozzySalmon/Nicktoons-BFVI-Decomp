// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACrustyArmoured: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemy {
public:
    static TClass ms_oClass;
};

class ACrustyArmoured {
    TDECLARE_CLASS();

public:
    ACrustyArmoured() __asm__("fn_7F0E3714");

    TUINT8 m_aUnk[0x24c];
};

TClass *ACrustyArmoured::GetClass() const { return &ms_oClass; }
TObject *ACrustyArmoured::CreateTObject() { return (TObject *)new ACrustyArmoured(); }
TObject *ACrustyArmoured::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ACrustyArmoured(); }
void ACrustyArmoured::InitialiseClass() {}
void ACrustyArmoured::DeinitialiseClass() {}
TClass ACrustyArmoured::ms_oClass("ACrustyArmoured", &AEnemy::ms_oClass, ACrustyArmoured::CreateTObject, ACrustyArmoured::CreateTObjectInPlace,
                       ACrustyArmoured::InitialiseClass, ACrustyArmoured::DeinitialiseClass, 0x10000,
                       sizeof(ACrustyArmoured), 16);
