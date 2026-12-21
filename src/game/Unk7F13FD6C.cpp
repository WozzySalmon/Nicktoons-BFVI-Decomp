// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupDamageBoost: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector3.h"

class APickup : public TObject {
public:
    virtual void Unk7F13FEF0(TFLOAT a_fDeltaTime) __asm__("fn_7F13A360");
    virtual void Unk7F13A444(TUINT32 a_uiFlags) __asm__("fn_7F13A444");
    virtual void Unk7F13B1FC() __asm__("fn_7F13B1FC");
    virtual void Unk7F13A044() __asm__("fn_7F13A044");
    virtual void UnkSlot5() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F13B2C8() __asm__("fn_7F13B2C8");
    virtual void Unk7F139FEC() __asm__("fn_7F139FEC");
    virtual void Unk7F0C27FC() __asm__("fn_7F0C27FC");
    virtual void Unk7F13B2E0(TINT a_iFlag) __asm__("fn_7F13B2E0");

    void Unk7F140010() __asm__("fn_7F139FBC");
};

class APickupSolid : public APickup {
public:
    static TClass ms_oClass;

    virtual void Unk7F13FEF0(TFLOAT a_fDeltaTime) __asm__("fn_7F13C758");
};

struct TUnk7F0933C8 {
    TINT m_iUnk00;
    TUINT8 m_aUnk04[0xcc];

    TBOOL IsActive() const { return m_iUnk00 & 1; }
    void Unk7F093670(const TMatrix44 &a_rcMatrix) __asm__("fn_7F093670");
    void Unk7F0938E0(const TMatrix44 &a_rcMatrix) __asm__("fn_7F0938E0");
    void Unk7F093CCC(TFLOAT a_fDeltaTime) __asm__("fn_7F093CCC");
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
    TINT m_iUnk14;              // 0x14
};

extern TUnk7F140394Mid *lbl_801355B4;

struct TUnk7F13FE64Flags {
    TUINT32 m_uiFlags;
};

class TUnk7F0A012C {
public:
    TUINT8 m_aUnk00[4];
    void *m_pUnk04;
    TUINT8 m_aUnk08[0x10];

    void *Unk7F0A06AC(TINT a_iIndex) __asm__("Unk7F0A06AC__16TUnk7F0A012CPooli");
    TMatrix44 *Unk7F0A04AC(void *a_pUnk) __asm__("fn_7F0A04AC");
};

struct TUnk7F0A012CGlobal {
    TUINT8 m_aUnk00[8];
    TUnk7F0A012C *m_pUnk08;
};

extern TUnk7F0A012CGlobal *lbl_8013547C;
extern TMatrix44 lbl_800CFD90 __asm__("_9TMatrix44.IDENTITY");

class APickupDamageBoost : public APickupSolid {
public:
    static TClass ms_oClass;
    TClass *GetClass() const;
    static TObject *CreateTObject();
    static TObject *CreateTObjectInPlace(void *a_pPtr);
    static void InitialiseClass();
    static void DeinitialiseClass();

    APickupDamageBoost() __asm__("fn_7F13FDDC");

    virtual void Unk7F13FEF0(TFLOAT a_fDeltaTime);
    void Unk7F140010();

    TINT Unk7F140374() __asm__("fn_7F140374");
    TINT Unk7F140384() __asm__("fn_7F140384");
    TFLOAT Unk7F140394() __asm__("fn_7F140394");
    TINT Unk7F1403A4() __asm__("fn_7F1403A4");
    TFLOAT Unk7F1403B4() __asm__("fn_7F1403B4");
    TINT Unk7F1403C4() __asm__("fn_7F1403C4");

    TUINT8 m_aUnk04[0x3c];      // 0x04..0x3f
    TVector4 m_vUnk40;          // 0x40..0x4f
    TUINT8 m_aUnk50[0x20];      // 0x50..0x6f
    TUnk7F13FE64Flags *m_pUnk70; // 0x70
    TUINT8 m_aUnk74[4];         // 0x74..0x77
    TUnk7F140078 *m_pUnk78;     // 0x78
    TUINT8 m_aUnk7C[0x18];      // 0x7c..0x93
    void *m_pVtable94;          // 0x94
    TUINT8 m_aUnk98[0x34];      // 0x98..0xcb
    TINT m_iUnkCC;              // 0xcc
    TUINT8 m_aUnkD0[0x20];      // 0xd0..0xef
    TUINT8 m_ucUnkF0;           // 0xf0
    TUINT8 m_aUnkF1[0x4b];      // 0xf1..0x13b
    TUINT8 m_ucUnk13C;          // 0x13c
    TUINT8 m_aUnk13D[3];        // 0x13d..0x13f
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

void APickupDamageBoost::Unk7F13FEF0(TFLOAT a_fDeltaTime)
{
    APickupSolid::Unk7F13FEF0(a_fDeltaTime);
    if ((m_pUnk70->m_uiFlags & 0xE00) == 0x800) {
        TBOOL bFlag = TTRUE;
        if (!(m_pUnk70->m_uiFlags & 4))
            bFlag = TFALSE;
        if (bFlag) {
            TMatrix44 oMatrix = lbl_800CFD90;
            oMatrix.SetTranslation3(m_vUnk40.AsVector3());
            if (m_oUnk140.IsActive())
                m_oUnk140.Unk7F093670(oMatrix);
            else
                m_oUnk140.Unk7F0938E0(oMatrix);
        }
    }
    m_oUnk140.Unk7F093CCC(a_fDeltaTime);
}

void APickupDamageBoost::Unk7F140010()
{
    APickup::Unk7F140010();
    if (m_ucUnk13C == 0) {
        TUnk7F0A012C *pPool = lbl_8013547C->m_pUnk08;
        TINT iIndex = lbl_801355B4->m_iUnk14;
        if (iIndex >= 0) {
            TMatrix44 *pMatrix = pPool->Unk7F0A04AC(pPool->Unk7F0A06AC(iIndex));
            if (pMatrix != TNULL) {
                TMatrix44 oMatrix = lbl_800CFD90;
                oMatrix.SetTranslation3(m_vUnk40.AsVector3());
                *pMatrix = oMatrix;
            }
        }
    }
    Unk7F13B2E0(0);
}
