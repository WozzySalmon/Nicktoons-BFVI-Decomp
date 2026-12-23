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
#include "game/APlayerEntity.h"
#include "game/APropTeleportBlocker.h"
#include "game/TUnk7F07DB04.h"
#include "game/TUnk7F082750.h"
#include "game/TUnk7F14A068.h"
#include "game/TUnk80135134.h"
#include "toshi/TMath.h"

// The largest TFLOAT.
extern const TFLOAT g_fMaxFloat __asm__("lbl_80136CD0");

// tanf.
extern "C" TFLOAT fn_7F1E8EE8(TFLOAT a_fValue);

// The functions of the companion's behaviour (game/Unk7F165BF8.cpp).
class TUnk7F165BF8;
TBOOL fn_7F165FE4(TUnk7F165BF8 *a_pBehaviour) __asm__("fn_7F165FE4");
TFLOAT fn_7F16609C(TUnk7F165BF8 *a_pBehaviour) __asm__("fn_7F16609C");

// The entity fn_7F14A768 is for: slot 40 gives its behaviour.
class TUnk7F14A768Entity : public ABaseEntity {
public:
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual TUnk7F165BF8 *GetBehaviour();
};

// The search that is running: only one at a time.
static TUnk7F14A068 *s_pActiveSearch = TNULL;
static TFLOAT s_fUnusedTeleport = 40.0f;
// The candidates tried at a time.
static TINT s_iMaxTries = 20;
static TFLOAT s_fRangeScale = 3.0f;

// Notes if the box is in a teleport blocker.
class TeleportBlockerFunctor : public ACollisionFunctor {
public:
    virtual TBOOL HitNonSolidObject(TUnk7F082750 *a_pObject);

    TBOOL m_bBlocked; // 0x4
    TBOOL m_bIn;      // 0x8: ignores blockers of teleports in
    TBOOL m_bOut;     // 0xC: ignores blockers of teleports out
};

TUnk7F14A068::TUnk7F14A068()
    : m_pPlayerNode(TNULL), m_pPlayer(TNULL), m_pEntity(TNULL), m_bActive(TFALSE), m_bFound(TFALSE),
      m_vPosition(TVector4::VEC_ZERO), m_pBestNode(TNULL), m_fBestCost(g_fMaxFloat)
{
}

TUnk7F14A068::~TUnk7F14A068()
{
}

void TUnk7F14A068::Unk7F14A0F8(const TVector4 &a_rcPosition, TINT a_iMaxNodes, APlayerEntity *a_pPlayer, TFLOAT a_fRange,
                               ABaseEntity *a_pEntity)
{
    m_oNodes.Clear();
    AAINetwork::GetSingleton()->GetClosestNodes(a_rcPosition, m_oNodes, a_iMaxNodes, a_fRange, 0x80);
    m_pPlayerNode = AAINetwork::GetSingleton()->GetClosestNode(a_pPlayer->GetPosition(), 5.0f, TNULL, 0);
    if (m_pPlayerNode != TNULL) {
        if (!lbl_80135134->Unk7F029DBC()->IsPointInsideFrustum(m_pPlayerNode->m_vPosition))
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

void TUnk7F14A068::Unk7F14A220()
{
    m_bActive = TFALSE;
    if (s_pActiveSearch == this)
        s_pActiveSearch = TNULL;
}

TBOOL TUnk7F14A068::Unk7F14A23C()
{
    if (s_pActiveSearch == TNULL)
        s_pActiveSearch = this;
    else if (this != s_pActiveSearch)
        return TFALSE;

    if (m_pPlayerNode == TNULL) {
        m_bFound = TFALSE;
        Unk7F14A220();
        return TFALSE;
    }

    AAINetwork::ClosestNodes::Iterator itEnd = m_oNodes.End();
    TINT iTries = 0;
    ACamera *pCamera = lbl_80135134->Unk7F029DBC();
    // Not used.
    TVector4 vCameraPosition = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
    TVector4 vCameraForward = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    TINT iStaleFlags = m_pEntity->Unk7F0C2928()->GetPathFinder()->GetStaleFlags();
    TVector4 vPlayerDirection = *m_pPlayer->Unk7F10B95C();
    vPlayerDirection.NormaliseXZ();
    TVector4 vToPlayer;
    TeleportBlockerFunctor oFunctor;
    TUnk7F07DB04 *pWorld = TUnk7F07DB04::GetSingleton();
    TVector4 vMax;
    TVector4 vMin;
    TVector4 vHalfSize = m_pEntity->Unk7F0EE788()->GetHalfSize();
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
        TUnk7F082750 *pHit = pWorld->Unk7F07C0D8(pNode->m_vPosition, m_pEntity->Unk7F0EE788()->GetHalfSize(),
                                                 m_pEntity->Unk7F0EE788(), &oFunctor, 2, -0xB1, 0x27);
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
    Unk7F14A220();
    return TFALSE;
}

TINT fn_7F14A768(ABaseEntity *a_pEntity)
{
    TeleportBlockerFunctor oFunctor;
    oFunctor.m_bBlocked = TFALSE;
    oFunctor.m_bOut = TFALSE;
    oFunctor.m_bIn = TTRUE;
    TUnk7F07DB04::GetSingleton()->Unk7F07C0D8(a_pEntity->Unk7F0EE788()->m_vCenter, a_pEntity->Unk7F0EE788()->GetHalfSize(),
                                              a_pEntity->Unk7F0EE788(), &oFunctor, 2, -0xB1, 0x27);
    if (oFunctor.m_bBlocked)
        return 0;
    if ((*(TUINT *)a_pEntity->m_pFlags & 0xE00) == 0x800)
        return 0;

    TUnk7F165BF8 *pBehaviour = ((TUnk7F14A768Entity *)a_pEntity)->GetBehaviour();
    ACamera *pCamera = lbl_80135134->Unk7F029DBC();
    TFLOAT fFarthest = 0.0f;
    for (TINT i = 0; i < 4; i++)
        fFarthest = TMath::Max(pCamera->m_aViewPlanes[i].GetDistance(a_pEntity->GetPosition()), fFarthest);
    if (!(fFarthest <= fn_7F16609C(pBehaviour)))
        return fn_7F165FE4(pBehaviour) ? 1 : 2;
    return 0;
}

TFLOAT fn_7F14A924(const TVector4 &a_rcPosition)
{
    ACamera *pCamera = lbl_80135134->Unk7F029DBC();
    TFLOAT fHalfFOV = pCamera->m_oMatrix.m_fFOV * 0.5f;
    TFLOAT fDistance = TVector4::Distance(pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION), a_rcPosition);
    return fDistance * s_fRangeScale * fn_7F1E8EE8(fHalfFOV);
}

TBOOL TeleportBlockerFunctor::HitNonSolidObject(TUnk7F082750 *a_pObject)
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
static TSTRIPPED TFLOAT TUnk7F14A068_Stripped1()
{
    return -1.0f;
}

static TSTRIPPED TFLOAT TUnk7F14A068_Stripped2()
{
    return 0.0f;
}
