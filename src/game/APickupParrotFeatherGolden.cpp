// Unit 0x7F13D6BC-0x7F13D8F8: APickupParrotFeatherGolden.
#include <new>
#include "game/APickupParrotFeather.h"

class APickupParrotFeatherGolden : public APickupParrotFeather {
    TDECLARE_CLASS();

public:
    APickupParrotFeatherGolden();

    virtual TINT GetAmount() { return ((TParrotFeatherData *)GetTypeData())->m_iAmount; }
    virtual const TCHAR *GetModelName() { return ((TParrotFeatherData *)GetTypeData())->m_szModel; }
    virtual TFLOAT GetDyingTime() { return ((TParrotFeatherData *)GetTypeData())->m_fDyingTime; }
    virtual TINT GetNumFlashes() { return ((TParrotFeatherData *)GetTypeData())->m_iNumFlashes; }
    virtual TFLOAT GetLifeTime() { return ((TParrotFeatherData *)GetTypeData())->m_fLifeTime; }
};

TClass *APickupParrotFeatherGolden::GetClass() const { return &ms_oClass; }

TObject *APickupParrotFeatherGolden::CreateTObject() { return (TObject *)(ABaseEntity *)new APickupParrotFeatherGolden(); }

TObject *APickupParrotFeatherGolden::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)(ABaseEntity *)new (a_pPtr) APickupParrotFeatherGolden(); }

void APickupParrotFeatherGolden::InitialiseClass() {}

void APickupParrotFeatherGolden::DeinitialiseClass() {}

TClass APickupParrotFeatherGolden::ms_oClass("APickupParrotFeatherGolden", &APickupParrotFeather::ms_oClass, APickupParrotFeatherGolden::CreateTObject, APickupParrotFeatherGolden::CreateTObjectInPlace,
                       APickupParrotFeatherGolden::InitialiseClass, APickupParrotFeatherGolden::DeinitialiseClass, 0x10000,
                       sizeof(APickupParrotFeatherGolden), 16);

APickupParrotFeatherGolden::APickupParrotFeatherGolden()
    : APickupParrotFeather(3)
{
    m_iSound = 0;
}
