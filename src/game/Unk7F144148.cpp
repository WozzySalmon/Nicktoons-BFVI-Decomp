// Unit 0x7F144148-0x7F144698: AAmbientLight, which changes the ambient light of what
// is near it.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TMath.h"
#include "toshi/TVector4.h"
#include "game/ALight.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F0CFlags.h"

class AAmbientLight : public ALight {
    TDECLARE_CLASS();

public:
    AAmbientLight();
    virtual ~AAmbientLight();
    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime);
    virtual void Unk7F0C27F4();
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);
    virtual void Unk37(ABaseEntity *a_pEntity);
    virtual void Unk38();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    void GetColour(const TVector4 &a_rcPosition, TFLOAT a_fDistance, TUINT8 &a_ruiR, TUINT8 &a_ruiG, TUINT8 &a_ruiB);
};

// The world's own lighting.
struct TUnk80135150 {
    struct TUnk140 {
        TUINT8 m_aUnk00[0x4];
        TFLOAT *m_pColour; // 0x4: red, green, blue
    };

    TUINT8 m_aUnk000[0x140];
    TUnk140 *m_pUnk140;    // 0x140
    TUINT8 m_aUnk144[0xC];
    TVector4 m_vDirection; // 0x150
    TUINT32 m_uiColour;    // 0x160
};

extern TUnk80135150 *lbl_80135150 __asm__("lbl_80135150");

TFLOAT powf(TFLOAT a_fX, TFLOAT a_fY) __asm__("fn_7F1E8288");
TFLOAT sqrtf(TFLOAT a_fValue) __asm__("fn_7F1E897C");

TClass *AAmbientLight::GetClass() const { return &ms_oClass; }
TObject *AAmbientLight::CreateTObject() { return (TObject *)new AAmbientLight(); }
TObject *AAmbientLight::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAmbientLight(); }
void AAmbientLight::InitialiseClass() {}
void AAmbientLight::DeinitialiseClass() {}
TClass AAmbientLight::ms_oClass("AAmbientLight", &ALight::ms_oClass, AAmbientLight::CreateTObject, AAmbientLight::CreateTObjectInPlace,
                       AAmbientLight::InitialiseClass, AAmbientLight::DeinitialiseClass, 0x0,
                       sizeof(AAmbientLight), 16);

AAmbientLight::AAmbientLight() {}

AAmbientLight::~AAmbientLight() {}

void AAmbientLight::Unk7F0C210C(TFLOAT a_fDeltaTime)
{
    ALight::Unk7F0C210C(a_fDeltaTime);
}

void AAmbientLight::Unk7F0C27F4()
{
    ALight::Unk7F0C27F4();
}

void AAmbientLight::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    ALight::Unk7F0C23A4(a_pProperties);
}

void AAmbientLight::Unk37(ABaseEntity *a_pEntity)
{
    const TVector4 &rcPosition = a_pEntity->m_oMatrix.GetTranslation();
    TFLOAT fRadiusSq = m_fUnk68 * m_fUnk68;
    AModelInstance *pModel = ((TUnkModelComponent *)a_pEntity->Unk7F0C2918())->m_pModel;
    TFLOAT fDistanceSq = TVector4::DistanceSq(m_oMatrix.GetTranslation(), rcPosition);
    if (!(fDistanceSq <= fRadiusSq)) {
        pModel->Unk7F027010(TFALSE);
    } else {
        TUINT8 uiR;
        TUINT8 uiG;
        TUINT8 uiB;
        GetColour(rcPosition, sqrtf(fDistanceSq), uiR, uiG, uiB);
        TUINT32 uiColour = LightColour(uiR * (1.0f / 255.0f), uiG * (1.0f / 255.0f), uiB * (1.0f / 255.0f));
        pModel->Unk7F027010(TTRUE);
        pModel->Unk7F027038(uiColour);
    }
}

// The light's colour at a_fDistance, mixed with the world's ambient light.
void AAmbientLight::GetColour(const TVector4 &a_rcPosition, TFLOAT a_fDistance, TUINT8 &a_ruiR, TUINT8 &a_ruiG, TUINT8 &a_ruiB)
{
    TFLOAT fFade = powf(a_fDistance / m_fUnk68, 4.0f);
    TMath::Clip(fFade, 0.0f, 1.0f);
    TFLOAT fR;
    TFLOAT fG;
    TFLOAT fB;
    if (lbl_80135150 != TNULL) {
        TFLOAT *pColour = lbl_80135150->m_pUnk140->m_pColour;
        fR = pColour[0];
        fG = pColour[1];
        fB = pColour[2];
    } else {
        fR = 1.0f;
        fG = 1.0f;
        fB = 1.0f;
    }
    TFLOAT fOwnR;
    TFLOAT fOwnG;
    TFLOAT fOwnB;
    UnpackColour(m_uiColour, fOwnR, fOwnG, fOwnB);
    a_ruiR = (TUINT8)((fOwnR * (1.0f - fFade) + fFade * fR) * 255.0f);
    a_ruiG = (TUINT8)((fOwnG * (1.0f - fFade) + fFade * fG) * 255.0f);
    a_ruiB = (TUINT8)((fOwnB * (1.0f - fFade) + fFade * fB) * 255.0f);
}

void AAmbientLight::Unk38() {}

TFLOAT AAmbientLight::UnkStripped() { return -1.0f; }
