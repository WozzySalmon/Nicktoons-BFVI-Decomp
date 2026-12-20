// Stub written by tools/gen_class_stubs.py: only the registration of
// class AEnemyWrapper: the TClass object, GetClass, the functions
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

class AEnemyWrapper : public ABaseEntity {
    TDECLARE_CLASS();

public:
    virtual ~AEnemyWrapper();

    AEnemyWrapper() __asm__("fn_7F0E7900");

    TUINT8 m_aUnk[0xac];
};

TClass *AEnemyWrapper::GetClass() const { return &ms_oClass; }
TObject *AEnemyWrapper::CreateTObject() { return (TObject *)new AEnemyWrapper(); }
TObject *AEnemyWrapper::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AEnemyWrapper(); }
void AEnemyWrapper::InitialiseClass() {}
void AEnemyWrapper::DeinitialiseClass() {}
TClass AEnemyWrapper::ms_oClass("AEnemyWrapper", &ABaseEntity::ms_oClass, AEnemyWrapper::CreateTObject, AEnemyWrapper::CreateTObjectInPlace,
                       AEnemyWrapper::InitialiseClass, AEnemyWrapper::DeinitialiseClass, 0x10000,
                       sizeof(AEnemyWrapper), 16);

AEnemyWrapper::~AEnemyWrapper() {}
