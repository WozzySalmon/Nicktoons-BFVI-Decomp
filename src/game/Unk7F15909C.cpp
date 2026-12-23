// Registers class AProjectileOozeGroundEruption.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"

class AProjectileGroundEruption : public TObject {
public:
    static TClass ms_oClass;
    AProjectileGroundEruption(const char *a_pcName, int a_iType) __asm__("__25AProjectileGroundEruptionPCci");
    virtual ~AProjectileGroundEruption();
    virtual void fn_7F1583F4() __asm__("Unk03__25AProjectileGroundEruptionPv");
    virtual void fn_7F158508() __asm__("Unk04__25AProjectileGroundEruptionf");
    virtual void fn_7F158444() __asm__("Unk05__25AProjectileGroundEruptioni");
    virtual void fn_7F15DC34() __asm__("Unk7F15DC34__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void fn_7F15DC38() __asm__("Unk7F15DC38__18AGenericProjectileP18TUnk7F15C448Result");
    virtual void fn_7F1588B8() __asm__("Unk08__25AProjectileGroundEruptionPv");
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
