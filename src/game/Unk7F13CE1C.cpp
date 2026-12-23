// Unit 0x7F13CE1C-0x7F13D6BC: APickupParrotFeather.
#include <new>
#include "toshi/TClass.h"
#include "toshi/TMath.h"
#include "toshi/TRenderName.h"
#include "game/APickupParrotFeather.h"
#include "game/APlayerEntity.h"
#include "game/ARandom.h"

struct TUnk7F07C0D8Hit {
    TUINT8 m_aUnk00[0x88];
    TObject *m_pObject; // 0x88
    TUINT8 m_aUnk8C[0x4];
    TINT m_iType;       // 0x90
};

class TUnk7F07DB04 {
public:
    TUnk7F07C0D8Hit *Unk7F07C0D8(const TVector4 &a_rcFrom, const TVector4 &a_rcTo, TUnkEffect *a_pUnk, TINT a_iUnk1,
                                 TINT a_iUnk2, TINT a_iMask, TINT a_iUnk3) __asm__("fn_7F07C0D8");
};

class TUnk8013558C {
public:
    TINT Unk7F10EB48(void *a_pObject) __asm__("fn_7F10EB48");
};

extern ARandom *lbl_801350B8;
extern TUnk7F07DB04 *lbl_80135258 __asm__("lbl_80135258");
extern TUnk8013558C *lbl_8013558C __asm__("lbl_8013558C");

TClass *APickupParrotFeather::GetClass() const { return &ms_oClass; }

TObject *APickupParrotFeather::CreateTObject() { return (TObject *)(ABaseEntity *)new APickupParrotFeather(); }

TObject *APickupParrotFeather::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)(ABaseEntity *)new (a_pPtr) APickupParrotFeather(); }

void APickupParrotFeather::InitialiseClass() {}

void APickupParrotFeather::DeinitialiseClass() {}

TClass APickupParrotFeather::ms_oClass("APickupParrotFeather", &APickupSolid::ms_oClass, APickupParrotFeather::CreateTObject, APickupParrotFeather::CreateTObjectInPlace,
                       APickupParrotFeather::InitialiseClass, APickupParrotFeather::DeinitialiseClass, 0x10000,
                       sizeof(APickupParrotFeather), 16);

APickupParrotFeather::APickupParrotFeather()
    : APickupSolid(2, 0, 0.3f), m_fUnk140(0.0f), m_vOrigin(TVector4::VEC_ZERO), m_fSwayX(0.0f), m_fSwayZ(0.0f),
      m_fSwayTime(0.0f), m_bSwayBack(TFALSE), m_fSwaySpeed(1.0f), m_fTimeLeft(2.0f)
{
    m_iUnkCC = 0;
}

APickupParrotFeather::APickupParrotFeather(TINT a_iKind)
    : APickupSolid(a_iKind, 0, 0.3f), m_fUnk140(0.0f), m_vOrigin(TVector4::VEC_ZERO), m_fSwayX(0.0f), m_fSwayZ(0.0f),
      m_fSwayTime(0.0f), m_bSwayBack(TFALSE), m_fSwaySpeed(1.0f), m_fTimeLeft(2.0f)
{
    m_iUnkCC = 0;
}

void APickupParrotFeather::Unk7F0C210C(TFLOAT a_fDeltaTime)
{
    APickupSolid::Unk7F0C210C(a_fDeltaTime);
    if (m_uiState == 5) {
        TFLOAT fFade = m_fTimeLeft / GetLifeTime();
        TMath::Clip(fFade, 0.0f, 1.0f);
        Unk7F13CB14(fFade);
        m_fTimeLeft -= a_fDeltaTime;
        if (!(m_fTimeLeft >= 0.0f)) {
            Unk7F0C2808(TFALSE);
            Unk7F0C2134(0);
            Unk7F139FBC();
        }
    }
}

void APickupParrotFeather::Unk7F13C7E8()
{
    APickupSolid::Unk7F13C7E8();
    TFLOAT fX = lbl_801350B8->m_oRandom.GetFloat();
    TFLOAT fZ = lbl_801350B8->m_oRandom.GetFloat();
    TVector4 vDirection(fX, 0.0f, fZ);
    vDirection.Normalise();
    m_fSwayX = vDirection.x * 3.0f;
    m_fSwayZ = vDirection.z * 3.0f;
}

void APickupParrotFeather::Unk7F13AD5C(TFLOAT a_fDeltaTime)
{
    static TFLOAT s_fDrop = a_fDeltaTime * 2.0f;

    m_fSwaySpeed -= 0.0003f;
    TFLOAT fStep = a_fDeltaTime * m_fSwaySpeed;
    TFLOAT fX = TMath::Lerp(0.0f, m_fSwayX, m_fSwayTime);
    TFLOAT fZ = TMath::Lerp(0.0f, m_fSwayZ, m_fSwayTime);
    if (!m_bSwayBack) {
        m_fSwayTime += fStep;
        if (!(m_fSwayTime <= 1.0f)) {
            m_fSwayTime = 1.0f;
            m_bSwayBack = TTRUE;
        }
    } else {
        m_fSwayTime -= fStep;
        if (!(m_fSwayTime >= 0.0f)) {
            m_fSwayTime = 0.0f;
            m_bSwayBack = TFALSE;
        }
    }

    TVector4 vPosition = m_oMatrix.GetTranslation();
    TFLOAT fSway = (fX / m_fSwayX + fZ / m_fSwayZ) * 0.5f;
    vPosition = TVector4(m_vOrigin.x + fX, vPosition.y + fSway * fSway * s_fDrop, m_vOrigin.z + fZ);
    vPosition.y += s_fDrop * a_fDeltaTime;

    TUnk7F07C0D8Hit *pHit = lbl_80135258->Unk7F07C0D8(Unk7F0EE668(), m_oVec50, m_pUnkD4->Unk7F0EE788(), 0, 0, -177, 39);
    if (pHit) {
        m_uiState = 5;
        m_fTimeLeft = GetLifeTime();
        if (pHit->m_iType == 1 || pHit->m_iType == 2) {
            if (pHit->m_pObject->IsA(&APlayerEntity::ms_oClass)) {
                m_uiPlayer = lbl_8013558C->Unk7F10EB48(pHit->m_pObject);
                Unk7F13A94C();
            }
        }
    }
    Unk7F0EE530(vPosition);
}

TFLOAT APickupParrotFeather::UnkStripped() { return -1.0f; }
