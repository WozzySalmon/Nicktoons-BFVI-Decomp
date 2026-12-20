// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFuriousFlora: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemy : public TObject {
public:
    virtual ~AEnemy();
    static TClass ms_oClass;
};

class AFuriousFlora : public AEnemy {
    TDECLARE_CLASS();

public:
    virtual ~AFuriousFlora();

    AFuriousFlora() __asm__("fn_7F0E2444");

    TUINT8 m_aUnk[0x1fc];
};

TClass *AFuriousFlora::GetClass() const { return &ms_oClass; }
TObject *AFuriousFlora::CreateTObject() { return (TObject *)new AFuriousFlora(); }
TObject *AFuriousFlora::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AFuriousFlora(); }
void AFuriousFlora::InitialiseClass() {}
void AFuriousFlora::DeinitialiseClass() {}
TClass AFuriousFlora::ms_oClass("AFuriousFlora", &AEnemy::ms_oClass, AFuriousFlora::CreateTObject, AFuriousFlora::CreateTObjectInPlace,
                       AFuriousFlora::InitialiseClass, AFuriousFlora::DeinitialiseClass, 0x10000,
                       sizeof(AFuriousFlora), 16);

AFuriousFlora::~AFuriousFlora() {}
