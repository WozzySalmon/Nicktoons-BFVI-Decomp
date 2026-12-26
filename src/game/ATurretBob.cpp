// Unit 0x7F118F90-0x7F119B44: ATurretBob, SpongeBob as a turret.
#include <new>
#include "game/AInputMap.h"
#include "game/ACharEntity.h"
#include "game/AEntityComponents.h"
#include "game/AEntityIOPacket.h"
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "game/ATurretBob.h"
#include "game/AGndMotorComponent.h"
#include "game/ABubbleStreams.h"
#include "game/ACameraManager.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TVector2.h"
#include "toshi/TVector3.h"
#include "toshi/TMathConstants.h"


TDEFINE_CLASS(ATurretBob, AVisibleEntity, 0x10000, 16);

ATurretBob::ATurretBob()
    : m_pBubbles(TNULL), m_iNozzleNode(-1), m_fPitch(0.0f), m_fTurnSpeed(0.0f)
{
}

ATurretBob::~ATurretBob()
{
    delete m_pBubbles;
}

const TCHAR *ATurretBob::GetModelName() { return "bobsquirt.trb"; }

void ATurretBob::Create()
{
    m_pBubbles = new ABubbleStreams(this, GetData()->m_fBubbleSpeed, GetData()->m_fBubbleGravity, GetData()->m_iBubbleDamage, GetData()->m_iBubbleRecoil);
    AVisibleEntity::Create();
}

void ATurretBob::PostCreate()
{
    m_iNozzleNode = GetModelComponent()->m_pModelInstance->GetNode("nozzle");
    SetState(STATE_Hidden);
}

void ATurretBob::OnEnterState(TINT a_iState)
{
    if (a_iState == STATE_Hidden)
        SetVisible(TFALSE);
}

void ATurretBob::OnLeaveState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_Squirt:
        m_pBubbles->EndStream();
        break;
    case STATE_End:
    case STATE_Thrown:
        m_pPlayer->HandleEntityIO(this, AEntityIOPacket(AEntityIOPacket::MESSAGE_EndTurret, TNULL));
        break;
    case STATE_Hidden:
        SetVisible(TTRUE);
        break;
    }
}

void ATurretBob::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    switch (a_rcPacket.m_iMessage) {
    case AEntityIOPacket::MESSAGE_StartTurret: {
        m_pPlayer = (ACharEntity *)a_pCaller;
        ATurretBobStart *pStart = (ATurretBobStart *)a_rcPacket.m_pData;
        m_fPitch = pStart->m_fPitch;
        m_oController = pStart->m_oController;
        SetState(STATE_Start);
        m_bIgnoreLeave = TTRUE;
        break;
    }
    case AEntityIOPacket::MESSAGE_EndTurret:
        SetState(STATE_Hidden);
        break;
    case AEntityIOPacket::MESSAGE_ThrowTurret:
        SetState(STATE_Thrown);
        break;
    }
}

TBOOL ATurretBob::IsLeavePressed()
{
    return AInputManager2::ms_pSingleton->GetButtonDown(AInputMap::ACTION_Use, m_oController);
}

TBOOL ATurretBob::IsSquirtPressed()
{
    TBOOL bResult = TFALSE;
    if (AInputManager2::ms_pSingleton->GetButtonDown(AInputMap::ACTION_Special, m_oController) || AInputManager2::ms_pSingleton->GetButtonDown(AInputMap::ACTION_Attack, m_oController) ||
        AInputManager2::ms_pSingleton->GetButtonDown(AInputMap::ACTION_Jump, m_oController))
        bResult = TTRUE;
    return bResult;
}

TBOOL ATurretBob::ReadStick(TVector4 &a_rvDirection)
{
    TBOOL bResult;
    TVector2 vStick;
    AInputManager2::ms_pSingleton->GetStick(&vStick, m_oController);
    if (vStick.x * vStick.x + vStick.y * vStick.y >= g_fEpsilon) {
        TVector3 vForward = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->GetMatrix().AsBasisVector3(BASISVECTOR_FORWARD);
        TVector3 vRight = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->GetMatrix().AsBasisVector3(BASISVECTOR_RIGHT);
        vRight.y = 0.0f;
        vForward.y = 0.0f;
        vForward.Normalize();
        vRight.Normalize();
        a_rvDirection.x = a_rvDirection.x + vRight.x * vStick.x + vForward.x * vStick.y;
        a_rvDirection.z = a_rvDirection.z + vRight.z * vStick.x + vForward.z * vStick.y;
        a_rvDirection.NormaliseXZ();
        bResult = TTRUE;
    } else {
        bResult = TFALSE;
    }
    return bResult;
}

void ATurretBob::Tick(TFLOAT a_fDeltaTime)
{
    AVisibleEntity::Tick(a_fDeltaTime);
    m_pBubbles->Update(a_fDeltaTime);
    switch (m_iEntityState) {
    case STATE_Idle:
        if (IsLeavePressed() == TTRUE) {
            if (!m_bIgnoreLeave) {
                SetState(STATE_End);
                break;
            }
        } else {
            m_bIgnoreLeave = TFALSE;
        }
    case STATE_Squirt: {
        if (IsSquirtPressed() == TTRUE)
            SetState(STATE_Squirt);
        else
            SetState(STATE_Idle);
        if (m_iEntityState == STATE_Squirt) {
            TMatrix44 oNozzle;
            GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iNozzleNode, &oNozzle);
            TMatrix44 oMatrix = GetTransform();
            oMatrix.RotateX2(m_fPitch);
            TVector4 vDirection = oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
            vDirection.w = 1.0f;
            m_pBubbles->Squirt(oNozzle.GetTranslation(), vDirection);
        }
        TVector4 vDirection = TVector4::VEC_ZERO;
        if (ReadStick(vDirection) == TTRUE) {
            TVector4 vFacing = GetTransform().AsBasisVector4(BASISVECTOR_FORWARD);
            TMatrix44 oMatrix = GetTransform();
            vFacing.w = 1.0f;
            TFLOAT fAngle = TMath::AngleBetweenXZ(vFacing, vDirection);
            if (TMath::Abs(fAngle) > 0.08f && m_fTurnSpeed < GetData()->m_fMaxTurnSpeed)
                m_fTurnSpeed += GetData()->m_fAcceleration * a_fDeltaTime;
            else if (TMath::Abs(fAngle) <= 0.3f && m_fTurnSpeed > GetData()->m_fMinTurnSpeed)
                m_fTurnSpeed -= GetData()->m_fDeceleration * a_fDeltaTime;
            if (m_fTurnSpeed < GetData()->m_fMinTurnSpeed)
                m_fTurnSpeed = GetData()->m_fMinTurnSpeed;
            if (m_fTurnSpeed > GetData()->m_fMaxTurnSpeed)
                m_fTurnSpeed = GetData()->m_fMaxTurnSpeed;
            if (fAngle > GetData()->m_fMinAngle) {
                TFLOAT fTurn = g_fPi * m_fTurnSpeed * a_fDeltaTime;
                if (fTurn > fAngle)
                    fTurn = fAngle;
                oMatrix.RotateY(fTurn);
                SetMatrix(oMatrix);
                m_pPlayer->SetMatrix(oMatrix);
                m_pPlayer->GetMotor()->SetFacing(GetTransform().AsBasisVector4(BASISVECTOR_FORWARD));
            } else if (fAngle < -GetData()->m_fMinAngle) {
                TFLOAT fTurn = -g_fPi * m_fTurnSpeed * a_fDeltaTime;
                if (fTurn < fAngle)
                    fTurn = fAngle;
                oMatrix.RotateY(fTurn);
                SetMatrix(oMatrix);
                m_pPlayer->SetMatrix(oMatrix);
                m_pPlayer->GetMotor()->SetFacing(GetTransform().AsBasisVector4(BASISVECTOR_FORWARD));
            } else {
                m_fTurnSpeed = 0.0f;
            }
        }
        break;
    }
    case STATE_Start:
        if (GetTimeInState() > GetPoseController()->GetPoseLength(STATE_Start))
            SetState(STATE_Idle);
        break;
    case STATE_End:
        if (GetTimeInState() > GetPoseController()->GetPoseLength(STATE_End))
            SetState(STATE_Hidden);
        break;
    case STATE_Thrown:
        if (m_pPlayer->GetMotor()->IsOnGround(0.3f) == TTRUE && m_pPlayer->GetMotor()->GetVelocity().y >= -g_fEpsilon)
            SetState(STATE_Hidden);
        break;
    case STATE_Hidden:
        break;
    }
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ATurretBob_Stripped()
{
    return -1.0f;
}
