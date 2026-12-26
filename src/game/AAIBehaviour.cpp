// Unit 0x7F15ED1C-0x7F15FFE8: AAIBehaviour, as in OpenToshi.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "game/AAIBehaviour.h"
#include "game/AAINavigator.h"
#include "game/ACharEntity.h"
#include "game/AConsoleVar.h"
#include "game/APathfindingComponent.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"
#include "game/AGndMotorComponent.h"
#include "toshi/TMath.h"
#include "game/AMoveConstants.h"
#include "toshi/TMathConstants.h"

static AConsoleVar s_cvBehaviourShowEnemy("behaviour_show_enemy", false);

AAIBehaviour::AAIBehaviour(ABaseEntity *a_pEntity)
    : AEntityComponent(a_pEntity), m_fScheduleTimer(0.0f), m_pSelectedEnemy(TNULL), m_iAttackType(-1), m_fAttackedTimer(0.0f)
{
}

AAIBehaviour::~AAIBehaviour()
{
    while (!m_oEnemies.IsEmpty()) {
        Enemy *pEnemy = m_oEnemies.Back();
        pEnemy->Remove();
        m_oEnemyPool.Delete(pEnemy);
    }
}

void AAIBehaviour::ResetComponent()
{
    m_bEnabled = GetCharOwner()->m_bHuman ^ 1;
    m_uiConditions = 0;
    m_uiFlags = 0;
    m_pSelectedEnemy = TNULL;
    m_fAttackedTimer = 0.0f;
    m_fScheduleTimer = GetAttackedTimeOut();
    ClearEnemyList();
}

void AAIBehaviour::OnScheduleFinished(TINT a_eSchedule, TINT a_iResult)
{
    if (a_iResult == 1)
        m_fScheduleTimer = GetAttackedTimeOut();
}

void AAIBehaviour::Tick(TFLOAT a_fDeltaTime)
{
    if (m_fScheduleTimer > 0.0f)
        m_fScheduleTimer -= a_fDeltaTime;
    UpdateMemory(a_fDeltaTime);
}

void AAIBehaviour::UpdateMemory(TFLOAT a_fDeltaTime)
{
    if (m_fAttackedTimer > 0.0f) {
        m_fAttackedTimer -= a_fDeltaTime;
        if (m_fAttackedTimer <= 0.0f)
            BeenAttackedTimedout();
    }
}

void AAIBehaviour::BeenAttackedTimedout()
{
    m_uiFlags &= ~FLAG_BeenAttacked;
}

void AAIBehaviour::JustBeenAttacked(ABaseEntity *a_pAttacker)
{
    TFLOAT fTime = GetBeenAttackedTime();
    m_uiFlags |= FLAG_BeenAttacked;
    m_fAttackedTimer = fTime;
}

ABaseEntity *AAIBehaviour::GetClosestEnemy(TBOOL a_bCurrent)
{
    Enemy *pEnemy = GetClosestEnemyNode(a_bCurrent);
    if (pEnemy != TNULL)
        return pEnemy->m_pEnemy;
    return TNULL;
}

AAIBehaviour::Enemy *AAIBehaviour::GetClosestEnemyNode(TBOOL a_bCurrent)
{
    TFLOAT fClosest = g_fMaxFloat;
    Enemy *pClosest = TNULL;
    EnemyList::Iterator it = m_oEnemies.Begin();
    EnemyList::Iterator itEnd = m_oEnemies.End();
    // Not used.
    m_oEnemies.Size();

    if (a_bCurrent == TTRUE) {
        while (it != itEnd) {
            TFLOAT fDistance = TVector4::DistanceSq(GetEntity()->GetPosition(), it->m_pEnemy->GetPosition());
            if (fDistance < fClosest) {
                pClosest = it;
                fClosest = fDistance;
            }
            ++it;
        }
    } else {
        while (it != itEnd) {
            Enemy *pEnemy = it;
            if (pEnemy->m_fDistance < fClosest) {
                fClosest = pEnemy->m_fDistance;
                pClosest = pEnemy;
            }
            ++it;
        }
    }
    return pClosest;
}

TFLOAT AAIBehaviour::CalculateEnemyThreat(Enemy *a_pEnemy, TFLOAT a_fMaxDistance, TFLOAT a_fMaxFrustration)
{
    return TMath::Max(0.0f, 1.0f - a_pEnemy->m_fDistance / a_fMaxDistance);
}

TBOOL AAIBehaviour::IsKnownEnemy(ABaseEntity *a_pEntity)
{
    EnemyList::Iterator it;
    EnemyList::Iterator itEnd;
    it = m_oEnemies.Begin();
    itEnd = m_oEnemies.End();
    while (it != itEnd) {
        if (it->m_pEnemy == a_pEntity)
            return TTRUE;
        ++it;
    }
    return TFALSE;
}

void AAIBehaviour::AddToEnemyList(ABaseEntity *a_pEntity)
{
    Enemy *pEnemy = TNULL;
    if (m_oEnemies.Size() == MAX_ENEMIES) {
        // The least threatening one is reused.
        pEnemy = m_oEnemies.Back();
        pEnemy->Remove();
    } else {
        pEnemy = m_oEnemyPool.New<Enemy>();
    }

    pEnemy->m_pEnemy = a_pEntity;
    pEnemy->m_fLostTime = 0.0f;
    pEnemy->m_fDistance = TVector4::Distance(GetEntity()->GetPosition(), a_pEntity->GetPosition());
    pEnemy->m_fThreatRating = 0.0f;
    m_oEnemies.Push(pEnemy);
    AddedNewEnemy(pEnemy);
}

void AAIBehaviour::RemoveFromEnemyList(Enemy *a_pEnemy)
{
    a_pEnemy->Remove();
    m_oEnemyPool.Delete(a_pEnemy);
    if (m_pSelectedEnemy == a_pEnemy->m_pEnemy)
        SetSelectedEnemy(TNULL);
}

void AAIBehaviour::ClearEnemyList()
{
    while (!m_oEnemies.IsEmpty()) {
        Enemy *pEnemy = m_oEnemies.Back();
        pEnemy->Remove();
        m_oEnemyPool.Delete(pEnemy);
    }
}

AAIBehaviour::Enemy *AAIBehaviour::FindInEnemyList(ABaseEntity *a_pEntity)
{
    EnemyList::Iterator it;
    EnemyList::Iterator itEnd;
    it = m_oEnemies.Begin();
    itEnd = m_oEnemies.End();
    while (it != itEnd) {
        if (it->m_pEnemy == a_pEntity)
            return it;
        ++it;
    }
    return TNULL;
}

ACharEntity *AAIBehaviour::GetCharOwner()
{
    return (ACharEntity *)m_pOwner;
}

TFLOAT AAIBehaviour::GetDistanceSqToClosestEnemy(TBOOL a_bCurrent)
{
    return GetDistanceSqTo(GetClosestEnemy(a_bCurrent));
}

TFLOAT AAIBehaviour::GetDistanceSqTo(ABaseEntity *a_pEntity)
{
    if (a_pEntity == TNULL)
        return -1.0f;
    return TVector4::DistanceSq(GetEntity()->GetPosition(), a_pEntity->GetPosition());
}

TINT AAIBehaviour::ChooseAttack(const TVector4 &a_rcPosition, TBOOL a_bSet, TBOOL a_bChooseRange)
{
    TUINT8 uiRanges;
    if (a_bChooseRange) {
        TFLOAT fMin0, fMax0, fMin1, fMax1, fMin2, fMax2;
        GetChooseAttackRange(&fMin0, &fMax0, 0);
        GetChooseAttackRange(&fMin1, &fMax1, 1);
        GetChooseAttackRange(&fMin2, &fMax2, 2);
        uiRanges = WithinRange(a_rcPosition, fMin0, fMax0);
        uiRanges |= WithinRange(a_rcPosition, fMin1, fMax1) << 1;
        uiRanges |= WithinRange(a_rcPosition, fMin2, fMax2) << 2;
    } else {
        uiRanges = WithinAttackRange(a_rcPosition, 0);
        uiRanges |= WithinAttackRange(a_rcPosition, 1) << 1;
        uiRanges |= WithinAttackRange(a_rcPosition, 2) << 2;
    }

    TINT iAttackType = GetAttackTypeForRanges(uiRanges);
    if (a_bSet)
        m_iAttackType = iAttackType;
    return iAttackType;
}

TINT AAIBehaviour::GetAttackTypeForRanges(TINT a_iRanges)
{
    switch (a_iRanges) {
    case 1:
    case 3:
    case 5:
    case 7:
        return ATTACKTYPE_Melee;
    case 2:
    case 6:
        return ATTACKTYPE_Ranged;
    case 4:
        return ATTACKTYPE_Special;
    default:
        return ATTACKTYPE_None;
    }
}

TBOOL AAIBehaviour::WithinAttackRange(const TVector4 &a_rcPosition, TINT a_iAttackType)
{
    if (a_iAttackType == ATTACKTYPE_None) {
        a_iAttackType = m_iAttackType;
        if (a_iAttackType == ATTACKTYPE_None)
            return TFALSE;
    }

    TFLOAT fMin, fMax;
    if (GetAttackRange(&fMin, &fMax, a_iAttackType))
        return WithinRange(a_rcPosition, fMin, fMax);
    return TFALSE;
}

TBOOL AAIBehaviour::WithinRange(const TVector4 &a_rcPosition, TFLOAT a_fMin, TFLOAT a_fMax)
{
    if (a_fMin == a_fMax && a_fMax == -1.0f)
        return TFALSE;

    TFLOAT fDistanceSq = TVector4::DistanceSq(GetEntity()->GetPosition(), a_rcPosition);
    TBOOL bWithin = TFALSE;
    if (a_fMin * a_fMin <= fDistanceSq)
        bWithin = fDistanceSq <= a_fMax * a_fMax;
    return bWithin;
}

TBOOL AAIBehaviour::GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    *a_pMin = *a_pMax = -1.0f;
    return TFALSE;
}

TBOOL AAIBehaviour::GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    *a_pMin = *a_pMax = -1.0f;
    return TFALSE;
}

TFLOAT AAIBehaviour::GetAttackRangeOptimal()
{
    return 2.0f;
}

TBOOL AAIBehaviour::FaceSelectedEnemy(TBOOL a_bUnused)
{
    return FaceEntity(m_pSelectedEnemy, TFALSE);
}

TBOOL AAIBehaviour::FaceEntity(ABaseEntity *a_pEntity, TBOOL a_bInstant)
{
    if (a_pEntity == TNULL)
        return TFALSE;

    TVector4 vFacing = a_pEntity->GetPosition() - GetEntity()->GetPosition();
    vFacing.NormaliseXZ();
    if (a_bInstant) {
        GetCharOwner()->GetMotor()->SetFacing(vFacing);
        return TTRUE;
    }
    return !GetCharOwner()->GetPathfinding()->GetNavigator()->FaceDirection(vFacing);
}

TBOOL AAIBehaviour::GetOptimalAttackPosition(TVector4 &a_rvOutPosition)
{
    ABaseEntity *pEnemy = m_pSelectedEnemy;
    if (pEnemy == TNULL)
        return TFALSE;

    TVector4 vOffset = GetEntity()->GetPosition() - pEnemy->GetPosition();
    vOffset.NormaliseXZ();
    vOffset.Multiply(GetAttackRangeOptimal());
    a_rvOutPosition = pEnemy->GetPosition() + vOffset;
    return TTRUE;
}

TBOOL AAIBehaviour::HasEnemies() const
{
    TBOOL bSet = TTRUE;
    if (!(m_uiFlags & FLAG_HasEnemies))
        bSet = TFALSE;
    return bSet;
}

TBOOL AAIBehaviour::GetAttackPoint(ABaseEntity *a_pEntity, TVector4 *a_pPoint, TFLOAT a_fGroundDistance)
{
    if (!a_pEntity->IsA(&ACharEntity::ms_oClass)) {
        *a_pPoint = a_pEntity->GetPosition();
        return TTRUE;
    }

    // A character in the air: the ground under it.
    TBOOL bOnGround = ((ACharEntity *)a_pEntity)->GetMotor()->IsOnGround(g_fOnGroundTime);
    *a_pPoint = a_pEntity->GetPosition();
    if (!bOnGround && !EntityGroundPosition(a_pPoint, a_fGroundDistance, a_pEntity->GetCollisionObject(), 0))
        return TFALSE;
    return TTRUE;
}

TBOOL AAIBehaviour::EntityGroundPosition(TVector4 *a_pPosition, TFLOAT a_fDistance, ACollisionObject *a_pIgnore, TINT a_iUnused)
{
    ACollisionObject *pHit = ACollisionManager2::GetSingleton()->CollideRaySolidFast(
        *a_pPosition, TVector4::VEC_POSY, a_fDistance, a_pIgnore, TNULL, 0, GetCharOwner()->GetCollisionMask(), 4);
    if (AGndMotorComponent::IsStandableCollisionObject(pHit, TVector4::VEC_ZERO)) {
        a_pPosition->y += a_fDistance;
        return TTRUE;
    }
    return TFALSE;
}

// Stand-ins for functions the linker removed (TSTRIPPED). Only their
// constants, -1.0f and 0.0f, are left.
static TSTRIPPED TFLOAT AAIBehaviour_Stripped1()
{
    return -1.0f;
}

static TSTRIPPED TFLOAT AAIBehaviour_Stripped2()
{
    return 0.0f;
}
