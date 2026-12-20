// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAmbientSound: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ABaseEntity : public TObject {
public:
    virtual ~ABaseEntity();
    static TClass ms_oClass;
};

class AAmbientSound : public ABaseEntity {
    TDECLARE_CLASS();

public:
    virtual ~AAmbientSound();

    AAmbientSound() __asm__("fn_7F1458BC");

    TUINT8 m_aUnk[0x9c];
};

TClass *AAmbientSound::GetClass() const { return &ms_oClass; }
TObject *AAmbientSound::CreateTObject() { return (TObject *)new AAmbientSound(); }
TObject *AAmbientSound::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAmbientSound(); }
void AAmbientSound::InitialiseClass() {}
void AAmbientSound::DeinitialiseClass() {}
TClass AAmbientSound::ms_oClass("AAmbientSound", &ABaseEntity::ms_oClass, AAmbientSound::CreateTObject, AAmbientSound::CreateTObjectInPlace,
                       AAmbientSound::InitialiseClass, AAmbientSound::DeinitialiseClass, 0x0,
                       sizeof(AAmbientSound), 16);

AAmbientSound::~AAmbientSound() {}
