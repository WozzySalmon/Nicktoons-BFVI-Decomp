// Unit 0x7F12FE58-0x7F130194: APropSky, which sets up the sky: the dome and up to three layers of clouds.
#include <new>
#include "toshi/TObject.h"
#include "game/AInvisibleEntity.h"
#include "game/AEntityParams.h"
#include "game/TUnk7F032FE4.h"

class APropSky : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    APropSky();
    virtual ~APropSky();

    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void PostCreate();
    virtual void Destroy();
};

TClass *APropSky::GetClass() const { return &ms_oClass; }
TObject *APropSky::CreateTObject() { return (TObject *)new APropSky(); }
TObject *APropSky::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropSky(); }
void APropSky::InitialiseClass() {}
void APropSky::DeinitialiseClass() {}
TClass APropSky::ms_oClass("APropSky", &AInvisibleEntity::ms_oClass, APropSky::CreateTObject, APropSky::CreateTObjectInPlace,
                       APropSky::InitialiseClass, APropSky::DeinitialiseClass, 0x10000,
                       sizeof(APropSky), 16);

APropSky::APropSky() {}

APropSky::~APropSky() {}

void APropSky::ProcessParams(AEntityParams *a_pProperties)
{
    AInvisibleEntity::ProcessParams(a_pProperties);

    TBOOL bFixed = TTRUE;
    a_pProperties->Unk7F0C8EF8(&bFixed, "Fixed");

    TUnk7F032FE4Meshes oMeshes;
    const TCHAR *szDome = TNULL;
    a_pProperties->Unk7F0C910C(&szDome, "DomeMesh");
    oMeshes.m_aszNames[0] = szDome;
    const TCHAR *szBreeze1 = TNULL;
    a_pProperties->Unk7F0C910C(&szBreeze1, "Breeze1Mesh");
    oMeshes.m_aszNames[1] = szBreeze1;
    const TCHAR *szBreeze2 = TNULL;
    a_pProperties->Unk7F0C910C(&szBreeze2, "Breeze2Mesh");
    oMeshes.m_aszNames[2] = szBreeze2;
    const TCHAR *szBreeze3 = TNULL;
    a_pProperties->Unk7F0C910C(&szBreeze3, "Breeze3Mesh");
    oMeshes.m_aszNames[3] = szBreeze3;

    TUnk7F032FE4 *pSky = new TUnk7F032FE4();
    pSky->Create(oMeshes.m_aszNames, bFixed);
}

void APropSky::PostCreate()
{
    TUnk7F032FE4::ms_pSingleton->m_fHeight = GetPosition().y;
}

void APropSky::Destroy()
{
    if (TUnk7F032FE4::ms_pSingleton)
        delete TUnk7F032FE4::ms_pSingleton;
    AInvisibleEntity::Destroy();
}
