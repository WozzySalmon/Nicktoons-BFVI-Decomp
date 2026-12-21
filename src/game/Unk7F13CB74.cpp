// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupParrotFeather: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TRandom.h"
#include "toshi/TSingleton.h"
#include "toshi/TVector4.h"

class APickupSolid {
public:
    static TClass ms_oClass;
};

class ARandom : public TObject, public TSingleton<ARandom> {
public:
    TRandom m_oRandom;
};

extern ARandom *lbl_801350B8;

class APickupParrotFeather {
    TDECLARE_CLASS();

public:
    APickupParrotFeather() __asm__("fn_7F13CE8C");
    void Unk7F13C7E8() __asm__("fn_7F13C7E8");
    virtual void Unk7F13D100();

    TUINT8 m_aUnk[0x160];
    TFLOAT m_fUnk160;
    TFLOAT m_fUnk164;
    TUINT8 m_aUnk168[0x14];
};

TClass *APickupParrotFeather::GetClass() const { return &ms_oClass; }
TObject *APickupParrotFeather::CreateTObject() { return (TObject *)new APickupParrotFeather(); }
TObject *APickupParrotFeather::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APickupParrotFeather(); }
void APickupParrotFeather::InitialiseClass() {}
void APickupParrotFeather::DeinitialiseClass() {}
TClass APickupParrotFeather::ms_oClass("APickupParrotFeather", &APickupSolid::ms_oClass, APickupParrotFeather::CreateTObject, APickupParrotFeather::CreateTObjectInPlace,
                       APickupParrotFeather::InitialiseClass, APickupParrotFeather::DeinitialiseClass, 0x10000,
                       sizeof(APickupParrotFeather), 16);

void APickupParrotFeather::Unk7F13D100()
{
    Unk7F13C7E8();
    TFLOAT fX = lbl_801350B8->m_oRandom.GetFloat();
    TFLOAT fZ = lbl_801350B8->m_oRandom.GetFloat();
    TVector4 vDirection(fX, 0.0f, fZ);
    vDirection.Normalise();
    m_fUnk160 = vDirection.x * 3.0f;
    m_fUnk164 = vDirection.z * 3.0f;
}
