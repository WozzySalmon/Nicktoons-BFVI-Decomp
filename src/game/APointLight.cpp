// Unit 0x7F145128-0x7F14584C: APointLight, which lights what is near it.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TMath.h"
#include "toshi/TVector4.h"
#include "game/AWorldLight.h"
#include "game/ALight.h"
#include "game/AModelInstance.h"
#include "game/AEntityFlags.h"
#include "game/AEntityModelComponent.h"

class APointLight : public ALight {
    TDECLARE_CLASS();

public:
    APointLight();
    virtual ~APointLight();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void PostCreate();
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void LightEntity(ABaseEntity *a_pEntity);
    virtual void Unk38();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    void GetLight(const TVector4 &a_rcPosition, TFLOAT a_fDistance, TUINT8 &a_ruiR, TUINT8 &a_ruiG, TUINT8 &a_ruiB,
                  TVector4 &a_rvDirection);
};

TFLOAT powf(TFLOAT a_fX, TFLOAT a_fY) __asm__("__ieee754_powf");

TFLOAT sqrtf(TFLOAT a_fValue) __asm__("__ieee754_sqrtf");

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
    ((AEntityFlags *)m_pFlags)->m_uFlags |= AEntityFlags::FLAG_Asleep;
}

APointLight::~APointLight() {}

void APointLight::PostCreate()
{
    ALight::PostCreate();
}

void APointLight::Unk38() {}

void APointLight::ProcessParams(AEntityParams *a_pProperties)
{
    ALight::ProcessParams(a_pProperties);
}

void APointLight::Tick(TFLOAT a_fDeltaTime)
{
    ALight::Tick(a_fDeltaTime);
}

void APointLight::LightEntity(ABaseEntity *a_pEntity)
{
    const TVector4 &rcPosition = a_pEntity->m_oMatrix.GetTranslation();
    TFLOAT fRadiusSq = m_fEntityRadius * m_fEntityRadius;
    AModelInstance *pModel = a_pEntity->GetModelComponent()->m_pModelInstance;
    TFLOAT fDistanceSq = TVector4::DistanceSq(m_oMatrix.GetTranslation(), rcPosition);
    if (fDistanceSq > fRadiusSq) {
        pModel->SetUseOwnLight(TFALSE);
    } else {
        TUINT8 uiR;
        TUINT8 uiG;
        TUINT8 uiB;
        TVector4 vDirection;
        GetLight(rcPosition, sqrtf(fDistanceSq), uiR, uiG, uiB, vDirection);
        pModel->SetUseOwnLight(TTRUE);
        pModel->SetLightColour(LightColour(uiR * (1.0f / 255.0f), uiG * (1.0f / 255.0f), uiB * (1.0f / 255.0f)));
        pModel->SetLightDirection(vDirection);
    }
}

// The light's colour and direction at a_fDistance, mixed with the world's
// own light.
void APointLight::GetLight(const TVector4 &a_rcPosition, TFLOAT a_fDistance, TUINT8 &a_ruiR, TUINT8 &a_ruiG,
                           TUINT8 &a_ruiB, TVector4 &a_rvDirection)
{
    TFLOAT fFade = powf(a_fDistance / m_fEntityRadius, 4.0f);
    TMath::Clip(fFade, 0.0f, 1.0f);
    AWorldLight *pWorld = AWorldLight::ms_pSingleton;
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
