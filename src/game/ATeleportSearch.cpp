// Unit 0x7F14A068-0x7F14AA7C: the search for a teleport destination (the part
// of APlayerBehaviour that Nicktoons Unite! has at 0x7F0B2034) and the tests
// around teleporting.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "game/AAINetwork.h"
#include "game/AAIPathFinder.h"
#include "game/ABaseEntity.h"
#include "game/ACollisionFunctor.h"
#include "game/APathfindingComponent.h"
#include "game/APlayerBehaviour.h"
#include "game/APlayerEntity.h"
#include "game/APropTeleportBlocker.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"
#include "game/ATeleportSearch.h"
#include "game/ACameraManager.h"
#include "toshi/TMath.h"

// The largest TFLOAT.
extern const TFLOAT g_fMaxFloat;

// tanf.
extern "C" TFLOAT tanf(TFLOAT a_fValue);

// The search that is running: only one at a time.
static ATeleportSearch *s_pActiveSearch = TNULL;
static TFLOAT s_fUnusedTeleport = 40.0f;
// The candidates tried at a time.
static TINT s_iMaxTries = 20;
static TFLOAT s_fRangeScale = 3.0f;

// Notes if the box is in a teleport blocker.
class TeleportBlockerFunctor : public ACollisionFunctor {
public:
    virtual TBOOL HitNonSolidObject(ACollisionObject *a_pObject);

    TBOOL m_bBlocked; // 0x4
    TBOOL m_bIn;      // 0x8: ignores blockers of teleports in
    TBOOL m_bOut;     // 0xC: ignores blockers of teleports out
};

ATeleportSearch::ATeleportSearch()
    : m_pPlayerNode(TNULL), m_pPlayer(TNULL), m_pEntity(TNULL), m_bActive(TFALSE), m_bFound(TFALSE),
      m_vPosition(TVector4::VEC_ZERO), m_pBestNode(TNULL), m_fBestCost(g_fMaxFloat)
{
}

ATeleportSearch::~ATeleportSearch()
{
}

void ATeleportSearch::StartSearch(const TVector4 &a_rcPosition, TINT a_iMaxNodes, TFLOAT a_fRange, APlayerEntity *a_pPlayer,
                               ABaseEntity *a_pEntity)
{
    m_oNodes.Clear();
    AAINetwork::GetSingleton()->GetClosestNodes(a_rcPosition, m_oNodes, a_iMaxNodes, a_fRange, 0x80);
    m_pPlayerNode = AAINetwork::GetSingleton()->GetClosestNode(a_pPlayer->GetPosition(), 5.0f, TNULL, 0);
    if (m_pPlayerNode != TNULL) {
        if (!TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->IsPointInsideFrustum(m_pPlayerNode->m_vPosition))
            m_pPlayerNode = TNULL;
        else if (m_pPlayerNode->IsFlagged(0x100))
            m_pPlayerNode = TNULL;
    }
    m_pEntity = a_pEntity;
    m_pPlayer = a_pPlayer;
    m_fBestCost = g_fMaxFloat;
    m_pBestNode = TNULL;
    m_bFound = TFALSE;
    m_bActive = TTRUE;
    m_itCandidate = m_oNodes.Begin();
}

void ATeleportSearch::EndSearch()
{
    m_bActive = TFALSE;
    if (s_pActiveSearch == this)
        s_pActiveSearch = TNULL;
}

TBOOL ATeleportSearch::UpdateSearch()
{
    if (s_pActiveSearch == TNULL)
        s_pActiveSearch = this;
    else if (this != s_pActiveSearch)
        return TFALSE;

    if (m_pPlayerNode == TNULL) {
        m_bFound = TFALSE;
        EndSearch();
        return TFALSE;
    }

    AAINetwork::ClosestNodes::Iterator itEnd = m_oNodes.End();
    TINT iTries = 0;
    ACamera *pCamera = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera();
    // Not used.
    TVector4 vCameraPosition = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
    TVector4 vCameraForward = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    TINT iStaleFlags = m_pEntity->GetPathfinding()->GetPathFinder()->GetStaleFlags();
    TVector4 vPlayerDirection = m_pPlayer->GetFacing();
    vPlayerDirection.NormaliseXZ();
    TVector4 vToPlayer;
    TeleportBlockerFunctor oFunctor;
    ACollisionManager2 *pWorld = ACollisionManager2::GetSingleton();
    TVector4 vMax;
    TVector4 vMin;
    TVector4 vHalfSize = m_pEntity->GetCollisionObject()->GetHalfSize();
    for (; m_itCandidate != itEnd; ++m_itCandidate, iTries++) {
        if (iTries >= s_iMaxTries)
            return TTRUE;

        AAINode *pNode = m_itCandidate.Value().m_pNode;
        if (pNode->m_uiSegmentID != m_pPlayerNode->m_uiSegmentID || pNode->IsFlagged(0x100))
            continue;

        // Not behind the player.
        vToPlayer = m_pPlayer->GetPosition() - pNode->m_vPosition;
        vToPlayer.NormaliseXZ();
        if (TVector4::DotProduct3(vToPlayer, vPlayerDirection) < -0.3f)
            continue;

        // Not in sight.
        const TVector4 &rcPosition = pNode->m_vPosition;
        vMin = rcPosition - vHalfSize;
        vMin.y = rcPosition.y;
        vMax = rcPosition + vHalfSize;
        vMax.y = rcPosition.y - 2.0f * vHalfSize.y;
        TBOOL bInSight = pCamera->IsPointInsideFrustum(vMin) || pCamera->IsPointInsideFrustum(vMax);
        if (bInSight)
            continue;

        TINT iPathLength;
        TFLOAT fCost;
        TBOOL bPath = AAINetwork::GetSingleton()->FindPath(pNode, m_pPlayerNode, m_pEntity, iPathLength, iStaleFlags, 0,
                                                           &fCost) != TNULL;
        if (!bPath)
            continue;
        if (fCost >= m_fBestCost)
            continue;

        oFunctor.m_bBlocked = TFALSE;
        oFunctor.m_bIn = TFALSE;
        oFunctor.m_bOut = TTRUE;
        ACollisionObject *pHit = pWorld->CollideAABB(pNode->m_vPosition, m_pEntity->GetCollisionObject()->GetHalfSize(),
                                                 m_pEntity->GetCollisionObject(), &oFunctor, 2, -0xB1, 0x27);
        if (!oFunctor.m_bBlocked && pHit == TNULL) {
            m_pBestNode = pNode;
            m_fBestCost = fCost;
            break;
        }
    }

    if (m_pBestNode != TNULL) {
        m_vPosition = m_pBestNode->m_vPosition;
        m_bFound = TTRUE;
    }
    EndSearch();
    return TFALSE;
}

TINT TryStartTeleport(ABaseEntity *a_pEntity)
{
    TeleportBlockerFunctor oFunctor;
    oFunctor.m_bBlocked = TFALSE;
    oFunctor.m_bOut = TFALSE;
    oFunctor.m_bIn = TTRUE;
    ACollisionManager2::GetSingleton()->CollideAABB(a_pEntity->GetCollisionObject()->m_vCenter, a_pEntity->GetCollisionObject()->GetHalfSize(),
                                              a_pEntity->GetCollisionObject(), &oFunctor, 2, -0xB1, 0x27);
    if (oFunctor.m_bBlocked)
        return 0;
    if ((a_pEntity->GetFlags() & AEntityFlags::LOD_Mask) == AEntityFlags::LOD_High)
        return 0;

    APlayerBehaviour *pBehaviour = (APlayerBehaviour *)((ACharEntity *)a_pEntity)->GetBehaviour();
    ACamera *pCamera = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera();
    TFLOAT fFarthest = 0.0f;
    for (TINT i = 0; i < 4; i++)
        fFarthest = TMath::Max(pCamera->m_aViewPlanes[i].GetDistance(a_pEntity->GetPosition()), fFarthest);
    if (fFarthest > pBehaviour->GetTeleportViewDistance())
        return pBehaviour->StartTeleportSearch() ? 1 : 2;
    return 0;
}

TFLOAT GetTeleportSearchRange(const TVector4 &a_rcPosition)
{
    ACamera *pCamera = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera();
    TFLOAT fHalfFOV = pCamera->m_oMatrix.m_fFOV * 0.5f;
    TFLOAT fDistance = TVector4::Distance(pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION), a_rcPosition);
    return fDistance * s_fRangeScale * tanf(fHalfFOV);
}

TBOOL TeleportBlockerFunctor::HitNonSolidObject(ACollisionObject *a_pObject)
{
    if (a_pObject->m_pOwner->IsExactly(&APropTeleportBlocker::ms_oClass)) {
        APropTeleportBlocker *pBlocker = (APropTeleportBlocker *)a_pObject->m_pOwner;
        if ((pBlocker->m_iPreventTeleportIn != 0 && !m_bIn) || (pBlocker->m_iPreventTeleportOut != 0 && !m_bOut)) {
            m_bBlocked = TTRUE;
            return TTRUE;
        }
    }
    return TFALSE;
}

template void T2Vector<AAINodeHash::NodeRef, 500>::Clear();

// Stand-ins for functions the linker removed (TSTRIPPED). Only their
// constants, -1.0f and 0.0f, are left.
static TSTRIPPED TFLOAT ATeleportSearch_Stripped1()
{
    return -1.0f;
}

static TSTRIPPED TFLOAT ATeleportSearch_Stripped2()
{
    return 0.0f;
}
