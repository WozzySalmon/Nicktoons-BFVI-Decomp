// Unit 0x7F12D094-0x7F12E2AC: APropWindZone, a box with wind.
#include <new>
#include "game/AEntityIOPacket.h"
#include "game/APlayerEntity.h"
#include "game/APropWindZone.h"
#include "game/AEntityParams.h"
#include "game/AGndMotorComponent.h"
#include "game/AAttackMessage.h"
#include "toshi/TMemory.h"
#include "toshi/TVector3.h"

extern const TFLOAT g_fOnGroundTime;

TDEFINE_CLASS(APropWindZone, AInvisibleEntity, 0x10000, 16);
T2DList<APropWindZone::Victim> APropWindZone::ms_oFreeVictims;

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT APropWindZone_StrippedZero()
{
    return 0.0f;
}

APropWindZone::APropWindZone()
    : m_iType(1), m_bWindOn(TTRUE), m_bBlowing(TTRUE), m_fOnDuration(-1.0f), m_fOffDuration(0.0f)
{
}

inline void APropWindZone::AddFreeVictims()
{
    for (TINT i = 0; i < NUM_VICTIMS; i++)
        ms_oFreeVictims.PushBack(new Victim());
}

void APropWindZone::InitialiseStatic()
{
    AddFreeVictims();
}

void APropWindZone::DeinitialiseStatic()
{
    ms_oFreeVictims.DeleteAll();
}

APropWindZone::~APropWindZone()
{
    while (!m_oVictims.IsEmpty())
        ms_oFreeVictims.PushBack(m_oVictims.PopBack());
}

void APropWindZone::ProcessParams(AEntityParams *a_pProperties)
{
    AInvisibleEntity::ProcessParams(a_pProperties);
    ATriggerUtil::ProcessParams(a_pProperties);
    TINT iType;
    a_pProperties->GetValue(&iType, "Type");
    m_iType = iType;
    a_pProperties->GetBoolValue(&m_bWindOn, "WindOn");
    a_pProperties->GetValue(&m_fOnDuration, "OnDuration");
    a_pProperties->GetValue(&m_fOffDuration, "OffDuration");
}

void APropWindZone::PostCreate()
{
    ATriggerUtil::PostCreate();
}

void APropWindZone::SetPosition(const TVector4 &a_rcPosition)
{
    AInvisibleEntity::SetPosition(a_rcPosition);
    TVector4 vOffset;
    vOffset.Set(GetTransform().AsBasisVector3(BASISVECTOR_UP) * GetCollisionObject()->m_vHalfSize.y);
    m_pCollision->SetCenter(a_rcPosition - vOffset);
}

TVector4 APropWindZone::GetBasePosition()
{
    if (m_pCollision)
        return m_pCollision->m_vCenter;
    return AInvisibleEntity::GetBasePosition();
}

void APropWindZone::SetMatrix(const TMatrix44 &a_rcMatrix)
{
    AInvisibleEntity::SetMatrix(a_rcMatrix);
    if (m_pCollision->IsOriented()) {
        TMatrix44 oMatrix = a_rcMatrix;
        oMatrix.SetTranslation3(0.0f, 0.0f, 0.0f);
        m_pCollision->SetMatrix(oMatrix);
    }
}

void APropWindZone::Tick(TFLOAT a_fDeltaTime)
{
    if (m_bWindOn && m_fOnDuration > 0.0f) {
        m_fTimer -= a_fDeltaTime;
        if (m_fTimer <= 0.0f) {
            m_bBlowing ^= 1;
            m_fTimer = m_bBlowing ? m_fOnDuration : m_fOffDuration;
            TriggerAllTargets(this);
        }
    }
    if (!m_oVictims.IsEmpty()) {
        T2DList<Victim>::Iterator it = m_oVictims.Begin();
        while (it != m_oVictims.End()) {
            Victim *pVictim = it;
            ++it;
            if (!pVictim->m_bTouched) {
                pVictim->Remove();
                ms_oFreeVictims.PushBack(pVictim);
            } else {
                pVictim->m_bTouched = TFALSE;
                pVictim->m_vWind += GetTransform().AsBasisVector4(BASISVECTOR_FORWARD) * a_fDeltaTime * GetAcceleration(GetWindType(pVictim->m_pPlayer));
                pVictim->m_vWind.ClampLength(GetMaxSpeed(GetWindType(pVictim->m_pPlayer)));
            }
        }
    }
    AInvisibleEntity::Tick(a_fDeltaTime);
}

void APropWindZone::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Trigger) {
        SetWindOn(m_bWindOn ^ 1);
    } else if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Touched) {
        if (m_bWindOn && m_bBlowing) {
            if (a_pCaller->GetFlags() & AEntityFlags::FLAG_Player) {
                Wind oWind;
                Wind *pWind = &oWind;
                TVector4 vForward;
                vForward = GetTransform().AsBasisVector4(BASISVECTOR_FORWARD);
                TVector4 vPlayer = a_pCaller->GetPosition() - GetBasePosition();
                oWind.m_bAtEnd = GetTransform().AsBasisVector4(BASISVECTOR_FORWARD).DotProduct3(vPlayer) > GetHalfSize().z - 1.0f;
                AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_Wind, pWind);
                a_pCaller->HandleEntityIO(this, oPacket);
            } else if (a_pCaller->IsFlagged(AEntityFlags::FLAG_Enemy)) {
                const TVector4 &rcPosition = *(const TVector4 *)a_rcPacket.m_pData;
                TVector4 vDirection;
                vDirection = a_pCaller->GetPosition() - GetPosition();
                vDirection.NormaliseXZ();
                AAttackMessage oHit(AAttackMessage::ATTACK_Other, rcPosition, 0, 3, vDirection, 0);
                AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_PropAttack, &oHit);
                a_pCaller->HandleEntityIO(this, oPacket);
            }
        }
    } else if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_TurnOff) {
        SetWindOn(TFALSE);
    }
}

void APropWindZone::SetWindOn(TBOOL a_bOn)
{
    if (m_bWindOn != a_bOn) {
        TriggerAllTargets(this);
        m_bWindOn = a_bOn;
    }
    if (m_bWindOn) {
        m_bBlowing = TTRUE;
        m_fTimer = m_fOnDuration;
    }
}

TVector4 APropWindZone::GetReactionForce(void *a_pUnused, ABaseEntity *a_pEntity)
{
    if ((a_pEntity->GetFlags() & AEntityFlags::FLAG_Player) && m_bWindOn == TTRUE && m_bBlowing == TTRUE) {
        Victim *pVictim = TNULL;
        T2DList<Victim>::Iterator it = m_oVictims.Begin();
        T2DList<Victim>::Iterator itEnd = m_oVictims.End();
        for (; it != itEnd; ++it) {
            if (a_pEntity->m_iEntityID == it->m_pPlayer->m_iEntityID) {
                pVictim = it;
                pVictim->m_bTouched = TTRUE;
                break;
            }
        }
        if (!pVictim) {
            if (ms_oFreeVictims.IsEmpty())
                AddFreeVictims();
            pVictim = ms_oFreeVictims.PopBack();
            pVictim->m_bTouched = TTRUE;
            pVictim->m_pPlayer = (APlayerEntity *)a_pEntity;
            pVictim->m_vWind = TVector4::VEC_ZERO;
            m_oVictims.PushBack(pVictim);
        }
        if (pVictim->m_pPlayer->IsRecoilState(pVictim->m_pPlayer->m_iEntityState) || pVictim->m_pPlayer->IsDeadState(pVictim->m_pPlayer->m_iEntityState)) {
            pVictim->m_bTouched = TFALSE;
            return TVector4(0.0f, -0.1f, 0.0f, 1.0f);
        }
        if (pVictim->m_pPlayer->GetMotor()->IsOnGround(g_fOnGroundTime) &&
            (GetWindType(pVictim->m_pPlayer) == 0 || pVictim->m_vWind.y + pVictim->m_fLastSpeedY > 0.0f))
            pVictim->m_vWind.y = 0.0f;
        {
            TVector4 vVelocity = pVictim->m_pPlayer->GetMotor()->GetVelocity();
            if (vVelocity.y < 0.0f) {
                pVictim->m_vWind.y = vVelocity.y;
                vVelocity.y = 0.0f;
                pVictim->m_pPlayer->GetMotor()->SetVelocity(vVelocity);
            }
        }
        TFLOAT fAlong = TVector4::DotProduct3(GetTransform().AsBasisVector4(BASISVECTOR_FORWARD), a_pEntity->GetPosition() - GetBasePosition());
        TFLOAT fMaxSpeed = GetMaxSpeed(GetWindType(pVictim->m_pPlayer));
        if (fAlong > GetHalfSize().z - 1.0f && pVictim->m_pPlayer->GetMotor()->m_fTerminalVelocity < fMaxSpeed) {
            // It gets slower towards the end.
            pVictim->m_vWind.ClampLength(fMaxSpeed - (fMaxSpeed - pVictim->m_pPlayer->GetMotor()->m_fTerminalVelocity) * (1.0f - (GetHalfSize().z - fAlong)));
        }
        pVictim->m_fLastSpeedY = pVictim->m_pPlayer->GetMotor()->GetVelocity().y;
        return pVictim->m_vWind;
    }
    return TVector4::VEC_ZERO;
}

TINT APropWindZone::GetWindType(APlayerEntity *a_pPlayer)
{
    TBOOL bFlag1000 = TTRUE;
    if (!(a_pPlayer->m_uiPlayerFlags & 0x1000))
        bFlag1000 = TFALSE;
    if (bFlag1000)
        return 1;
    return m_iType;
}

TFLOAT APropWindZone::GetAcceleration(TINT a_iType)
{
    switch (a_iType) {
    case 1:
        return GetData()->m_fAcceleration1;
    case 0:
        return GetData()->m_fAcceleration0;
    default:
        return 0.0f;
    }
}

TFLOAT APropWindZone::GetMaxSpeed(TINT a_iType)
{
    switch (a_iType) {
    case 1:
        return GetData()->m_fMaxSpeed1;
    case 0:
        return GetData()->m_fMaxSpeed0;
    default:
        return 0.0f;
    }
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT APropWindZone_Stripped()
{
    return -1.0f;
}
