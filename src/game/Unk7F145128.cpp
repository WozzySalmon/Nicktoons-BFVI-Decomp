// Unit 0x7F145128-0x7F14584C: APointLight, which lights what is near it.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TMath.h"
#include "toshi/TVector4.h"
#include "game/ALight.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F0CFlags.h"

class APointLight : public ALight {
    TDECLARE_CLASS();

public:
    APointLight();
    virtual ~APointLight();
    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime);
    virtual void Unk7F0C27F4();
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);
    virtual void Unk37(ABaseEntity *a_pEntity);
    virtual void Unk38();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    void GetLight(const TVector4 &a_rcPosition, TFLOAT a_fDistance, TUINT8 &a_ruiR, TUINT8 &a_ruiG, TUINT8 &a_ruiB,
                  TVector4 &a_rvDirection);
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

TClass *APointLight::GetClass() const { return &ms_oClass; }

TObject *APointLight::CreateTObject() { return (TObject *)new APointLight(); }

TObject *APointLight::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APointLight(); }

void APointLight::InitialiseClass() {}

void APointLight::DeinitialiseClass() {}

TClass APointLight::ms_oClass("APointLight", &ALight::ms_oClass, APointLight::CreateTObject, APointLight::CreateTObjectInPlace,
                       APointLight::InitialiseClass, APointLight::DeinitialiseClass, 0x0,
                       sizeof(APointLight), 16);

APointLight::APointLight()
{
    ((TUnk7F0CFlags *)m_pFlags)->m_uFlags |= 0x4000;
}

APointLight::~APointLight() {}

void APointLight::Unk7F0C27F4()
{
    ALight::Unk7F0C27F4();
}

void APointLight::Unk38() {}

void APointLight::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    ALight::Unk7F0C23A4(a_pProperties);
}

void APointLight::Unk7F0C210C(TFLOAT a_fDeltaTime)
{
    ALight::Unk7F0C210C(a_fDeltaTime);
}

void APointLight::Unk37(ABaseEntity *a_pEntity)
{
    const TVector4 &rcPosition = a_pEntity->m_oMatrix.GetTranslation();
    TFLOAT fRadiusSq = m_fUnk68 * m_fUnk68;
    AModelInstance *pModel = ((TUnkModelComponent *)a_pEntity->Unk7F0C2918())->m_pModel;
    TFLOAT fDistanceSq = TVector4::DistanceSq(m_oMatrix.GetTranslation(), rcPosition);
    if (!(fDistanceSq <= fRadiusSq)) {
        pModel->Unk7F026FA8(TFALSE);
    } else {
        TUINT8 uiR;
        TUINT8 uiG;
        TUINT8 uiB;
        TVector4 vDirection;
        GetLight(rcPosition, sqrtf(fDistanceSq), uiR, uiG, uiB, vDirection);
        pModel->Unk7F026FA8(TTRUE);
        pModel->Unk7F027008(LightColour(uiR * (1.0f / 255.0f), uiG * (1.0f / 255.0f), uiB * (1.0f / 255.0f)));
        pModel->Unk7F026FD0(vDirection);
    }
}

// The light's colour and direction at a_fDistance, mixed with the world's
// own light.
void APointLight::GetLight(const TVector4 &a_rcPosition, TFLOAT a_fDistance, TUINT8 &a_ruiR, TUINT8 &a_ruiG,
                           TUINT8 &a_ruiB, TVector4 &a_rvDirection)
{
    TFLOAT fFade = powf(a_fDistance / m_fUnk68, 4.0f);
    TMath::Clip(fFade, 0.0f, 1.0f);
    TUnk80135150 *pWorld = lbl_80135150;
    TFLOAT fOwnR;
    TFLOAT fOwnG;
    TFLOAT fOwnB;
    UnpackColour(m_uiColour, fOwnR, fOwnG, fOwnB);
    TFLOAT fR;
    TFLOAT fG;
    TFLOAT fB;
    UnpackColour(pWorld->m_uiColour, fR, fG, fB);
    a_ruiR = (TUINT8)((fOwnR * (1.0f - fFade) + fFade * fR) * 255.0f);
    a_ruiG = (TUINT8)((fOwnG * (1.0f - fFade) + fFade * fG) * 255.0f);
    a_ruiB = (TUINT8)((fOwnB * (1.0f - fFade) + fFade * fB) * 255.0f);
    TVector4 vDirection = m_oMatrix.GetTranslation() - a_rcPosition;
    vDirection /= a_fDistance;
    TVector4 vWorld = pWorld->m_vDirection;
    a_rvDirection = vDirection * (1.0f - fFade) + vWorld * fFade;
    a_rvDirection.Normalise();
}

TFLOAT APointLight::UnkStripped() { return -1.0f; }
