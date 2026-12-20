// Stub written by tools/gen_class_stubs.py: only the registration of
// class ADanny: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APlayerEntity : public TObject {
public:
    virtual ~APlayerEntity();
    static TClass ms_oClass;
};

class ADanny : public APlayerEntity {
    TDECLARE_CLASS();

public:
    virtual ~ADanny();

    ADanny() __asm__("fn_7F110F1C");

    TUINT8 m_aUnk[0x4ec];
};

TClass *ADanny::GetClass() const { return &ms_oClass; }
TObject *ADanny::CreateTObject() { return (TObject *)new ADanny(); }
TObject *ADanny::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ADanny(); }
void ADanny::InitialiseClass() {}
void ADanny::DeinitialiseClass() {}
TClass ADanny::ms_oClass("ADanny", &APlayerEntity::ms_oClass, ADanny::CreateTObject, ADanny::CreateTObjectInPlace,
                       ADanny::InitialiseClass, ADanny::DeinitialiseClass, 0x0,
                       sizeof(ADanny), 16);

ADanny::~ADanny() {}
