// Stub written by tools/gen_class_stubs.py: only the registration of
// class A2GUIMaterial: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TMaterial : public TObject {
public:
    virtual ~TMaterial();
    static TClass ms_oClass;
};

class A2GUIMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    virtual ~A2GUIMaterial();

    A2GUIMaterial() __asm__("fn_7F074BC4");

    TUINT8 m_aUnk[0x4c];
};

TClass *A2GUIMaterial::GetClass() const { return &ms_oClass; }
TObject *A2GUIMaterial::CreateTObject() { return (TObject *)new A2GUIMaterial(); }
TObject *A2GUIMaterial::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) A2GUIMaterial(); }
void A2GUIMaterial::InitialiseClass() {}
void A2GUIMaterial::DeinitialiseClass() {}
TClass A2GUIMaterial::ms_oClass("A2GUIMaterial", &TMaterial::ms_oClass, A2GUIMaterial::CreateTObject, A2GUIMaterial::CreateTObjectInPlace,
                       A2GUIMaterial::InitialiseClass, A2GUIMaterial::DeinitialiseClass, 0x10000,
                       sizeof(A2GUIMaterial), 4);

A2GUIMaterial::~A2GUIMaterial() {}
