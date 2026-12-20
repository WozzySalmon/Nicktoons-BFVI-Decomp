// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASandMonster: the TClass object, GetClass, the functions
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

class ASandMonster {
    TDECLARE_CLASS();

public:
    ASandMonster() __asm__("fn_7F0D791C");

    TUINT8 m_aUnk[0x31c];
};

TClass *ASandMonster::GetClass() const { return &ms_oClass; }
TObject *ASandMonster::CreateTObject() { return (TObject *)new ASandMonster(); }
TObject *ASandMonster::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASandMonster(); }
void ASandMonster::InitialiseClass() {}
void ASandMonster::DeinitialiseClass() {}
TClass ASandMonster::ms_oClass("ASandMonster", &ASandGrunt::ms_oClass, ASandMonster::CreateTObject, ASandMonster::CreateTObjectInPlace,
                       ASandMonster::InitialiseClass, ASandMonster::DeinitialiseClass, 0x10000,
                       sizeof(ASandMonster), 16);
