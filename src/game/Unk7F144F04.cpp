// Stub written by tools/gen_class_stubs.py: only the registration of
// class APointLight: the TClass object, GetClass, the functions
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

class APointLight : public ALight {
    TDECLARE_CLASS();

public:
    virtual ~APointLight();

    APointLight() __asm__("fn_7F145198");

    TUINT8 m_aUnk[0xac];
};

TClass *APointLight::GetClass() const { return &ms_oClass; }
TObject *APointLight::CreateTObject() { return (TObject *)new APointLight(); }
TObject *APointLight::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APointLight(); }
void APointLight::InitialiseClass() {}
void APointLight::DeinitialiseClass() {}
TClass APointLight::ms_oClass("APointLight", &ALight::ms_oClass, APointLight::CreateTObject, APointLight::CreateTObjectInPlace,
                       APointLight::InitialiseClass, APointLight::DeinitialiseClass, 0x0,
                       sizeof(APointLight), 16);

APointLight::~APointLight() {}
