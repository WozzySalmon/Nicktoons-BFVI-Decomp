// Unit 0x7F12FE58-0x7F130194: APropSky, which sets up the sky: the dome and up to three layers of clouds.
#include <new>
#include "toshi/TObject.h"
#include "game/AInvisibleEntity.h"
#include "game/TUnk7F069E78.h"

class APropSky : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    APropSky();
    virtual ~APropSky();

    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);
    virtual void Unk7F0C27F4();
    virtual void Unk7F0C2130();
};

// The meshes the sky is made of.
struct TUnk7F032FE4Meshes {
    TUnk7F032FE4Meshes()
    {
        for (TINT i = 0; i < 4; i++)
            m_aszNames[i] = TNULL;
    }

    const TCHAR *m_aszNames[4];
};

// The sky (0x1C bytes).
class TUnk7F032FE4 {
public:
    TUnk7F032FE4() __asm__("fn_7F032FE4");
    ~TUnk7F032FE4();

    void Unk7F033020(const TUnk7F032FE4Meshes &a_rcMeshes, TBOOL a_bFixed) __asm__("fn_7F033020");

    TUINT8 m_aUnk00[0x14];
    TFLOAT m_fUnk14; // 0x14
    TINT m_iUnk18;   // 0x18
};

extern TUnk7F032FE4 *lbl_8013514C __asm__("lbl_8013514C");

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

void APropSky::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    AInvisibleEntity::Unk7F0C23A4(a_pProperties);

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
    pSky->Unk7F033020(oMeshes, bFixed);
}

void APropSky::Unk7F0C27F4()
{
    lbl_8013514C->m_fUnk14 = GetPosition().y;
}

void APropSky::Unk7F0C2130()
{
    if (lbl_8013514C)
        delete lbl_8013514C;
    AInvisibleEntity::Unk7F0C2130();
}
