// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupSamPowerSuit: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TUnk7F140D58Inner {
public:
    TUINT8 m_aUnk[0x14];
    class TUnk7F140D58Data *m_pUnk14;
};

class TUnk7F140D58Data {
public:
    TINT m_iUnk0;
    TINT m_iUnk4;
    TINT m_iUnk8;
    TFLOAT m_fUnkC;
    TINT m_iUnk10;
};

class TUnk7F140D58Helper {
public:
    TUINT8 m_aUnk[0x94];
    TFLOAT m_fUnk94;
};

class TUnk7F140D58Global {
public:
    TUINT8 m_aUnk[0x10];
    TUnk7F140D58Helper *m_pUnk10;
};

extern TUnk7F140D58Global *lbl_801355B4;

class APickupSolid {
public:
    static TClass ms_oClass;
};

class APickupSamPowerSuit {
    TDECLARE_CLASS();

public:
    APickupSamPowerSuit() __asm__("fn_7F140B3C");

    TINT Unk7F140D48();
    TFLOAT Unk7F140D58();
    TINT Unk7F140D68();
    TFLOAT Unk7F140D78();
    TINT Unk7F140D88();

    TUINT8 m_aUnk04[0x78];
    TUnk7F140D58Inner *m_pUnk78;
    TUINT8 m_aUnk7C[0xC0];
};

TClass *APickupSamPowerSuit::GetClass() const { return &ms_oClass; }
TObject *APickupSamPowerSuit::CreateTObject() { return (TObject *)new APickupSamPowerSuit(); }
TObject *APickupSamPowerSuit::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APickupSamPowerSuit(); }
void APickupSamPowerSuit::InitialiseClass() {}
void APickupSamPowerSuit::DeinitialiseClass() {}
TClass APickupSamPowerSuit::ms_oClass("APickupSamPowerSuit", &APickupSolid::ms_oClass, APickupSamPowerSuit::CreateTObject, APickupSamPowerSuit::CreateTObjectInPlace,
                       APickupSamPowerSuit::InitialiseClass, APickupSamPowerSuit::DeinitialiseClass, 0x10000,
                       sizeof(APickupSamPowerSuit), 16);

TINT APickupSamPowerSuit::Unk7F140D48()
{
    return m_pUnk78->m_pUnk14->m_iUnk8;
}

TFLOAT APickupSamPowerSuit::Unk7F140D58()
{
    return lbl_801355B4->m_pUnk10->m_fUnk94;
}

TINT APickupSamPowerSuit::Unk7F140D68()
{
    return m_pUnk78->m_pUnk14->m_iUnk4;
}

TFLOAT APickupSamPowerSuit::Unk7F140D78()
{
    return m_pUnk78->m_pUnk14->m_fUnkC;
}

TINT APickupSamPowerSuit::Unk7F140D88()
{
    return m_pUnk78->m_pUnk14->m_iUnk10;
}
