// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProjectileOozeGroundEruption: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AProjectileGroundEruption : public TObject {
public:
    static TClass ms_oClass;
    AProjectileGroundEruption(const char *a_pcName, int a_iType) __asm__("fn_7F1582AC");
    virtual ~AProjectileGroundEruption();
    virtual void fn_7F1583F4() __asm__("fn_7F1583F4");
    virtual void fn_7F158508() __asm__("fn_7F158508");
    virtual void fn_7F158444() __asm__("fn_7F158444");
    virtual void fn_7F15DC34() __asm__("Unk7F15DC34__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void fn_7F15DC38() __asm__("Unk7F15DC38__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void fn_7F1588B8() __asm__("fn_7F1588B8");
    virtual void fn_7F15DC40() __asm__("Unk7F15DC40__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void fn_7F15D5C0() __asm__("fn_7F15D5C0");
};

class AProjectileOozeGroundEruption : public AProjectileGroundEruption {
    TDECLARE_CLASS();

public:
    AProjectileOozeGroundEruption();

    TUINT8 m_aUnk[0x70c];
};

TClass *AProjectileOozeGroundEruption::GetClass() const { return &ms_oClass; }
TObject *AProjectileOozeGroundEruption::CreateTObject() { return (TObject *)new AProjectileOozeGroundEruption(); }
TObject *AProjectileOozeGroundEruption::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AProjectileOozeGroundEruption(); }
void AProjectileOozeGroundEruption::InitialiseClass() {}
void AProjectileOozeGroundEruption::DeinitialiseClass() {}
TClass AProjectileOozeGroundEruption::ms_oClass("AProjectileOozeGroundEruption", &AProjectileGroundEruption::ms_oClass, AProjectileOozeGroundEruption::CreateTObject, AProjectileOozeGroundEruption::CreateTObjectInPlace,
                       AProjectileOozeGroundEruption::InitialiseClass, AProjectileOozeGroundEruption::DeinitialiseClass, 0x10000,
                       sizeof(AProjectileOozeGroundEruption), 16);

AProjectileOozeGroundEruption::AProjectileOozeGroundEruption()
    : AProjectileGroundEruption("FXC_TurfGruntMelee", 19)
{
}
