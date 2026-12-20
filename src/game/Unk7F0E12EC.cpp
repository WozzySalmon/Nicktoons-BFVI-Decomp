// Stub written by tools/gen_class_stubs.py: only the registration of
// class AInsectGuard: the TClass object, GetClass, the functions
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

class AInsectGuard : public AEnemy {
    TDECLARE_CLASS();

public:
    virtual ~AInsectGuard();

    AInsectGuard() __asm__("fn_7F0E1718");

    TUINT8 m_aUnk[0x1ec];
};

TClass *AInsectGuard::GetClass() const { return &ms_oClass; }
TObject *AInsectGuard::CreateTObject() { return (TObject *)new AInsectGuard(); }
TObject *AInsectGuard::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AInsectGuard(); }
void AInsectGuard::InitialiseClass() {}
void AInsectGuard::DeinitialiseClass() {}
TClass AInsectGuard::ms_oClass("AInsectGuard", &AEnemy::ms_oClass, AInsectGuard::CreateTObject, AInsectGuard::CreateTObjectInPlace,
                       AInsectGuard::InitialiseClass, AInsectGuard::DeinitialiseClass, 0x10000,
                       sizeof(AInsectGuard), 16);

AInsectGuard::~AInsectGuard() {}
