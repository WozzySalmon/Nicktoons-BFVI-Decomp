// Stub written by tools/gen_class_stubs.py: only the registration of
// class APatrick: the TClass object, GetClass, the functions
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

class APatrick : public APlayerEntity {
    TDECLARE_CLASS();

public:
    virtual ~APatrick();

    APatrick() __asm__("fn_7F111C4C");

    TUINT8 m_aUnk[0x50c];
};

TClass *APatrick::GetClass() const { return &ms_oClass; }
TObject *APatrick::CreateTObject() { return (TObject *)new APatrick(); }
TObject *APatrick::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APatrick(); }
void APatrick::InitialiseClass() {}
void APatrick::DeinitialiseClass() {}
TClass APatrick::ms_oClass("APatrick", &APlayerEntity::ms_oClass, APatrick::CreateTObject, APatrick::CreateTObjectInPlace,
                       APatrick::InitialiseClass, APatrick::DeinitialiseClass, 0x10000,
                       sizeof(APatrick), 16);

APatrick::~APatrick() {}
