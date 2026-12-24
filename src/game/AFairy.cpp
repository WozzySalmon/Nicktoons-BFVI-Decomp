// Unit 0x7F0FCB9C-0x7F0FE0AC: AFairy.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TObject.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector4.h"
#include "game/AEntityModelComponent.h"
#include "game/AFairy.h"
#include "game/APlayerEntity.h"
#include "game/ARandom.h"
#include "game/AGndMotorComponent.h"
#include "game/AEntityFlags.h"
#include "game/APlayerManager.h"

extern "C" TFLOAT fn_7F1E897C(TFLOAT a_fValue); // sqrtf
TFLOAT Unk7F1E8E0C(TFLOAT a_fValue) __asm__("fn_7F1E8E0C"); // the sine

extern const TFLOAT g_fPi __asm__("lbl_80136CAC");
extern const TFLOAT g_fTwoPi __asm__("lbl_80136CB4");
extern const TFLOAT g_fEpsilon __asm__("lbl_80136CD4");

static inline TFLOAT SignOf(TFLOAT a_fValue)
{
    if (a_fValue > 0.0f)
        return 1.0f;
    if (a_fValue < 0.0f)
        return -1.0f;
    return 0.0f;
}

TDEFINE_CLASS_NORUNTIME(AFairy, AVisibleEntity, 0x10000, 1);

AFairy::AFairy(TFLOAT a_fAngle) : m_fAngle(a_fAngle)
{
    m_vVelocity = TVector4::VEC_ZERO;
    m_vTumbleAxis = TVector4::VEC_ZERO;
    m_qRotation = TQuaternion::IDENTITY;
    m_pFlags->m_uFlags |= 0x100;
}

AFairy::~AFairy() {}

void AFairy::Create()
{
    AVisibleEntity::Create();
    m_pPlayer = APlayerManager::ms_pSingleton->FindCharacter(5);
    TVector4 vPosition = m_pPlayer->GetPosition();
    vPosition.y -= GetFairyData()->m_fHeight;
    vPosition.x += GetFairyData()->m_fOrbitRadius;
    SetPosition(vPosition);
    GetModelComponent()->SetTransform(m_oMatrix);
    SetState(STATE_Orbit);
}

AFairy::Data *AFairy::GetFairyData()
{
    return (Data *)m_pPlayer->GetTypeData();
}

void AFairy::OnEnterState(TINT a_iState)
{
    switch (a_iState) {
        case STATE_Tumble: {
            // Away from the player, in a random direction.
            TRandom &rRandom = ARandom::GetSingleton()->m_oRandom;
            TVector4 vMove = m_pPlayer->GetMotor()->m_vVelocity;
            // Three random parts of 1.
            TFLOAT fUp = rRandom.GetFloatMinMax(0.0f, 1.0f);
            TFLOAT fSide = rRandom.GetFloatMinMax(0.0f, 1.0f - fUp);
            // DEADCODE: nothing uses the third part; m_vVelocity.z below takes fSide
            // a second time, probably a mistake of the original's. The function
            // matches only with it. The name is a guess.
            TFLOAT fForward = 1.0f - fUp - fSide;
            m_vVelocity.y = -fn_7F1E897C(fUp);
            m_vVelocity.x = SignOf(vMove.x) * fn_7F1E897C(fSide);
            m_vVelocity.z = SignOf(vMove.z) * fn_7F1E897C(fSide);
            m_vTumbleAxis.CrossProduct(m_vVelocity, TVector4::VEC_NEGY);
            m_vTumbleAxis.Normalise();
            m_vVelocity.Multiply(GetFairyData()->m_fTumbleSpeed);
            TMatrix44::MatToQuat(m_qRotation, m_oMatrix);
            break;
        }
        case STATE_Teleport:
            SetPosition(GetOrbitPosition(m_fAngle));
            break;
        case STATE_Hidden:
            SetVisible(TFALSE);
            break;
    }
}

void AFairy::OnLeaveState(TINT a_iState)
{
    if (a_iState == STATE_Hidden) {
        SetVisible(TTRUE);
        SetPosition(GetOrbitPosition(m_fAngle));
    }
}

void AFairy::Tick(TFLOAT a_fDeltaTime)
{
    TMatrix44 oMatrix;
    m_fAngle += GetFairyData()->m_fOrbitSpeed * a_fDeltaTime;
    if (m_fAngle > g_fTwoPi)
        m_fAngle -= g_fTwoPi;
    if (GetState() == STATE_Stop) {
        Decelerate(GetFairyData()->m_fDeceleration, a_fDeltaTime);
        Move(a_fDeltaTime);
    } else if (GetState() == STATE_Teleport) {
        SetState(STATE_Orbit);
    } else if (GetState() == STATE_Tumble) {
        Decelerate(GetFairyData()->m_fTumbleDeceleration, a_fDeltaTime);
        Move(a_fDeltaTime);
        m_qRotation.RotateAroundAxis(m_vTumbleAxis.AsVector3(), GetFairyData()->m_fSpinSpeed * a_fDeltaTime);
        oMatrix.SetFromQuaternion(m_qRotation);
        oMatrix.SetTranslation(GetPosition());
        SetMatrix(oMatrix);
        if (!m_pPlayer->IsRecoilState(m_pPlayer->GetState())) {
            m_vVelocity = TVector4::VEC_ZERO;
            SetState(STATE_StopTumbling);
        }
    } else if (GetState() == STATE_StopTumbling) {
        TQuaternion qUpright;
        TVector3 vEuler;
        m_qRotation.GetEulerXYZ(vEuler);
        vEuler.z = 0.0f;
        vEuler.x = 0.0f;
        qUpright.SetFromEulerYX(&vEuler.x);
        TQuaternion::Slerp(m_qRotation, m_qRotation, qUpright, a_fDeltaTime * 5.0f);
        oMatrix.SetFromQuaternion(m_qRotation);
        oMatrix.SetTranslation(GetPosition());
        SetMatrix(oMatrix);
        if (oMatrix.m_f22 > 0.99f)
            SetState(m_pPlayer->m_bInDeathZone ? STATE_Stop : STATE_Follow);
    } else if (GetState() == STATE_Follow || GetState() == STATE_Orbit || GetState() == STATE_OrbitInFront) {
        TBOOL bInOrbit = UpdateVelocity(a_fDeltaTime);
        Move(a_fDeltaTime);
        Turn(a_fDeltaTime);
        if (bInOrbit == TTRUE)
            SetState(m_pPlayer->IsClimbState(m_pPlayer->m_iEntityState) ? STATE_OrbitInFront : STATE_Orbit);
        else
            SetState(STATE_Follow);
    }
    AVisibleEntity::Tick(a_fDeltaTime);
}

void AFairy::Decelerate(TFLOAT a_fDeceleration, TFLOAT a_fDeltaTime)
{
    m_vVelocity.x = TMath::Abs(m_vVelocity.x) >= a_fDeceleration * a_fDeltaTime
                        ? m_vVelocity.x - SignOf(m_vVelocity.x) * a_fDeceleration * a_fDeltaTime
                        : 0.0f;
    m_vVelocity.y = TMath::Abs(m_vVelocity.y) >= a_fDeceleration * a_fDeltaTime
                        ? m_vVelocity.y - SignOf(m_vVelocity.y) * a_fDeceleration * a_fDeltaTime
                        : 0.0f;
    m_vVelocity.z = TMath::Abs(m_vVelocity.z) >= a_fDeceleration * a_fDeltaTime
                        ? m_vVelocity.z - SignOf(m_vVelocity.z) * a_fDeceleration * a_fDeltaTime
                        : 0.0f;
}

TVector4 AFairy::GetOrbitPosition(TFLOAT a_fAngle)
{
    TVector4 vOffset(GetFairyData()->m_fOrbitRadius, 0.0f, 0.0f);
    vOffset.RotateY(a_fAngle);
    vOffset.y += GetFairyData()->m_fBobHeight * Unk7F1E8E0C(m_fAngle * GetFairyData()->m_fBobFrequency);
    TVector4 vPosition = m_pPlayer->GetPosition() + vOffset;
    vPosition.y -= GetFairyData()->m_fHeight;
    return vPosition;
}

TBOOL AFairy::UpdateVelocity(TFLOAT a_fDeltaTime)
{
    // A bit faster than in the orbit.
    static TFLOAT s_fSlowSpeed = GetFairyData()->m_fOrbitSpeed * GetFairyData()->m_fOrbitRadius + 0.2f;
    TFLOAT fAngle;
    if (m_pPlayer->IsClimbState(m_pPlayer->m_iEntityState)) {
        if (m_fAngle <= g_fPi)
            fAngle = m_fAngle;
        else
            fAngle = g_fTwoPi - m_fAngle;
        fAngle -= m_pPlayer->m_vClimbNormal.GetAngleBetweenVector(TVector4::VEC_NEGZ);
    } else {
        fAngle = m_fAngle;
    }
    TVector4 vTarget = GetOrbitPosition(fAngle);
    TVector4 vToTarget = vTarget - GetPosition();
    TFLOAT fDistance = vToTarget.Magnitude();
    if (fDistance < g_fEpsilon) {
        m_vVelocity = TVector4::VEC_ZERO;
        return TTRUE;
    }
    vToTarget.Divide(fDistance);
    TFLOAT fSpeed = m_vVelocity.Magnitude();
    TVector4 vDirection = m_vVelocity / fSpeed;
    TFLOAT fMaxSpeed = GetFairyData()->m_fMaxSpeed;
    TVector4 vAcceleration = vToTarget * GetFairyData()->m_fAcceleration;
    if (fDistance < GetFairyData()->m_fSlowDistance) {
        if (fSpeed > s_fSlowSpeed)
            vAcceleration -= vDirection * GetFairyData()->m_fDeceleration;
        else
            fMaxSpeed = s_fSlowSpeed;
    }
    m_vVelocity += vAcceleration * a_fDeltaTime;
    m_vVelocity.ClampLength(fMaxSpeed);
    TFLOAT fStep = m_vVelocity.Magnitude() * a_fDeltaTime;
    vDirection = m_vVelocity;
    vDirection.Normalise();
    if (fDistance < fStep && TVector4::DotProduct3(vToTarget, vDirection) > 0.0f) {
        m_vVelocity = (vTarget - GetPosition()) / a_fDeltaTime;
        return TTRUE;
    }
    return TFALSE;
}

void AFairy::Turn(TFLOAT a_fDeltaTime)
{
    TVector4 vDirection;
    switch (GetState()) {
        case STATE_Follow:
            vDirection = m_vVelocity;
            vDirection.NormaliseXZ();
            break;
        case STATE_OrbitInFront:
            vDirection = m_pPlayer->GetTransform().AsBasisVector4(BASISVECTOR_FORWARD);
            vDirection.w = 1.0f;
            vDirection.Negate3();
            break;
        case STATE_Orbit:
        default:
            vDirection = m_pPlayer->GetTransform().AsBasisVector4(BASISVECTOR_FORWARD);
            vDirection.w = 1.0f;
            break;
    }
    TMatrix44 oMatrix = GetTransform();
    TVector4 vForward = oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    TVector4 vPosition = oMatrix.GetTranslation();
    vForward.w = 1.0f;
    TFLOAT fAngle = TMath::AngleBetweenXZ(vForward, vDirection);
    if (TMath::Abs(fAngle) > 0.05f) {
        TFLOAT fTurn = g_fPi * GetFairyData()->m_fTurnSpeed * a_fDeltaTime;
        if (fAngle > 0.0f) {
            fTurn = TMath::Min(fAngle, fTurn);
            vForward.RotateY(fTurn);
        } else {
            fTurn = TMath::Max(fAngle, -fTurn);
            vForward.RotateY(fTurn);
        }
    }
    oMatrix.LookAtDirection(vForward, TVector4::VEC_NEGY);
    oMatrix.SetTranslation(vPosition);
    SetMatrix(oMatrix);
}

void AFairy::Move(TFLOAT a_fDeltaTime)
{
    TVector4 vPosition = GetPosition();
    vPosition += m_vVelocity * a_fDeltaTime;
    SetPosition(vPosition);
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AFairy_Stripped() { return -1.0f; }
