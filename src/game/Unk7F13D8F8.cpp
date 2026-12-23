// Unit 0x7F13D8F8-0x7F13DBC0: APickupGeneric, a pickup whose type is one of its properties.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/APickupSolid.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk801355B4.h"

// The type's data (APickup::GetTypeData).
struct TPickupData {
    TINT m_iUnk00;
    TINT m_iUnk04;
    TFLOAT m_fUnk08;
    TINT m_iUnk0C;
};

class APickupGeneric : public APickupSolid {
    TDECLARE_CLASS();

public:
    APickupGeneric();

    virtual TINT Unk7F13CAF8();
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);
    virtual void Unk7F0C27F4();
    virtual TINT Unk7F13B5C4();
    virtual TFLOAT Unk7F13CB00() { return ((TPickupData *)GetTypeData())->m_fUnk08; }
    virtual TINT Unk7F13CB0C() { return ((TPickupData *)GetTypeData())->m_iUnk0C; }
};

extern TUnk801355B4 *lbl_801355B4 __asm__("lbl_801355B4");

TINT Unk7F13CB74(const TCHAR *a_szName);

TClass *APickupGeneric::GetClass() const { return &ms_oClass; }

TObject *APickupGeneric::CreateTObject() { return (TObject *)(ABaseEntity *)new APickupGeneric(); }

TObject *APickupGeneric::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)(ABaseEntity *)new (a_pPtr) APickupGeneric(); }

void APickupGeneric::InitialiseClass() {}

void APickupGeneric::DeinitialiseClass() {}

TClass APickupGeneric::ms_oClass("APickupGeneric", &APickupSolid::ms_oClass, APickupGeneric::CreateTObject, APickupGeneric::CreateTObjectInPlace,
                       APickupGeneric::InitialiseClass, APickupGeneric::DeinitialiseClass, 0x10000,
                       sizeof(APickupGeneric), 16);

APickupGeneric::APickupGeneric()
    : APickupSolid(23, 0, 0.0f)
{
    m_iUnkCC = 0;
}

void APickupGeneric::Unk7F0C27F4()
{
    APickup::Unk7F0C27F4();
}

void APickupGeneric::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    const TCHAR *szType;
    a_pProperties->Unk7F0C910C(&szType, "PickupType");
    m_uiType = Unk7F13CB74(szType);
    APickup::Unk7F0C23A4(a_pProperties);
}

TINT APickupGeneric::Unk7F13CAF8()
{
    return ((TPickupData *)GetTypeData())->m_iUnk04;
}

TINT APickupGeneric::Unk7F13B5C4()
{
    return lbl_801355B4->Unk7F13C330(m_uiType);
}
