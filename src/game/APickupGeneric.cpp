// Unit 0x7F13D8F8-0x7F13DBC0: APickupGeneric, a pickup whose type is one of its properties.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/APickupSolid.h"
#include "game/AEntityParams.h"
#include "game/APickupData.h"
#include "game/APickupTypes.h"

// The type's data (APickup::GetTypeData).
struct APickupGenericData {
    const TCHAR *m_szName; // 0x0: the type's name, like "APickupGeneric"; not read
    TINT m_iAmount;
    TFLOAT m_fDyingTime;
    TINT m_iNumFlashes;
};

class APickupGeneric : public APickupSolid {
    TDECLARE_CLASS();

public:
    APickupGeneric();

    virtual TINT GetAmount();
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void PostCreate();
    virtual const TCHAR *GetModelName();
    virtual TFLOAT GetDyingTime() { return ((APickupGenericData *)GetTypeData())->m_fDyingTime; }
    virtual TINT GetNumFlashes() { return ((APickupGenericData *)GetTypeData())->m_iNumFlashes; }
};


TINT GetPickupType(const TCHAR *a_szName);

TClass *APickupGeneric::GetClass() const { return &ms_oClass; }

TObject *APickupGeneric::CreateTObject() { return (TObject *)(ABaseEntity *)new APickupGeneric(); }

TObject *APickupGeneric::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)(ABaseEntity *)new (a_pPtr) APickupGeneric(); }

void APickupGeneric::InitialiseClass() {}

void APickupGeneric::DeinitialiseClass() {}

TClass APickupGeneric::ms_oClass("APickupGeneric", &APickupSolid::ms_oClass, APickupGeneric::CreateTObject, APickupGeneric::CreateTObjectInPlace,
                       APickupGeneric::InitialiseClass, APickupGeneric::DeinitialiseClass, 0x10000,
                       sizeof(APickupGeneric), 16);

APickupGeneric::APickupGeneric()
    : APickupSolid(PICKUPTYPE_None, 0, 0.0f)
{
    m_iSound = 0;
}

void APickupGeneric::PostCreate()
{
    APickup::PostCreate();
}

void APickupGeneric::ProcessParams(AEntityParams *a_pProperties)
{
    const TCHAR *szType;
    a_pProperties->GetValue(&szType, "PickupType");
    m_uiPickupType = GetPickupType(szType);
    APickup::ProcessParams(a_pProperties);
}

TINT APickupGeneric::GetAmount()
{
    return ((APickupGenericData *)GetTypeData())->m_iAmount;
}

const TCHAR *APickupGeneric::GetModelName()
{
    return APickupData::ms_pSingleton->GetModelName(m_uiPickupType);
}
