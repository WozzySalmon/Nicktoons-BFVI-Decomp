// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAmbientLight: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ALight : public TObject {
public:
    virtual ~ALight();
    static TClass ms_oClass;
};

class AAmbientLight : public ALight {
    TDECLARE_CLASS();

public:
    virtual ~AAmbientLight();

    AAmbientLight() __asm__("fn_7F1441B8");

    TUINT8 m_aUnk[0xac];
};

TClass *AAmbientLight::GetClass() const { return &ms_oClass; }
TObject *AAmbientLight::CreateTObject() { return (TObject *)new AAmbientLight(); }
TObject *AAmbientLight::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAmbientLight(); }
void AAmbientLight::InitialiseClass() {}
void AAmbientLight::DeinitialiseClass() {}
TClass AAmbientLight::ms_oClass("AAmbientLight", &ALight::ms_oClass, AAmbientLight::CreateTObject, AAmbientLight::CreateTObjectInPlace,
                       AAmbientLight::InitialiseClass, AAmbientLight::DeinitialiseClass, 0x0,
                       sizeof(AAmbientLight), 16);

AAmbientLight::~AAmbientLight() {}
