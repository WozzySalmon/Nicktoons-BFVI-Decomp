// Unit 0x7F14D294-0x7F14E61C: AAIMoveProbe, as in OpenToshi.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "game/AAIMoveProbe.h"
#include "game/AAIJumpTrajectory.h"
#include "game/ABaseEntity.h"
#include "game/APathfindingComponent.h"
#include "game/ACollisionHitPool.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"
#include "game/AAIClimb.h"
#include "toshi/TMath.h"
#include "toshi/TPlane.h"
#include "toshi/TString8.h"
#include "toshi/TCollision.h"

// The steepest ground a character can stand on (cos 50 degrees), and other
// constants of .sdata2.
extern const TFLOAT g_fGroundCos __asm__("lbl_80136C44");
extern const TFLOAT g_fProbeSkin __asm__("lbl_80136C48");
extern const TFLOAT g_fMaxFloat __asm__("lbl_80136CD0");
extern const TFLOAT g_fEpsilon __asm__("lbl_80136CD4");

// The pool of hit lists of the probes (only made and deleted here).
static ACollisionHitPool *s_pProbeHitsPool = TNULL;

// The collision functors of the probes (OpenToshi's names).

// The stripped step test's box: walls only; it keeps the group hit.
class StepFilter : public ACollisionFunctor {
public:
    StepFilter() {}
    virtual ~StepFilter() {}
    virtual TBOOL PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle)
    {
        return -a_rcNormal.y > g_fGroundCos;
    }
    virtual void HitGroup(const TString8 &a_rcGroupName, TINT a_iUnk) { m_strGroupName = a_rcGroupName; }

    TString8 m_strGroupName; // 0x4
};

// The polygons of the ground under the box: only the walkable ones; the
// closest is kept.
class GroundPolyFunctor : public ACollisionFunctor {
public:
    GroundPolyFunctor() {}
    virtual TBOOL PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle)
    {
        return a_rcNormal.y > -g_fGroundCos;
    }
    virtual void AABBSweptHitPoly(const TVector4 *a_pTriangle, TFLOAT a_fDistance)
    {
        if (a_fDistance < m_fDistance) {
            m_fDistance = a_fDistance;
            m_avTriangle[0] = a_pTriangle[0];
            m_avTriangle[1] = a_pTriangle[1];
            m_avTriangle[2] = a_pTriangle[2];
            m_bHasTriangle = TTRUE;
        }
    }

    void Reset()
    {
        m_bHasTriangle = TFALSE;
        m_fDistance = g_fMaxFloat;
    }

    TVector4 m_avTriangle[3]; // 0x10
    TBOOL m_bHasTriangle;                                  // 0x40
    TFLOAT m_fDistance;                                    // 0x44
};

// The stripped ProbeGround's sweep: only ground polygons. Another unit has
// its function.
class GroundProbeCollideFunctor : public ACollisionFunctor {
public:
    inline virtual TBOOL PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle) __asm__("PreFilterSweptAABBPoly__14AGroundFunctorRC8TVector4PC8TVector4");
};

// The stripped IsStandablePosition's sweep: only ground triangles; the last
// one is kept.
class StandablePosCollideFunctor2 : public ACollisionFunctor {
public:
    StandablePosCollideFunctor2() : m_bHasTriangle(TFALSE) {}
    virtual ~StandablePosCollideFunctor2() {}
    virtual TBOOL PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle)
    {
        if (-a_rcNormal.y >= g_fGroundCos) {
            if (a_pTriangle != TNULL) {
                m_bHasTriangle = TTRUE;
                m_avTriangle[0] = a_pTriangle[0];
                m_avTriangle[1] = a_pTriangle[1];
                m_avTriangle[2] = a_pTriangle[2];
            }
            return TFALSE;
        }
        return TTRUE;
    }

    TBOOL m_bHasTriangle;                                  // 0x4
    TVector4 m_avTriangle[3]; // 0x10
};

// An entity's path finding component (a helper in OpenToshi's file too).
static inline APathfindingComponent *GetPathfinding(ABaseEntity *a_pEntity)
{
    return a_pEntity->GetPathfinding();
}

// TTRUE for an entity's collision object (a static or a moving one).
static inline TBOOL IsEntityObject(const ACollisionObject *a_pObject)
{
    return a_pObject->m_iType == 1 || a_pObject->m_iType == 2;
}

void AAIMoveProbe::Init()
{
    s_pProbeHitsPool = new ACollisionHitPool;
}

void AAIMoveProbe::Destroy()
{
    s_pProbeHitsPool->Destroy();
    if (s_pProbeHitsPool)
        delete s_pProbeHitsPool;
    s_pProbeHitsPool = TNULL;
}

AAIMoveProbe::AAIMoveProbe(ABaseEntity *a_pEntity) : AEntityComponent(a_pEntity), m_pMotor(TNULL)
{
}

AAIMoveProbe::~AAIMoveProbe()
{
}

TINT AAIMoveProbe::CheckGroundMove(const TVector4 &a_rvStart, TVector4 &a_rvGoal, TUINT a_uiFlags)
{
    ResetObstruction();
    TVector4 vMove = a_rvStart - a_rvGoal;
    if (vMove.MagnitudeSqXZ() <= 0.0f)
        return PROBERESULT_Clear;

    TFLOAT fHeight = GetEntity()->GetHalfSize().z * 2.0f;
    TFLOAT fStepHeight = GetEntity()->GetStepUpHeight();
    return SteppedGroundTest(a_rvStart, a_rvGoal, fHeight, fStepHeight, fStepHeight, a_uiFlags);
}

// Stand-ins for functions the linker removed (TSTRIPPED): their constants
// and their functors' tables and functions are left. The real ones are
// OpenToshi's TestGroundStep and ProbeGround.
static TSTRIPPED TFLOAT AAIMoveProbe_StrippedTestGroundStep(TFLOAT a_fUnk)
{
    StepFilter oFilter;
    a_fUnk *= 0.5f;
    if (a_fUnk == -1.0f)
        return 0.0f;
    return a_fUnk;
}

static TSTRIPPED TFLOAT AAIMoveProbe_StrippedProbeGround(TFLOAT a_fUnk)
{
    GroundProbeCollideFunctor oFunctor;
    if (a_fUnk == 0.0f)
        return 1.0f;
    return a_fUnk > 2.0f ? 2.0f : a_fUnk;
}

static inline void SetPlane(TPlane &a_rPlane, const TVector4 &a_rcNormal, const TVector4 &a_rcPoint)
{
    a_rPlane.m_Normal = a_rcNormal.AsVector3();
    a_rPlane.m_fDistance = TVector4::DotProduct3(a_rcNormal, a_rcPoint);
}

TINT AAIMoveProbe::SteppedGroundTest(const TVector4 &a_rvStart, TVector4 &a_rvGoal, TFLOAT a_fUnk, TFLOAT a_fStepHeight,
                                     TFLOAT a_fUnk2, TUINT a_uiFlags)
{
    ResetObstruction();

    const TVector4 &rcBBox = GetEntity()->GetHalfSize();
    TFLOAT fHalfHeight = rcBBox.y;
    TVector4 vStart = a_rvStart;
    TVector4 vGoal = a_rvGoal;
    vStart.y -= fHalfHeight;
    vGoal.y -= fHalfHeight;
    TVector4 vDirection;
    vDirection.Substract(vGoal, vStart);
    TFLOAT fLength = vDirection.MagnitudeXZ();
    if (fLength <= g_fEpsilon)
        return PROBERESULT_Clear;

    vDirection.NormaliseXZ();
    TVector4 vNormal;
    TVector4 vSide;
    vSide.CrossProduct(vDirection, TVector4::VEC_NEGY);

    ACollisionManager2 *pWorld = ACollisionManager2::GetSingleton();
    TINT iFlags = 0;
    if (a_uiFlags & FLAG_Unk2)
        iFlags = 8;
    if (a_uiFlags & FLAG_Unk20)
        iFlags |= 0x28;
    if (a_uiFlags & FLAG_Unk4)
        iFlags |= 1;
    if (a_uiFlags & FLAG_Unk8)
        iFlags |= 2;

    TVector4 vPosition = vStart;
    TINT iStepsLeft = 10;
    TFLOAT fRemaining = fLength;
    GroundPolyFunctor oFunctor;
    TBOOL bMore = TTRUE;
    TFLOAT fStep;

    while (fRemaining > g_fEpsilon) {
        if (--iStepsLeft <= 0)
            return PROBERESULT_NoGround;

        // The ground under the box.
        TFLOAT fDistance = a_fStepHeight;
        oFunctor.Reset();
        if (!pWorld->CollideSweptAABB(vPosition, rcBBox, TVector4::VEC_POSY, fDistance, vNormal, 0.0f, fStep,
                                 GetEntity()->GetCollisionObject(), &oFunctor, iFlags,
                                 GetPathfinding(GetEntity())->GetEntity()->GetCollisionMask(), 1) ||
            vNormal.y > g_fGroundCos || !oFunctor.m_bHasTriangle)
            return PROBERESULT_NoGround;

        vPosition.y = vPosition.y + fDistance - 0.1f;

        // Along the slope of the ground.
        TVector4 vSlope;
        TINT iNumEdges = 0;
        vSlope.CrossProduct(vNormal, vSide);
        vSlope.Normalise();

        TFLOAT fStepDistance;
        {
            // Where the box leaves the triangle: the box comes back from 50
            // ahead against the triangle's edges.
            TVector4 vFar = vPosition + vSlope * 50.0f;
            TVector4 vBack;
            vBack.x = -vSlope.x;
            vBack.y = -vSlope.y;
            vBack.z = -vSlope.z;
            vBack.w = vSlope.w;
            vFar.y += fHalfHeight;

            TFLOAT fBackDistance = 50.0f;
            TFLOAT fMaxBackDistance = 0.0f;
            TVector4 vEdge;
            TVector4 vEdgeNormal;
            TPlane oPlane;
            for (TINT i = 0; i < 3; i++) {
                TINT iNext = (i + 1) % 3;
                vEdge.Substract(oFunctor.m_avTriangle[iNext], oFunctor.m_avTriangle[i]);
                vEdgeNormal.CrossProduct(vEdge, vNormal);
                vEdgeNormal.Normalise();
                SetPlane(oPlane, vEdgeNormal, oFunctor.m_avTriangle[i]);
                fBackDistance = 50.0f;
                if (TCollision::AABBSweptvsPlane(vFar, rcBBox, vBack, oPlane, fBackDistance) == 1) {
                    iNumEdges++;
                    if (fBackDistance > fMaxBackDistance)
                        fMaxBackDistance = fBackDistance;
                }
            }

            TVector4 vExit = vFar + vBack * fMaxBackDistance;
            fStepDistance = TVector4::DistanceXZ(vExit, vPosition);

            if (iNumEdges > 1) {
                // The vertex of the triangle closest to the exit, if the exit
                // is past all of them.
                const TVector4 *pClosest = TNULL;
                TBOOL bInFront = TTRUE;
                TFLOAT fClosest = 100.0f;
                for (TINT i = 0; i < 3; i++) {
                    TVector4 vFromVertex = vExit - oFunctor.m_avTriangle[i];
                    if (TVector4::DotProduct3(vFromVertex, vSlope) < 0.0f) {
                        bInFront = TFALSE;
                        break;
                    }
                    fBackDistance = TVector4::Distance(oFunctor.m_avTriangle[i], vExit);
                    if (fBackDistance < fClosest) {
                        fClosest = fBackDistance;
                        pClosest = &oFunctor.m_avTriangle[i];
                    }
                }

                if (bInFront) {
                    fBackDistance = 50.0f;
                    if (TMath::RayVsAABB(*pClosest, vSlope, vExit, rcBBox, fBackDistance))
                        fStepDistance -= fBackDistance;
                }
                fStepDistance += 0.05f;
            }
        }

        if (fStepDistance > fRemaining) {
            fStepDistance = fRemaining;
            bMore = TFALSE;
        } else {
            bMore = TTRUE;
        }

        fStepDistance = TMath::Max(fStepDistance, 0.01f);

        // The step along the slope.
        ACollisionObject *pHit = pWorld->CollideSweptAABB(vPosition, rcBBox, vSlope, fStepDistance, vNormal, a_fStepHeight, fStep,
                                                 GetEntity()->GetCollisionObject(), TNULL, iFlags,
                                                 GetPathfinding(GetEntity())->GetEntity()->GetCollisionMask(), 1);
        fRemaining -= fStepDistance;
        vPosition = vPosition + vSlope * fStepDistance;

        if (pHit != TNULL) {
            if (fStep > 0.0f) {
                // Up the step.
                vPosition.y -= fStep;
                TFLOAT fNudge = rcBBox.x * TMath::Abs(vSlope.x) + rcBBox.z * TMath::Abs(vSlope.z);
                vPosition += vSlope * fNudge;
                fRemaining -= fNudge;
            } else if (vNormal.y > -g_fGroundCos) {
                // A wall (or an object) that can't be stepped onto.
                APathfindingComponent::Obstruction &rObstruction = GetPathfinding(GetEntity())->GetObstruction();
                rObstruction.m_pObject = pHit;
                rObstruction.m_vNormal = vNormal;
                if (pHit->m_iType == 2)
                    return PROBERESULT_PushableObject;
                if (IsEntityObject(pHit))
                    return PROBERESULT_Object;
                return PROBERESULT_Wall;
            } else if (fStepDistance < g_fEpsilon) {
                vPosition.y -= g_fProbeSkin;
            }
        }
    }

    if (bMore) {
        // The ground at the end.
        TFLOAT fDistance = a_fStepHeight;
        oFunctor.Reset();
        if (!pWorld->CollideSweptAABB(vPosition, rcBBox, TVector4::VEC_POSY, fDistance, vNormal, 0.0f, fStep,
                                 GetEntity()->GetCollisionObject(), &oFunctor, iFlags,
                                 GetPathfinding(GetEntity())->GetEntity()->GetCollisionMask(), 1) ||
            vNormal.y > g_fGroundCos || !oFunctor.m_bHasTriangle)
            return PROBERESULT_NoGround;
    }

    return PROBERESULT_Clear;
}

void AAIMoveProbe::ResetComponent()
{
    m_pMotor = GetPathfinding(GetEntity())->GetMotor();
}

void AAIMoveProbe::ResetObstruction()
{
    GetPathfinding(GetEntity())->GetObstruction().Reset();
}

// Stand-ins for more functions the linker removed: only their constants and
// a functor are left (IsStandablePosition and helpers).
static TSTRIPPED TFLOAT AAIMoveProbe_Stripped1()
{
    return 0.0f;
}

static TSTRIPPED TFLOAT AAIMoveProbe_Stripped2(TBOOL a_bUnk)
{
    return a_bUnk ? 0.0f : 1.0f;
}

static TSTRIPPED TFLOAT AAIMoveProbe_Stripped3(TBOOL a_bUnk)
{
    return a_bUnk ? 0.0f : 1.0f;
}

static TSTRIPPED TFLOAT AAIMoveProbe_StrippedIsStandablePosition(TFLOAT a_fUnk)
{
    StandablePosCollideFunctor2 oFunctor;
    if (a_fUnk == 0.0f)
        return 1.0f;
    if (a_fUnk > 0.2f)
        return 0.2f * 0.2f;
    return a_fUnk;
}

TINT AAIMoveProbe::CheckClimbMove(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TUINT a_uiFlags)
{
    ResetObstruction();
    AAIClimb oClimb;
    APathfindingComponent::Obstruction &rObstruction = GetPathfinding(GetEntity())->GetObstruction();
    if (oClimb.CanClimb(GetEntity(), a_rvStart, a_rvGoal, 0.01f, a_uiFlags, &rObstruction))
        return PROBERESULT_Clear;
    if (rObstruction.m_pObject != TNULL) {
        if (IsEntityObject(rObstruction.m_pObject))
            return PROBERESULT_PushableObject;
        return PROBERESULT_Wall;
    }
    return PROBERESULT_NoGround;
}

TINT AAIMoveProbe::CheckJumpMove(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TUINT a_uiFlags)
{
    ResetObstruction();
    AAIJumpTrajectory oTrajectory;
    APathfindingComponent::Obstruction &rObstruction = GetPathfinding(GetEntity())->GetObstruction();
    if (oTrajectory.CheckValidJump(GetEntity(), a_rvStart, a_rvGoal, a_uiFlags, &rObstruction,
                                   AAIJumpTrajectory::JUMPTYPE_Auto, TTRUE, TFALSE))
        return PROBERESULT_Clear;
    if (rObstruction.m_pObject != TNULL) {
        if (IsEntityObject(rObstruction.m_pObject))
            return PROBERESULT_PushableObject;
        return PROBERESULT_Wall;
    }
    return PROBERESULT_NoGround;
}

TINT AAIMoveProbe::CheckFlyMove(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TUINT a_uiFlags)
{
    ResetObstruction();
    TINT iFlags = 0;
    TVector4 vDirection = a_rvGoal - a_rvStart;
    TFLOAT fDistance = vDirection.Magnitude();
    vDirection /= fDistance;
    if (a_uiFlags & FLAG_Unk2)
        iFlags = 8;

    TVector4 vNormal;
    TFLOAT fStep;
    ACollisionObject *pHit = ACollisionManager2::GetSingleton()->CollideSweptAABB(
        GetEntity()->GetPosition(), GetEntity()->GetHalfSize(), vDirection, fDistance, vNormal, 0.0f, fStep,
        GetEntity()->GetCollisionObject(), TNULL, iFlags, GetPathfinding(GetEntity())->GetEntity()->GetCollisionMask(), 1);
    if (pHit == TNULL)
        return PROBERESULT_Clear;

    APathfindingComponent::Obstruction &rObstruction = GetPathfinding(GetEntity())->GetObstruction();
    rObstruction.m_pObject = pHit;
    rObstruction.m_vNormal = vNormal;
    if (pHit->m_iType == 0)
        return 0;
    return pHit->m_iType == 2 ? PROBERESULT_PushableObject : PROBERESULT_Object;
}

// Two more unread constants at the end of the original's.
static TSTRIPPED TFLOAT AAIMoveProbe_Stripped4() { return -1.0f; }
static TSTRIPPED TFLOAT AAIMoveProbe_Stripped5() { return -1.0f; }
