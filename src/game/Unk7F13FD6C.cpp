// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupDamageBoost: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APickupSolid {
public:
    static TClass ms_oClass;
};

struct TUnk7F0933C8 {
    TINT m_iUnk00;
    TUINT8 m_aUnk04[0xcc];
};

struct TUnk7F140078Data {
    TINT m_iUnk00;
    TINT m_iUnk04;
    TINT m_iUnk08;
    TFLOAT m_fUnk0C;
    TINT m_iUnk10;
    TINT m_iUnk14;
};

struct TUnk7F140078 {
    TUINT8 m_aUnk00[0x14];
    TUnk7F140078Data *m_pUnk14;
};

struct TUnk7F140394Data {
    TUINT8 m_aUnk00[0x94];
    TFLOAT m_fUnk94;
};

struct TUnk7F140394Mid {
    TUINT8 m_aUnk00[0x10];
    TUnk7F140394Data *m_pUnk10;
};

extern TUnk7F140394Mid *lbl_801355B4;

class APickupDamageBoost {
public:
    static TClass ms_oClass;
    TClass *GetClass() const;
    static TObject *CreateTObject();
    static TObject *CreateTObjectInPlace(void *a_pPtr);
    static void InitialiseClass();
    static void DeinitialiseClass();

    APickupDamageBoost() __asm__("fn_7F13FDDC");

    TINT Unk7F140374() __asm__("fn_7F140374");
    TINT Unk7F140384() __asm__("fn_7F140384");
    TFLOAT Unk7F140394() __asm__("fn_7F140394");
    TINT Unk7F1403A4() __asm__("fn_7F1403A4");
    TFLOAT Unk7F1403B4() __asm__("fn_7F1403B4");
    TINT Unk7F1403C4() __asm__("fn_7F1403C4");

    void *m_pVtable;            // 0x00
    TUINT8 m_aUnk04[0x74];      // 0x04..0x77
    TUnk7F140078 *m_pUnk78;     // 0x78
    TUINT8 m_aUnk7C[0x18];      // 0x7c..0x93
    void *m_pVtable94;          // 0x94
    TUINT8 m_aUnk98[0x34];      // 0x98..0xcb
    TINT m_iUnkCC;              // 0xcc
    TUINT8 m_aUnkD0[0x20];      // 0xd0..0xef
    TUINT8 m_ucUnkF0;           // 0xf0
    TUINT8 m_aUnkF1[0x4f];      // 0xf1..0x13f
    TUnk7F0933C8 m_oUnk140;     // 0x140..0x20f
};

TClass *APickupDamageBoost::GetClass() const { return &ms_oClass; }
TObject *APickupDamageBoost::CreateTObject() { return (TObject *)new APickupDamageBoost(); }
TObject *APickupDamageBoost::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APickupDamageBoost(); }
void APickupDamageBoost::InitialiseClass() {}
void APickupDamageBoost::DeinitialiseClass() {}
TClass APickupDamageBoost::ms_oClass("APickupDamageBoost", &APickupSolid::ms_oClass, APickupDamageBoost::CreateTObject, APickupDamageBoost::CreateTObjectInPlace,
                       APickupDamageBoost::InitialiseClass, APickupDamageBoost::DeinitialiseClass, 0x10000,
                       sizeof(APickupDamageBoost), 16);

TINT APickupDamageBoost::Unk7F140374()
{
    return m_pUnk78->m_pUnk14->m_iUnk08;
}

TINT APickupDamageBoost::Unk7F140384()
{
    return m_pUnk78->m_pUnk14->m_iUnk14;
}

TFLOAT APickupDamageBoost::Unk7F140394()
{
    return lbl_801355B4->m_pUnk10->m_fUnk94;
}

TINT APickupDamageBoost::Unk7F1403A4()
{
    return m_pUnk78->m_pUnk14->m_iUnk04;
}

TFLOAT APickupDamageBoost::Unk7F1403B4()
{
    return m_pUnk78->m_pUnk14->m_fUnk0C;
}

TINT APickupDamageBoost::Unk7F1403C4()
{
    return m_pUnk78->m_pUnk14->m_iUnk10;
}
