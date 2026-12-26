// Unit 0x7F141604-0x7F142298: AWildBoar.
#include <new>
#include "game/APickupData.h"
#include "game/APathfindingComponent.h"
#include "game/APickupSolid.h"
#include "game/APlayerEntity.h"
#include "game/AEntityIOPacket.h"
#include "game/AWildBoar.h"
#include "game/AWildBoarBehaviour.h"
#include "game/ACollisionObject.h"
#include "game/AGndMotorComponent.h"
#include "game/APlayerManager.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/AAttackMessage.h"
#include "game/ACollisionMasks.h"

// A random speed for something that is dropped (game/RandomVelocity.cpp).
TVector4 RandomVelocity(TINT a_iMinDivisor, TFLOAT a_fSpeed, TFLOAT a_fLift, TINT a_iMaxDivisor) __asm__("RandomVelocity__Fiffi");

TDEFINE_CLASS(AWildBoar, AEnemy, 0x10000, 16);

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AWildBoar_StrippedZero()
{
    return 0.0f;
}

AWildBoar::AWildBoar()
    : m_fTimer(0.0f), m_fSpeedUp(0.0f), m_fHiddenTime(0.0f), m_fHitTimer(0.0f), m_iNumDropped(0), m_bDroppedAll(TFALSE), m_fLastDistance(-1.0f)
{
}

AWildBoar::~AWildBoar() {}

void AWildBoar::Create() { AEnemy::Create(); }

void AWildBoar::SetActive(TBOOL a_bActive, TBOOL a_bHidden)
{
    AEnemy::SetActive(a_bActive, TFALSE);
    if (a_bActive) {
        m_fTimer = 0.0f;
        m_fSpeedUp = 0.0f;
        m_fLastDistance = -1.0f;
        m_iNumDropped = 0;
        m_bDroppedAll = TFALSE;
        m_pSchedule->StartSchedule(25);
        SetAlpha(1.0f);
        GetPathfinding()->m_iCollisionFlags = 4;
        m_iCollisionMask = CollisionMask_Phased;
        GetCollisionObject()->m_iGroups = CollisionMask_Solid & ~CollisionMask_Props;
    }
}

void AWildBoar::OnDataLoad()
{
    SetBBox(*GetData()->m_pvHalfSize);
    AEnemy::OnDataLoad();
}

void AWildBoar::CreateBehaviour() { m_pBehaviour = new AWildBoarBehaviour(this); }

void AWildBoar::CreateSchedule() { m_pSchedule = new AWildBoarSchedule(this); }

const TCHAR *AWildBoar::GetModelName() { return GetData()->m_szModelName; }
TINT AWildBoar::GetMaxLife() { return GetData()->m_iMaxLife; }
TFLOAT AWildBoar::GetWalkSpeed() { return GetRunSpeed(); }

TFLOAT AWildBoar::GetRunSpeed() { return GetData()->m_fMinSpeed * (1.0f - m_fSpeedUp) + GetData()->m_fMaxSpeed * m_fSpeedUp; }

TFLOAT AWildBoar::GetVisualRange() { return GetData()->m_fVisualRange; }
TINT AWildBoar::GetMaxTasks() { return 0; }
TFLOAT AWildBoar::GetWidthScale() { return GetData()->m_fWidthScale; }
TFLOAT AWildBoar::GetFleeRange() { return GetData()->m_fFleeRange; }
TFLOAT AWildBoar::GetRecoilFactor() { return 0.0f; }

void AWildBoar::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_PlayerAttack || a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_PropAttack) {
        if (m_fHitTimer > 0.0f)
            return;
        m_fHitTimer = 2.5f;
    }
    AEnemy::HandleEntityIO(a_pCaller, a_rcPacket);
}

void AWildBoar::Tick(TFLOAT a_fDeltaTime)
{
    AEnemy::Tick(a_fDeltaTime);
    if (m_fHitTimer > 0.0f)
        m_fHitTimer -= a_fDeltaTime;
    if ((GetFlags() & AEntityFlags::LOD_Mask) != AEntityFlags::LOD_High && m_iEntityState != STATE_Appear) {
        if (m_fHiddenTime < GetData()->m_fMaxHiddenTime)
            m_fHiddenTime += a_fDeltaTime;
        else
            ReleaseToWrapper();
        return;
    }
    m_fHiddenTime = 0.0f;
    if (m_iEntityState == STATE_Run) {
        CheckMeleeCollision(0.0f, AEntityIOPacket::MESSAGE_EnemyAttack, AAttackMessage::ATTACK_WildBoar, GetData()->m_fHitMinDot, GetData()->m_fHitRadius, GetHalfSize().y * 2.0f, 0.0f,
                            GetData()->m_iDamage, GetData()->m_iRecoil);
        if (IsAtLastPathPoint()) {
            // It fades out on the way to the end.
            if (m_fLastDistance == -1.0f) {
                m_fLastDistance = TVector4::Distance(GetPosition(), GetPathPoint());
            } else {
                TFLOAT fRatio = TVector4::Distance(GetPosition(), GetPathPoint()) / m_fLastDistance;
                fRatio = TMath::Max(0.0f, fRatio);
                fRatio = TMath::Min(1.0f, fRatio);
                SetAlpha(fRatio);
            }
        }
    }
}

void AWildBoar::OnEnterState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_Run:
        if (m_iNumDropped < GetData()->m_iNumPickups)
            m_fTimer = 0.0f;
        AEnemy::OnEnterState(STATE_Run);
        break;
    case STATE_Recoil1:
        if (!m_bDroppedAll) {
            DropAllPickups();
            m_bDroppedAll = TTRUE;
        }
        GetMotor()->Launch(TVector4::VEC_NEGY * GetData()->m_fRecoilSpeed, 0.0f, 0.0f, TTRUE);
        AEnemy::OnEnterState(STATE_Recoil1);
        break;
    case STATE_Appear:
        m_fHitTimer = 2.5f;
        GetMotor()->Launch(TVector4::VEC_NEGY * GetData()->m_fAppearSpeed, 0.0f, 0.0f, TTRUE);
        break;
    default:
        AEnemy::OnEnterState(a_iState);
        break;
    }
}

void AWildBoar::InitMoveState() { SetState(STATE_Run); }

TBOOL AWildBoar::UpdateMoveState(TFLOAT a_fDeltaTime)
{
    if (m_iNumDropped >= GetData()->m_iNumPickups) {
        if (m_fTimer < 4.0f) {
            m_fTimer += a_fDeltaTime;
            m_fSpeedUp = m_fTimer * 0.25f;
            if (m_fTimer >= 4.0f)
                m_fSpeedUp = 1.0f;
        }
    } else if (m_fTimer < GetData()->m_fDropInterval) {
        m_fTimer += a_fDeltaTime;
    } else {
        DropPickup(0);
        m_fTimer = 0.0f;
    }
    return TFALSE;
}

ABaseEntity *AWildBoar::GetClosestPlayer()
{
    APlayerEntity *apPlayers[4];
    APlayerManager::ms_pSingleton->GetCharacters(apPlayers);
    TFLOAT fClosest = GetVisualRange() * GetVisualRange();
    APlayerEntity *pClosest = TNULL;
    for (TINT i = 0; i < 4; i++) {
        if (apPlayers[i] && apPlayers[i]->m_bHuman) {
            TFLOAT fDistance = TVector4::DistanceSqXZ(apPlayers[i]->GetPosition(), GetPosition());
            if (fDistance < fClosest) {
                pClosest = apPlayers[i];
                fClosest = fDistance;
            }
        }
    }
    return pClosest;
}

TBOOL AWildBoar::UpdateIdleState(TFLOAT a_fDeltaTime) { return TTRUE; }

void AWildBoar::InitAppearState() { SetState(STATE_Appear); }

TBOOL AWildBoar::UpdateAppearState(TFLOAT a_fDeltaTime) { return HasStateTimedOut(); }

void AWildBoar::DropPickup(TINT a_iType)
{
    if (m_iNumDropped < GetData()->m_iNumPickups || a_iType == 1) {
        TVector4 vVelocity = RandomVelocity(2, GetData()->m_fDropSpeed, GetData()->m_fDropSpeedUp, 4);
        APickup *pPickup = APickupData::ms_pSingleton->GetPickup(a_iType);
        if (pPickup) {
            pPickup->SetPosition(GetPosition());
            pPickup->SetMatrix(m_oMatrix);
            pPickup->Drop(this, vVelocity);
            pPickup->SetVisible(TTRUE);
            if (pPickup->IsA(&APickupSolid::ms_oClass))
                ((APickupSolid *)pPickup)->StartDying();
            m_iNumDropped++;
        }
    }
}

void AWildBoar::DropAllPickups()
{
    while (m_iNumDropped < GetData()->m_iNumPickups)
        DropPickup(0);
    DropPickup(1);
}

void AWildBoar::ApplyRecoil(TINT a_iRecoil, const TVector4 &a_rcDirection) { OnRecoil(RECOIL_1); }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AWildBoar_Stripped()
{
    return -1.0f;
}

inline TBOOL AWildBoar::IsDead() { return TFALSE; }
inline TINT AWildBoar::GetSquad() { return 22; }
