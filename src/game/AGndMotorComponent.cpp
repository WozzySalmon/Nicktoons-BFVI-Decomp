// Unit 0x7F0BE9A4-0x7F0C1DC4: the ground motor of the characters
// (include/game/AGndMotorComponent.h), from OpenToshi's AGndMotorComponent.
#include <new>
#include "toshi/TTextureNames.h"
#include <string.h>
#include "toshi/TMemory.h"
#include "game/AAINavigator.h"
#include "game/AEntityIOPacket.h"
#include "game/AEntityTouch.h"
#include "game/AIMoveGoal.h"
#include "game/APathfindingComponent.h"
#include "game/APropPlatform.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"
#include "game/AGndMotorComponent.h"
#include "toshi/TMath.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"
#include "toshi/TVector2.h"
#include "game/AMoveConstants.h"
#include "toshi/TMathConstants.h"

// A character this close to the ground stands on it.
extern const TFLOAT g_fOnGroundTime = 0.03f;

AGndMotorComponent::Data *AGndMotorComponent::sm_pData = TNULL;
TTRB *AGndMotorComponent::sm_pTRB = TNULL;

extern "C" TFLOAT __ieee754_sqrtf(TFLOAT a_fValue); // sqrtf

// The steepest ground it stands on.
static TFLOAT s_fMinGroundDot = g_fGroundCos;

// Collects what UpdateTouches' sweeps touch (0x48 bytes; OpenToshi's).
class EntityContactFunctor : public ACollisionFunctor {
public:
    EntityContactFunctor(AMoveHelperTouchList *a_pTouched) : m_pTouched(a_pTouched) { m_szGroup[0] = '\0'; }
    virtual ~EntityContactFunctor() {}
    virtual TBOOL HitNonSolidObject(ACollisionObject *a_pObject)
    {
        if (m_pTouched)
            m_pTouched->Add(a_pObject, TVector4::VEC_ZERO, "");
        return TFALSE;
    }
    virtual void HitGroup(const TString8 &a_rcGroupName, TINT a_iSurface) { strcpy(m_szGroup, a_rcGroupName.m_pBuffer); }

    AMoveHelperTouchList *m_pTouched; // 0x4
    TCHAR m_szGroup[0x40];    // 0x8
};

// The functor of the search for the ground (0x80 bytes; OpenToshi's).
class GroundProbeCollideFunctor2 : public ACollisionFunctor {
public:
    GroundProbeCollideFunctor2(AMoveHelperTouchList *a_pTouched) : m_pTouched(a_pTouched), m_iSurface(0), m_bHasTriangle(TFALSE)
    {
        m_szGroup[0] = '\0';
    }
    virtual ~GroundProbeCollideFunctor2() {}
    virtual TBOOL HitNonSolidObject(ACollisionObject *a_pObject)
    {
        if (m_pTouched)
            m_pTouched->Add(a_pObject, TVector4::VEC_ZERO, "");
        return TFALSE;
    }
    virtual TBOOL PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle)
    {
        if (-a_rcNormal.y >= s_fMinGroundDot) {
            if (a_pTriangle) {
                m_bHasTriangle = TTRUE;
                m_avTriangle[0] = a_pTriangle[0];
                m_avTriangle[1] = a_pTriangle[1];
                m_avTriangle[2] = a_pTriangle[2];
            }
            return TFALSE;
        }
        return TTRUE;
    }
    virtual TBOOL PreFilterSweptSpherePoly(const TVector4 &a_rcNormal) { return -a_rcNormal.y < s_fMinGroundDot; }
    virtual TBOOL PreFilterSpherePoly(const TVector4 &a_rcNormal) { return -a_rcNormal.y < s_fMinGroundDot; }
    virtual TBOOL PreFilterAABBPoly(const TVector4 &a_rcNormal) { return -a_rcNormal.y < s_fMinGroundDot; }
    virtual void HitGroup(const TString8 &a_rcGroupName, TINT a_iSurface)
    {
        strcpy(m_szGroup, a_rcGroupName.m_pBuffer);
        m_iSurface = a_iSurface;
    }

    AMoveHelperTouchList *m_pTouched; // 0x4
    TCHAR m_szGroup[0x40];    // 0x8
    TINT m_iSurface;          // 0x48
    TBOOL m_bHasTriangle;     // 0x4C
    TVector4 m_avTriangle[3]; // 0x50
};

AGndMotorComponent::AGndMotorComponent(ABaseEntity *a_pOwner)
    : AEntityComponent(a_pOwner), m_vAcceleration(TVector4::VEC_ZERO), m_vVelocity(TVector4::VEC_ZERO), m_fSpeed(3.0f),
      m_fTerminalVelocity(20.0f), m_iState(STATE_InAir), m_fGroundDistance(0.0f), m_vGroundNormal(TVector4::VEC_NEGY),
      m_pGroundObject(TNULL), m_bHasReactionForce(TFALSE), m_fCurrentSpeed(0.0f), m_vFacing(TVector4::VEC_POSZ),
      m_vDesiredFacing(TVector4::VEC_POSZ), m_fLaunchTime(0.0f), m_fLaunchDrag(0.0f), m_iMoveType(MOVETYPE_Walk),
      m_fMoveDeltaTime(0.0f), m_iStuckCount(0), m_fLastGroundVelocityY(0.0f), m_uiFlags(0), m_pSurface(TNULL), m_iMoveResult(3)
{
    m_pSurface = GetDefaultSurface();
}

AGndMotorComponent::~AGndMotorComponent()
{
}

void AGndMotorComponent::InitialiseData()
{
    TString8 strPath("data/entities/GlobalData/AMovementComponentData.trb");
    sm_pTRB = new TTRB();
    if (sm_pTRB->Load(strPath.GetBuffer(), 0) != TTRB::ERROR_OK) {
        delete sm_pTRB;
        sm_pTRB = TNULL;
        return;
    }
    sm_pData = (Data *)sm_pTRB->GetSymbolAddress("Main");
}

void AGndMotorComponent::DeinitialiseData()
{
    delete sm_pTRB;
    sm_pTRB = TNULL;
    sm_pData = TNULL;
}

void AGndMotorComponent::ResetComponent()
{
    m_vVelocity = TVector4::VEC_ZERO;
    m_fCurrentSpeed = 0.0f;
    m_fLaunchTime = 0.0f;
    m_uiFlags = 0;
    m_iState = STATE_InAir;
    m_fLastGroundVelocityY = 0.0f;
}

void AGndMotorComponent::UpdateTouches(TFLOAT a_fDeltaTime)
{
    const TFLOAT fRange = 0.05f;
    TVector4 vPosition = GetEntity()->GetBasePosition();
    TVector4 vNormal;
    TFLOAT fDistance = fRange;
    EntityContactFunctor oFunctor(&m_oTouched);
    TFLOAT fStep;
    ACollisionObject *pObject = ACollisionManager2::GetSingleton()->CollideSweptAABB(
        vPosition, GetEntity()->GetHalfSize(), TVector4::VEC_POSY, fDistance, vNormal, 0.0f, fStep, GetEntity()->GetCollisionObject(),
        &oFunctor, 2, GetEntity()->GetCollisionMask(), 0x27);
    if (pObject)
        m_oTouched.Add(pObject, vNormal, oFunctor.m_szGroup);
    fDistance = fRange;
    pObject = ACollisionManager2::GetSingleton()->CollideSweptAABB(
        vPosition, GetEntity()->GetHalfSize(), TVector4::VEC_NEGY, fDistance, vNormal, 0.0f, fStep, GetEntity()->GetCollisionObject(),
        &oFunctor, 2, GetEntity()->GetCollisionMask(), 0x27);
    if (pObject)
        m_oTouched.Add(pObject, vNormal, oFunctor.m_szGroup);
}

// Is it an entity's box?
static inline TBOOL IsEntityObject(const ACollisionObject *a_pObject)
{
    return a_pObject->m_iType == 1 || a_pObject->m_iType == 2;
}

void AGndMotorComponent::UpdateGroundContact(TFLOAT a_fDeltaTime)
{
    GroundContactInfo oContact;
    oContact.m_iSurface = 0;
    m_uiFlags &= ~FLAG_InsideTriangle;
    if (FindGroundContact(0.5f, &oContact) == TTRUE) {
        if (IsEntityObject(oContact.m_pObject)) {
            m_iState = STATE_OnEntity;
            m_pGroundObject = oContact.m_pObject->m_pOwner;
        } else {
            m_iState = STATE_OnTerrain;
            m_pGroundObject = TNULL;
            if (oContact.m_uiFlags & GroundContactInfo::FLAG_InsideEdges)
                m_uiFlags |= FLAG_InsideTriangle;
        }
        m_vGroundNormal = oContact.m_vNormal;
        m_fGroundDistance = oContact.m_fDistance;
        m_pSurface = GetSurface(oContact.m_iSurface);
    } else {
        m_pGroundObject = TNULL;
        m_iState = STATE_InAir;
        m_fGroundDistance = g_fMaxFloat;
        m_pSurface = GetDefaultSurface();
    }
}

TBOOL AGndMotorComponent::GetClosestPointOnSegment2D(const TVector2 &a_rcStart, const TVector2 &a_rcEnd, const TVector2 &a_rcPoint,
                                               TVector2 &a_rvOut)
{
    TVector2 vToPoint = a_rcPoint - a_rcStart;
    TVector2 vEdge = a_rcEnd - a_rcStart;
    TFLOAT fLenSq = vEdge.MagnitudeSq();
    if (fLenSq <= g_fEpsilon)
        return TFALSE;
    TFLOAT fAlong = vToPoint.DotProduct(vEdge);
    if (fAlong < 0.0f)
        return TFALSE;
    TFLOAT fLength = __ieee754_sqrtf(fLenSq);
    TFLOAT fInvLength = 1.0f / fLength;
    fAlong *= fInvLength;
    if (fAlong >= 0.0f && fAlong <= fLength) {
        vEdge.Multiply(fInvLength);
        a_rvOut = a_rcStart + vEdge * fAlong;
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AGndMotorComponent::FindGroundContact(TFLOAT a_fTolerance, GroundContactInfo *a_pContact)
{
    TVector4 vNormal;
    GroundProbeCollideFunctor2 oFunctor(&m_oTouched);
    // A flat box from the bottom of the entity, swept down.
    const TFLOAT fHeight = 0.2f;
    TVector4 vHalfSize = GetEntity()->GetHalfSize();
    TVector4 vStart = GetEntity()->GetBasePosition();
    vStart.y = vStart.y + vHalfSize.y - fHeight;
    vHalfSize.y = fHeight;
    TFLOAT fStep;
    ACollisionObject *pObject = ACollisionManager2::GetSingleton()->CollideSweptAABB(
        vStart, vHalfSize, TVector4::VEC_POSY, a_fTolerance, vNormal, 0.0f, fStep, GetEntity()->GetCollisionObject(), &oFunctor, 0,
        GetEntity()->GetCollisionMask(), 4);
    if (pObject) {
        if (a_pContact) {
            a_pContact->m_pObject = pObject;
            a_pContact->m_vNormal = vNormal;
            a_pContact->m_fDistance = TMath::Max(a_fTolerance, 0.0f);
            a_pContact->m_iSurface = oFunctor.m_iSurface;
            a_pContact->m_uiFlags &= ~(GroundContactInfo::FLAG_HasTriangle | GroundContactInfo::FLAG_InsideEdges);
            if (oFunctor.m_bHasTriangle) {
                a_pContact->m_uiFlags |= GroundContactInfo::FLAG_HasTriangle;
                // Is it above the triangle and away from its edges?
                const TVector4 &rPosition = GetEntity()->GetPosition();
                TVector2 vPosition(rPosition.x, rPosition.z);
                TVector2 vClosest;
                TBOOL bNearEdge = TFALSE;
                for (TINT i = 0; i < 3; i++) {
                    TVector2 vA(oFunctor.m_avTriangle[i].x, oFunctor.m_avTriangle[i].z);
                    TINT iNext = (i + 1) % 3;
                    TVector2 vB(oFunctor.m_avTriangle[iNext].x, oFunctor.m_avTriangle[iNext].z);
                    if (GetClosestPointOnSegment2D(vA, vB, vPosition, vClosest)) {
                        if (vPosition.DistanceSq(vClosest) < 0.2f * 0.2f) {
                            bNearEdge = TTRUE;
                            break;
                        }
                    } else {
                        bNearEdge = TTRUE;
                        break;
                    }
                }
                if (!bNearEdge)
                    a_pContact->m_uiFlags |= GroundContactInfo::FLAG_InsideEdges;
            }
        }
        if (a_fTolerance < g_fOnGroundTime)
            m_oTouched.Add(pObject, vNormal, oFunctor.m_szGroup);
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AGndMotorComponent::IsOnGround(TFLOAT a_fDistance)
{
    return m_iState != STATE_InAir && m_fGroundDistance < a_fDistance;
}

void AGndMotorComponent::UpdateCharacterMovement(TFLOAT a_fDeltaTime)
{
    GetEntity()->GetPathfinding()->GetObstruction().Reset();
    m_iMoveResult = MOVERESULT_Moving;
    TVector4 vGroundVelocity = TVector4::VEC_ZERO;
    // Nothing moves it.
    TBOOL bFreeMove;
    if (!GetEntity()->GetPathfinding()->IsEnabled())
        bFreeMove = m_vAcceleration.MagnitudeSq() < g_fEpsilon;
    else
        bFreeMove = !GetEntity()->GetPathfinding()->GetNavigator()->IsMoving();
    if (!IsOnGround(g_fOnGroundTime))
        m_vAcceleration.y += GetGravity();
    else if (m_vVelocity.y >= -g_fEpsilon)
        m_vVelocity.y = 0.0f;
    if (m_fLaunchTime > 0.0f) {
        m_fLaunchTime -= a_fDeltaTime;
        if (!IsOnGround(g_fOnGroundTime))
            m_vVelocity.y += GetGravity() * GetTraction().y * a_fDeltaTime;
        if (m_fLaunchDrag > 0.0f) {
            TVector4 vDrag = m_vVelocity;
            vDrag.Normalise();
            vDrag *= m_fLaunchDrag * a_fDeltaTime;
            for (TINT i = 0; i < 3; i++) {
                if (TMath::Abs(m_vVelocity[i]) > TMath::Abs(vDrag[i]))
                    m_vVelocity[i] -= vDrag[i];
                else if (TMath::Abs(vDrag[i]) > 0.0f)
                    vDrag[i] = 0.0f;
            }
        }
    } else {
        m_vVelocity += m_vAcceleration * GetTraction() * a_fDeltaTime;
        if (bFreeMove == TTRUE) {
            if (m_vVelocity.MagnitudeSq() > 0.0f) {
                // Friction slows it down, but never turns it back.
                TVector4 vFriction = m_vVelocity;
                vFriction.Normalise();
                vFriction.Multiply(GetFriction() * a_fDeltaTime);
                for (TINT i = 0; i < 3; i++) {
                    if (TMath::Abs(m_vVelocity[i]) > TMath::Abs(vFriction[i]))
                        m_vVelocity[i] -= vFriction[i];
                    else if (TMath::Abs(vFriction[i]) > 0.0f)
                        m_vVelocity[i] = 0.0f;
                }
            }
        } else if (!GetEntity()->GetPathfinding()->IsEnabled()) {
            m_vFacing = m_vVelocity;
            m_vFacing.NormaliseXZ();
        }
        if (IsFlagged(FLAG_ClampLength) == TTRUE)
            m_vVelocity.ClampLength(m_fSpeed);
        else
            m_vVelocity.ClampLengthXZ(m_fSpeed);
    }
    if (m_vVelocity.y > m_fTerminalVelocity)
        m_vVelocity.y = m_fTerminalVelocity;

    // What it touches pushes it.
    m_vAcceleration = TVector4::VEC_ZERO;
    m_bHasReactionForce = TFALSE;
    TBOOL bOnEntity = TFALSE;
    TINT iMask = GetEntity()->GetCollisionMask();
    for (TINT i = 0; i < m_oTouched.Size(); i++) {
        ACollisionObject *pObject = m_oTouched.m_aItems[i].m_pObject;
        if (IsEntityObject(pObject) == TTRUE) {
            ABaseEntity *pOwner = (ABaseEntity *)pObject->m_pOwner;
            if (pObject->IsInGroup(iMask) == TTRUE) {
                if (m_fGroundDistance <= 0.03f) {
                    TVector4 vForce = pOwner->GetReactionForce(&m_vVelocity, GetEntity());
                    if (!pOwner->IsA(&APropPlatform::ms_oClass) || TMath::Abs(vForce.y) < 30.0f)
                        vGroundVelocity += vForce;
                }
                bOnEntity = TTRUE;
            } else {
                m_bHasReactionForce = TTRUE;
                TVector4 vForce = pOwner->GetReactionForce(&m_vVelocity, GetEntity());
                vGroundVelocity += vForce;
            }
        }
    }
    // It keeps the speed of a lift that it leaves.
    if (!IsOnGround(g_fOnGroundTime) && vGroundVelocity.MagnitudeSq() <= g_fEpsilon && m_fLaunchTime <= 0.0f) {
        TFLOAT fVelocityY = m_fLastGroundVelocityY + m_vVelocity.y;
        if (fVelocityY > -9.0f)
            m_vVelocity.y = fVelocityY;
    }
    m_fLastGroundVelocityY = vGroundVelocity.y;

    TVector4 vMove = m_vVelocity + vGroundVelocity;
    if ((m_iState == STATE_OnTerrain && IsOnGround(g_fOnGroundTime)) || GetGravity() <= g_fEpsilon) {
        if (TMath::Abs(vMove.x) < g_fEpsilon && TMath::Abs(vMove.z) < g_fEpsilon && vMove.y >= 0.0f && m_fLaunchTime <= 0.0f &&
            !IsFlagged(FLAG_HasTurn) && !m_bHasReactionForce) {
            m_vVelocity.y = 0.0f;
            m_fCurrentSpeed = 0.0f;
            return;
        }
    }
    TVector4 vNewPosition;
    TVector4 vFrameMove = vMove * a_fDeltaTime;
    TVector4 vMoved = AMoveHelper::PerformClampedMove((ACharEntity *)GetEntity(), vFrameMove, vNewPosition, &m_oTouched);
    if (vMoved.MagnitudeSq() > 0.0f) {
        MoveTo(vNewPosition);
        // The velocity of what it really did.
        m_vVelocity = vMoved / a_fDeltaTime - vGroundVelocity;
        m_fCurrentSpeed = m_vVelocity.MagnitudeXZ();
    } else {
        m_vVelocity = TVector4::VEC_ZERO;
        m_fCurrentSpeed = 0.0f;
    }

    // Tells the entities, and the path finding what is in its way.
    AEntityTouch oTouch(vNewPosition);
    AEntityIOPacket oTouchedPacket(AEntityIOPacket::MESSAGE_Touched, &oTouch);
    AEntityIOPacket oTouchPacket(AEntityIOPacket::MESSAGE_Touch, &oTouch);
    TBOOL bPathfinding = GetEntity()->GetPathfinding()->IsEnabled();
    APathfindingComponent::Obstruction &rObstruction = GetEntity()->GetPathfinding()->GetObstruction();
    for (TINT i = 0; i < m_oTouched.Size(); i++) {
        ACollisionObject *pObject = m_oTouched.GetArray()[i].m_pObject;
        const TVector4 &rNormal = m_oTouched.GetArray()[i].m_vNormal;
        if (IsEntityObject(pObject)) {
            ABaseEntity *pOwner = (ABaseEntity *)pObject->m_pOwner;
            oTouch.m_szGroup = m_oTouched.GetArray()[i].m_szGroup;
            oTouch.m_vNormal = rNormal;
            pOwner->HandleEntityIO(GetEntity(), oTouchedPacket);
            GetEntity()->HandleEntityIO(pOwner, oTouchPacket);
            if (pObject->IsInGroup(iMask) && bPathfinding && rNormal.y > -g_fGroundCos) {
                m_iMoveResult = MOVERESULT_EntityInWay;
                rObstruction.m_pObject = pObject;
                rObstruction.m_vNormal = rNormal;
            }
            // Pushed off a platform: looks for the ground again.
            if (!IsOnGround(g_fOnGroundTime) && pOwner->IsA(&APropPlatform::ms_oClass))
                UpdateGroundContact(a_fDeltaTime);
        } else if (bPathfinding && rNormal.y > -g_fGroundCos) {
            m_iMoveResult = MOVERESULT_Blocked;
            rObstruction.m_pObject = pObject;
            rObstruction.m_vNormal = rNormal;
        }
    }
    if (bOnEntity)
        ResolveAABBCollisions();
}

void AGndMotorComponent::MoveTo(const TVector4 &a_rcPosition)
{
    m_vDesiredFacing = a_rcPosition - GetEntity()->GetPosition();
    m_vDesiredFacing.NormaliseXZ();
    GetEntity()->SetPosition(a_rcPosition);
}

void AGndMotorComponent::Tick(TFLOAT a_fDeltaTime)
{
    m_oTouched.Clear();
    m_uiFlags &= ~FLAG_AtRest;
    if ((m_iState == STATE_OnTerrain && IsOnGround(g_fOnGroundTime)) || GetGravity() <= g_fEpsilon) {
        if (TMath::Abs(m_vVelocity.x) < g_fEpsilon && TMath::Abs(m_vVelocity.z) < g_fEpsilon && m_vVelocity.y >= 0.0f &&
            m_fLaunchTime <= 0.0f && !IsFlagged(FLAG_HasTurn)) {
            m_vVelocity.y = 0.0f;
            m_fCurrentSpeed = 0.0f;
            m_uiFlags |= FLAG_AtRest;
        }
    }
    if (IsFlagged(FLAG_AtRest)) {
        // Something else has moved it.
        TVector4 vMoved = m_vLastPosition - GetEntity()->GetPosition();
        if (TMath::Abs(vMoved.x) > g_fEpsilon || TMath::Abs(vMoved.y) > g_fEpsilon || TMath::Abs(vMoved.z) > g_fEpsilon)
            m_uiFlags &= ~FLAG_AtRest;
    }
    if (IsFlagged(FLAG_HasTurn))
        UpdateTouches(a_fDeltaTime);
    if (!IsFlagged(FLAG_AtRest) || m_bHasReactionForce == TTRUE)
        UpdateGroundContact(a_fDeltaTime);
    if (GetEntity()->GetPathfinding()->IsEnabled() == TTRUE) {
        switch (m_iMoveType) {
        case MOVETYPE_Walk:
            UpdateAIWalk(a_fDeltaTime);
            break;
        case MOVETYPE_Jump:
            UpdateAIJump(a_fDeltaTime);
            break;
        case MOVETYPE_Fly:
            UpdateAIFly(a_fDeltaTime);
            break;
        case MOVETYPE_Climb:
            UpdateAIClimb(a_fDeltaTime);
            break;
        }
        m_fMoveDeltaTime = 0.0f;
    } else {
        UpdateCharacterMovement(a_fDeltaTime);
    }
    // It has fallen out of the world: back in at the top.
    if (GetEntity()->GetPosition().y > 200.0f && !GetEntity()->HandleFallenThroughWorld()) {
        TVector4 vPosition = GetEntity()->GetPosition();
        vPosition.y = -200.0f;
        GetEntity()->SetPosition(vPosition);
        m_vVelocity = TVector4::VEC_ZERO;
    }
    m_vLastPosition = GetEntity()->GetPosition();
    m_uiFlags &= ~FLAG_HasTurn;
}

void AGndMotorComponent::UpdateAIFly(TFLOAT a_fDeltaTime)
{
    AMoveHelperTouchList oTouched;
    TVector4 vNewPosition;
    TVector4 vMoved = AMoveHelper::PerformClampedMove((ACharEntity *)GetEntity(), m_vVelocity * a_fDeltaTime, vNewPosition, &oTouched);
    if (vMoved.MagnitudeSq() > 0.0f) {
        for (TINT i = 0; i < oTouched.Size(); i++) {
            AMoveHelperObjectTouched &rItem = oTouched.m_aItems[i];
            if (IsEntityObject(rItem.m_pObject))
                ((ABaseEntity *)rItem.m_pObject->m_pOwner)->OnTouched(GetEntity(), &vNewPosition, &rItem.m_vNormal);
            // It can't go up through a ceiling.
            TFLOAT fUp = -rItem.m_vNormal.y;
            if (m_vVelocity.y < 0.0f && fUp < 0.0f)
                m_vVelocity.y = 0.0f;
        }
        MoveTo(vNewPosition);
        m_vVelocity = vMoved / a_fDeltaTime;
    } else {
        m_vVelocity = TVector4::VEC_ZERO;
    }
}

void AGndMotorComponent::UpdateAIWalk(TFLOAT a_fDeltaTime)
{
    UpdateCharacterMovement(a_fDeltaTime);
}

void AGndMotorComponent::UpdateAIJump(TFLOAT a_fDeltaTime)
{
    if (m_oJump.IsActive() && m_oJump.Update(a_fDeltaTime)) {
        TVector4 vPosition;
        m_oJump.GetPosition(vPosition, 0.0f);
        m_oJump.GetVelocity(m_vVelocity);
        GetEntity()->SetPosition(vPosition);
    }
}

void AGndMotorComponent::UpdateAIClimb(TFLOAT a_fDeltaTime)
{
    TVector4 vPosition;
    TVector4 vVelocity = m_vVelocity;
    if (m_oClimb.GetNextPosition(a_fDeltaTime, vVelocity, vPosition)) {
        TVector4 vNewPosition;
        TVector4 vFrameMove = vVelocity * a_fDeltaTime;
        TVector4 vMoved = AMoveHelper::PerformClampedMove((ACharEntity *)GetEntity(), vFrameMove, vNewPosition, &m_oTouched);
        if (vMoved.MagnitudeSq() > 0.0f) {
            MoveTo(vNewPosition);
            TVector4 vNewVelocity = vMoved / a_fDeltaTime;
            m_vVelocity = vNewVelocity;
            m_fCurrentSpeed = m_vVelocity.MagnitudeXZ();
        } else {
            m_vVelocity = TVector4::VEC_ZERO;
            m_fCurrentSpeed = 0.0f;
        }
    }
}

void AGndMotorComponent::StopImmediate()
{
    if (!GetEntity()->GetPathfinding()->IsEnabled()) {
        m_vVelocity.x = 0.0f;
        m_vVelocity.z = 0.0f;
        m_fCurrentSpeed = 0.0f;
        return;
    }
    switch (m_iMoveType) {
    case MOVETYPE_Jump:
        m_iMoveType = MOVETYPE_Walk;
        // fall through
    case MOVETYPE_Walk:
        m_vVelocity.x = 0.0f;
        m_vVelocity.z = 0.0f;
        m_fCurrentSpeed = 0.0f;
        break;
    default:
        m_vVelocity = TVector4::VEC_ZERO;
        m_fCurrentSpeed = 0.0f;
        break;
    }
}
TINT AGndMotorComponent::WalkToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime)
{
    TVector4 vToGoal = a_rcGoal.GetGoal() - GetEntity()->GetPosition();
    vToGoal.w = 1.0f;
    TFLOAT fDistance = vToGoal.MagnitudeXZ();
    if (fDistance <= g_fEpsilon) {
        if (a_rcGoal.m_vFacing.MagnitudeSqXZ() > g_fEpsilon)
            m_vFacing = a_rcGoal.m_vFacing;
        return 3;
    }
    m_vVelocity.x = vToGoal.x / fDistance;
    m_vVelocity.z = vToGoal.z / fDistance;
    vToGoal.Normalise();
    if (a_rcGoal.m_vFacing.MagnitudeSqXZ() > g_fEpsilon && fDistance < 0.3f) {
        m_vFacing = a_rcGoal.m_vFacing;
    } else {
        m_vFacing = m_vVelocity;
        m_vFacing.NormaliseXZ();
    }
    if (m_fCurrentSpeed < m_fSpeed)
        m_fCurrentSpeed = m_fSpeed;
    m_vDesiredFacing.x = m_vVelocity.x;
    m_vDesiredFacing.y = 0.0f;
    m_vDesiredFacing.z = m_vVelocity.z;
    m_vVelocity.x *= m_fCurrentSpeed;
    m_vVelocity.z *= m_fCurrentSpeed;
    // Not past the goal.
    TFLOAT fMove = m_fCurrentSpeed * a_fDeltaTime;
    if (fMove > fDistance) {
        TFLOAT fScale = fDistance / fMove;
        m_vVelocity.x *= fScale;
        m_vVelocity.z *= fScale;
    }
    return m_iMoveResult;
}

TINT AGndMotorComponent::ClimbToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime)
{
    if (!m_oClimb.SetRequestedGoal(a_rcGoal.m_vGoal)) {
        ABaseEntity *pEntity = GetEntity();
        const TVector4 &rPosition = pEntity->GetPosition();
        const TVector4 &rGoal = a_rcGoal.GetGoal();
        TUINT uiFlags = GetEntity()->GetPathfinding()->GetCollisionFlags();
        return m_oClimb.CanClimb(pEntity, rPosition, rGoal, a_rcGoal.m_fRadius, uiFlags, TNULL) == TTRUE ? 3 : 0;
    }
    TVector4 vVelocity;
    if (!m_oClimb.GetVelocity(vVelocity, a_fDeltaTime)) {
        m_vVelocity = vVelocity;
        return 3;
    }
    return 0;
}

TINT AGndMotorComponent::JumpToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime)
{
    if (!m_oJump.IsActive()) {
        TVector4 vGoal = a_rcGoal.GetGoal();
        if (m_oJump.CheckValidJump(GetEntity(), GetEntity()->GetPosition(), a_rcGoal.GetGoal(), 0, TNULL,
                                   AAIJumpTrajectory::JUMPTYPE_Auto, TTRUE, TFALSE)) {
            m_vFacing = vGoal - GetEntity()->GetPosition();
            m_vFacing.NormaliseXZ();
        } else {
            return 0;
        }
    } else {
        m_iState = STATE_InAir;
        if (m_oJump.HasEnded()) {
            m_oJump.SetActive(TFALSE);
        } else if (m_oJump.CheckJumpCollision(0.0f)) {
            m_oJump.SetActive(TFALSE);
            return 0;
        }
    }
    return 3;
}

TINT AGndMotorComponent::FlyToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime)
{
    TVector4 vToGoal = a_rcGoal.GetGoal() - GetEntity()->GetPosition();
    vToGoal.w = 1.0f;
    TFLOAT fDistance = vToGoal.Magnitude();
    if (fDistance <= g_fEpsilon)
        return 3;
    vToGoal /= fDistance;
    m_vVelocity = vToGoal;
    if (a_rcGoal.m_vFacing.MagnitudeSqXZ() > g_fEpsilon) {
        m_vFacing = a_rcGoal.m_vFacing;
        m_vFacing.NormaliseXZ();
    } else {
        m_vFacing = m_vVelocity;
        m_vFacing.NormaliseXZ();
    }
    if (m_fCurrentSpeed < m_fSpeed) {
        GetEntity()->GetPathfinding();
        TFLOAT fDifference = m_fSpeed - m_fCurrentSpeed;
        TFLOAT fMax = a_fDeltaTime * 10000.0f;
        m_fCurrentSpeed += TMath::Min(fMax, fDifference);
    }
    m_vDesiredFacing = m_vVelocity;
    m_vVelocity *= m_fCurrentSpeed;
    // Not past the goal.
    TFLOAT fMove = m_fCurrentSpeed * a_fDeltaTime;
    if (fMove > fDistance)
        m_vVelocity *= fDistance / fMove;
    return 3;
}

TINT AGndMotorComponent::MoveToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime, TINT a_eMoveType)
{
    m_iMoveType = a_eMoveType;
    m_fMoveDeltaTime = a_fDeltaTime;
    switch (a_eMoveType) {
    case MOVETYPE_Walk:
        if (m_oJump.IsActive())
            m_oJump.SetActive(TFALSE);
        return WalkToGoal(a_rcGoal, a_fDeltaTime);
    case MOVETYPE_Jump:
        return JumpToGoal(a_rcGoal, a_fDeltaTime);
    case MOVETYPE_Fly:
        return FlyToGoal(a_rcGoal, a_fDeltaTime);
    case MOVETYPE_Climb:
        return ClimbToGoal(a_rcGoal, a_fDeltaTime);
    }
    return 0;
}

void AGndMotorComponent::SetAcceleration(const TVector4 &a_rcValue)
{
    m_vAcceleration = a_rcValue;
}

void AGndMotorComponent::SetVelocity(const TVector4 &a_rcVelocity)
{
    m_vVelocity = a_rcVelocity;
    m_iState = STATE_InAir;
}

void AGndMotorComponent::Launch(const TVector4 &a_rcVelocity, TFLOAT a_fTime, TFLOAT a_fDrag, TBOOL a_bFace)
{
    m_fLaunchDrag = a_fDrag;
    m_fLaunchTime = a_fTime;
    if (a_bFace) {
        m_vFacing = a_rcVelocity;
        m_vFacing.NormaliseXZ();
    }
    SetVelocity(a_rcVelocity);
}

TFLOAT AGndMotorComponent::GetGravity()
{
    if (IsFlagged(FLAG_CustomGravity) == TTRUE)
        return m_fCustomGravity;
    return sm_pData->m_fGravity;
}

const TVector4 &AGndMotorComponent::GetTraction()
{
    if (IsFlagged(FLAG_CustomTraction) == TTRUE)
        return m_vCustomTraction;
    if (IsOnGround(g_fOnGroundTime) == TTRUE)
        return *sm_pData->m_pvGroundTraction;
    return *sm_pData->m_pvAirTraction;
}

const TVector4 &AGndMotorComponent::GetFriction()
{
    if (IsFlagged(FLAG_CustomFriction) == TTRUE)
        return m_vCustomFriction;
    if (IsOnGround(0.5f) == TTRUE)
        return *sm_pData->m_pvGroundFriction;
    return *sm_pData->m_pvAirFriction;
}

void AGndMotorComponent::ResolveAABBCollisions()
{
    static const TFLOAT s_aafAxes[3][4] __attribute__((aligned(16))) = {
        { 1.0f, 0.0f, 0.0f, 1.0f },
        { 0.0f, 1.0f, 0.0f, 1.0f },
        { 0.0f, 0.0f, 1.0f, 1.0f },
    };
    TVector4 vPosition = GetEntity()->GetBasePosition();
    // DEADLOCAL: 16 bytes of the original's frame (0x18) that no instruction
    // touches. OpenToshi has this local here; its type and name are guesses.
    TVector4 vNormal;
    TVector4 vHalfSize = GetEntity()->GetHalfSize();
    ACollisionObject *pObject = ACollisionManager2::GetSingleton()->CollideAABB(vPosition, vHalfSize, GetEntity()->GetCollisionObject(), TNULL, 2,
                                                                     GetEntity()->GetCollisionMask(), 0x27);
    if (pObject && pObject->IsAxisAligned() == TTRUE) {
        ABaseEntity *pOther = (ABaseEntity *)pObject->m_pOwner;
        TVector4 vOwnPosition = GetEntity()->GetBasePosition();
        TVector4 vOtherPosition = pOther->GetBasePosition();
        const TVector4 &rOtherHalfSize = pOther->GetHalfSize();
        // The smallest overlap of the two boxes.
        TINT iAxis = -1;
        TINT iDirection = 0;
        TFLOAT fBest = g_fMaxFloat;
        for (TINT i = 0; i < 3; i++) {
            TFLOAT fOverlap = TMath::Abs((vOwnPosition[i] + vHalfSize[i]) - (vOtherPosition[i] - rOtherHalfSize[i]));
            if (fOverlap > 0.0f && fOverlap < fBest) {
                fBest = fOverlap;
                iAxis = i;
                iDirection = -1;
            }
            fOverlap = TMath::Abs((vOwnPosition[i] - vHalfSize[i]) - (vOtherPosition[i] + rOtherHalfSize[i]));
            if (fOverlap > 0.0f && fOverlap < fBest) {
                fBest = fOverlap;
                iAxis = i;
                iDirection = 1;
            }
        }
        if (iAxis >= 0) {
            fBest = TMath::Max(fBest, 0.001f);
            // A bit further than the overlap.
            TVector4 vCentre =
                GetEntity()->GetBasePosition() + *(const TVector4 *)s_aafAxes[iAxis] * fBest * 1.1f * (TFLOAT)iDirection;
            TVector4 vNewPosition = vCentre;
            const TVector4 &rHalfSize = GetEntity()->GetHalfSize();
            vNewPosition.y += rHalfSize.y;
            if (!ACollisionManager2::GetSingleton()->CollideAABB(vCentre, rHalfSize, GetEntity()->GetCollisionObject(), TNULL, 0,
                                                          GetEntity()->GetCollisionMask(), 4)) {
                GetEntity()->SetPosition(vNewPosition);
                m_iStuckCount = -1;
            } else {
                m_iStuckCount++;
            }
            if (m_iStuckCount >= 0)
                TryUnStick(m_iStuckCount);
        }
    } else {
        m_iStuckCount = -1;
    }
}

void AGndMotorComponent::TryUnStick(TINT &a_riAttempt)
{
    static const TFLOAT s_aafUnStickDirections[16][4] __attribute__((aligned(16))) = {
        { -1.0f, 0.0f, 0.0f, 1.0f },
        { 0.0f, 0.0f, -1.0f, 1.0f },
        { 1.0f, 0.0f, 0.0f, 1.0f },
        { 0.0f, 0.0f, 1.0f, 1.0f },
        { -1.0f, 0.0f, -1.0f, 1.0f },
        { -1.0f, 0.0f, 1.0f, 1.0f },
        { 1.0f, 0.0f, -1.0f, 1.0f },
        { 1.0f, 0.0f, 1.0f, 1.0f },
        { -1.0f, -1.0f, 0.0f, 1.0f },
        { 0.0f, -1.0f, -1.0f, 1.0f },
        { 1.0f, -1.0f, 0.0f, 1.0f },
        { 0.0f, -1.0f, 1.0f, 1.0f },
        { -1.0f, -1.0f, -1.0f, 1.0f },
        { -1.0f, -1.0f, 1.0f, 1.0f },
        { 1.0f, -1.0f, -1.0f, 1.0f },
        { 1.0f, -1.0f, 1.0f, 1.0f },
    };
    static const TFLOAT s_afUnStickDistances[6] = { 0.1f, 0.2f, 0.5f, 1.0f, 2.0f, 4.0f };
    TINT iDirection = a_riAttempt & 15;
    TINT iDistance = TMath::FloorToInt(a_riAttempt * 0.0625f);
    if (iDistance > 5) {
        a_riAttempt = 0;
        iDistance = 0;
        iDirection = 0;
    }
    const TVector4 &rHalfSize = GetEntity()->GetHalfSize();
    TVector4 vCentre;
    TVector4 vNewPosition;
    vCentre = GetEntity()->GetBasePosition() + *(const TVector4 *)s_aafUnStickDirections[iDirection] *
                                             s_afUnStickDistances[iDistance];
    vNewPosition = vCentre;
    vNewPosition.y += rHalfSize.y;
    if (!ACollisionManager2::GetSingleton()->CollideAABB(vCentre, rHalfSize, GetEntity()->GetCollisionObject(), TNULL, 0,
                                                  GetEntity()->GetCollisionMask(), 4)) {
        GetEntity()->SetPosition(vNewPosition);
        a_riAttempt = -1;
    }
}

// The meaning of the flags isn't known.
static inline TBOOL IsNotStandable(const ABaseEntity *a_pEntity)
{
    return (a_pEntity->GetFlags() & AEntityFlags::FLAG_AI) || (a_pEntity->GetFlags() & AEntityFlags::FLAG_Player) || a_pEntity->IsFlagged(AEntityFlags::FLAG_Enemy) || !a_pEntity->IsFlagged(AEntityFlags::FLAG_Visible);
}

TBOOL AGndMotorComponent::IsStandableCollisionObject(ACollisionObject *a_pObject, const TVector4 &a_rcNormal)
{
    if (a_pObject) {
        if (a_pObject->m_iType == 0)
            return a_rcNormal.IsEqual(TVector4::VEC_ZERO) == TTRUE ? TTRUE : a_rcNormal.y <= -g_fGroundCos;
        if (a_pObject->m_iType == 2 || IsEntityObject(a_pObject)) {
            ABaseEntity *pOwner = (ABaseEntity *)a_pObject->m_pOwner;
            if (pOwner && pOwner->IsA(&ABaseEntity::ms_oClass)) {
                pOwner = (ABaseEntity *)a_pObject->m_pOwner;
                return !IsNotStandable(pOwner);
            }
        }
    }
    return TFALSE;
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AGndMotorComponent_Stripped()
{
    return -1.0f;
}
