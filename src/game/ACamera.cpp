// ACamera, the base of the cameras (Nicktoons Unite!'s, with the shakes that
// its camera controller has there).
#include <new>
#include "game/ACamera.h"
#include "game/ARandom.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector4.h"

extern "C" TFLOAT fn_7F1E77A8(TFLOAT a_fValue); // acosf
extern "C" TFLOAT fn_7F1E897C(TFLOAT a_fValue); // sqrtf

extern TVector4 lbl_800CA960 __asm__("lbl_800CA960");
extern TVector4 lbl_800CA970 __asm__("lbl_800CA970"); // down

TDEFINE_CLASS_NORUNTIME(ACamera, TObject, 0x10001, 1);

static inline TFLOAT DegToRad(TFLOAT a_fDeg) { return a_fDeg * 0.017453294f; }

static inline void MakePoint(TVector4 &a_rVec) { a_rVec.w = 1.0f; }

TFLOAT lbl_801361C0 = DegToRad(60.0f);
TVector4 lbl_800CA960(1339.0f, -10.0f, 1495.0f, 1.0f);
TVector4 lbl_800CA970(0.0f, -1.0f, 0.0f, 1.0f);

void TUnk7F028E10::Init(const TVector4 &a_rcVec, TFLOAT a_fStart, TFLOAT a_fDuration, TFLOAT a_fNear, TFLOAT a_fFar, TINT a_iMode)
{
    m_vPosition = a_rcVec;
    m_fTime = 0.0f;
    m_fStart = a_fStart;
    m_fNear = a_fNear;
    m_fFarSq = a_fFar * a_fFar;
    m_fDuration = a_fDuration;
    m_iMode = a_iMode;
    m_fFar = a_fFar;
    m_fValue = 0.0f;
}

TBOOL TUnk7F028E10::Update(TFLOAT a_fDeltaTime)
{
    m_fTime += a_fDeltaTime;
    if (m_fTime > m_fDuration)
        return TFALSE;
    if (m_iMode != 0) {
        TFLOAT fScale = 1.0f - m_fTime / m_fDuration;
        if (m_iMode == 2)
            fScale *= fScale;
        m_fValue = m_fStart * fScale;
    } else {
        m_fValue = m_fStart;
    }
    return TTRUE;
}

ACamera::ACamera()
{
    m_iNumShakes = 0;
}

// Left out by the linker, like the three below; their constants are still
// there.
static TSTRIPPED TFLOAT ACamera_Stripped0() { return 0.0f; }

ACamera::~ACamera() {}

void ACamera::Update(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < m_iNumShakes; i++) {
        if (!m_aShakes[i].Update(a_fDeltaTime)) {
            if (i < m_iNumShakes - 1) {
                m_aShakes[i] = m_aShakes[m_iNumShakes - 1];
                i--;
            }
            m_iNumShakes--;
        }
    }
    UpdateShake();
}

void ACamera::LookAt(const TVector4 &a_rcFrom, const TVector4 &a_rcAt)
{
    TVector4 vDirection = a_rcAt - a_rcFrom;
    vDirection.Normalise();
    LookAtDirection(vDirection);
    m_oMatrix.m_mMatrix.GetTranslation() = a_rcFrom;
}

void ACamera::LookAtDirection(const TVector4 &a_rcVec)
{
    m_oMatrix.m_mMatrix.LookAtDirection(a_rcVec, lbl_800CA970);
}

void ACamera::RotateAroundWorldUp(TFLOAT a_fAngle)
{
    RotateAroundAxis(lbl_800CA970, a_fAngle);
}

void ACamera::RotateAroundRight(TFLOAT a_fAngle, TFLOAT a_fLimit)
{
    TVector4 vDirection = m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    vDirection.AsArray()[3] = 1.0f;
    TVector4 vAxis;
    TQuaternion oRotation;
    vAxis.CrossProduct(vDirection, lbl_800CA970);
    vAxis.Normalise();
    oRotation.SetRotation(vAxis.AsVector3(), a_fAngle);
    TQuaternion::RotateVector(vDirection, oRotation, vDirection);
    TFLOAT fDot = TVector4::DotProduct3(vDirection, lbl_800CA970);
    TFLOAT fLimit = 1.0f - a_fLimit;
    if (fDot > fLimit) {
        oRotation.SetRotation(vAxis.AsVector3(), -fn_7F1E77A8(fLimit));
        TQuaternion::RotateVector(vDirection, oRotation, lbl_800CA970);
    } else if (fDot < a_fLimit + -1.0f) {
        TVector4 vUp = lbl_800CA970;
        vUp.Negate3(vUp);
        oRotation.SetRotation(vAxis.AsVector3(), fn_7F1E77A8(fLimit));
        TQuaternion::RotateVector(vDirection, oRotation, vUp);
    }
    LookAtDirection(vDirection);
}

// a_rcAxis isn't used: the rotation is always around the world's up.
void ACamera::RotateAroundAxis(const TVector4 &a_rcAxis, TFLOAT a_fAngle)
{
    TVector4 vDirection = m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    vDirection.AsArray()[3] = 1.0f;
    TQuaternion oRotation;
    oRotation.SetRotation(lbl_800CA970.AsVector3(), a_fAngle);
    TQuaternion::RotateVector(vDirection, oRotation, vDirection);
    LookAtDirection(vDirection);
}

static TSTRIPPED TFLOAT ACamera_Stripped1() { return 1.0f; }
static TSTRIPPED TFLOAT ACamera_Stripped2() { return 1.0f; }
static TSTRIPPED TFLOAT ACamera_Stripped3(TFLOAT a_fValue) { return a_fValue == 1.0f ? 0.5f : a_fValue; }

TBOOL ACamera::Unk7F02948C(const TVector4 &a_rcCenter, TFLOAT a_fRadius, TFLOAT a_fLength)
{
    TVector4 vPosition = m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
    TVector4 vDirection = m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    MakePoint(vDirection);
    return TMath::ConeVsSphere(vPosition, vDirection, a_rcCenter, m_oMatrix.m_fFOV * 0.5f, a_fLength, a_fRadius);
}

void ACamera::SetMatrix(const TMatrix44 &a_rcMatrix)
{
    m_oMatrix.m_mMatrix = a_rcMatrix;
}

void ACamera::SetShakeMatrix(const TMatrix44 &a_rcMatrix)
{
    m_oMatrix.m_mShakeMatrix = a_rcMatrix;
}

void ACamera::SetViewPlanes(const TPlane *a_pPlanes, TINT a_iNumPlanes)
{
    for (TINT i = 0; i < a_iNumPlanes && i < 6; i++)
        m_aViewPlanes[i] = a_pPlanes[i];
}

TBOOL ACamera::IsPointInsideFrustum(const TVector4 &a_rcPoint)
{
    for (TINT i = 0; i < 6; i++) {
        const TPlane &rPlane = m_aViewPlanes[i];
        if (rPlane.m_Normal.x * a_rcPoint.x + rPlane.m_Normal.y * a_rcPoint.y + rPlane.m_Normal.z * a_rcPoint.z - rPlane.m_fDistance > 0.0f)
            return TFALSE;
    }
    return TTRUE;
}

void ACamera::Unk7F0296C0(TINT a_iMode, TFLOAT a_fStart, TFLOAT a_fDuration)
{
    if (m_iNumShakes < MAX_SHAKES) {
        m_aShakes[m_iNumShakes].Init(TVector4::VEC_ZERO, a_fStart, a_fDuration, 1.8446743e19f, 1.8446743e19f, a_iMode);
        m_iNumShakes++;
    }
}

void ACamera::UpdateShake()
{
    if (m_iNumShakes > 0) {
        TVector3 vShake;
        TVector4 vDelta;
        TFLOAT fTotal = 0.0f;
        TVector4 vCamera = m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
        for (TINT i = 0; i < m_iNumShakes; i++) {
            TUnk7F028E10 *pShake = &m_aShakes[i];
            vDelta = pShake->m_vPosition;
            vDelta.x = vDelta.x - vCamera.x;
            vDelta.y = vDelta.y - vCamera.y;
            vDelta.z = vDelta.z - vCamera.z;
            TFLOAT fMagnitudeSq = vDelta.MagnitudeSq();
            if (fMagnitudeSq < pShake->m_fFarSq) {
                TFLOAT fDistance = fn_7F1E897C(fMagnitudeSq);
                if (fDistance < pShake->m_fNear)
                    fTotal += pShake->m_fValue;
                else
                    fTotal += pShake->m_fValue * fn_7F1E897C(1.0f - (fDistance - pShake->m_fNear) / (pShake->m_fFar - pShake->m_fNear));
            }
        }
        TRandom &rRandom = TSingleton<ARandom>::ms_pSingleton->m_oRandom;
        vShake.z = rRandom.GetFloatMinMax(-1.0f, 1.0f) * fTotal * 0.2f;
        vShake.x = rRandom.GetFloatMinMax(-1.0f, 1.0f) * fTotal * 0.2f;
        vShake.y = rRandom.GetFloatMinMax(-1.0f, 1.0f) * fTotal * 0.2f;
        TMatrix44 oMatrix = TMatrix44::IDENTITY;
        oMatrix.Unk7F293218(vShake.x);
        oMatrix.Unk7F293358(vShake.y);
        oMatrix.Unk7F2932B8(-vShake.z);
        SetShakeMatrix(oMatrix);
    }
}

inline void ACamera::Unk7F029BF0(TBOOL a_bEnabled) {}

inline TBOOL ACamera::Unk7F029BF4() { return TFALSE; }
