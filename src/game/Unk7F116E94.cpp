// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASam: the TClass object, GetClass, the functions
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

class ASam : public APlayerEntity {
    TDECLARE_CLASS();

public:
    virtual ~ASam();

    ASam() __asm__("fn_7F116F04");

    TUINT8 m_aUnk[0x4fc];
};

TClass *ASam::GetClass() const { return &ms_oClass; }
TObject *ASam::CreateTObject() { return (TObject *)new ASam(); }
TObject *ASam::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASam(); }
void ASam::InitialiseClass() {}
void ASam::DeinitialiseClass() {}
TClass ASam::ms_oClass("ASam", &APlayerEntity::ms_oClass, ASam::CreateTObject, ASam::CreateTObjectInPlace,
                       ASam::InitialiseClass, ASam::DeinitialiseClass, 0x10000,
                       sizeof(ASam), 16);

ASam::~ASam() {}
