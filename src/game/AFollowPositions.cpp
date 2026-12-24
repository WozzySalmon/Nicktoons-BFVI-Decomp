// Unit 0x7F10C694-0x7F10D2DC: AFollowPositions (include/game/AFollowPositions.h).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ACharEntity.h"
#include "game/ACollisionFunctor.h"
#include "game/APlayerEntity.h"
#include "game/AGndMotorComponent.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"
#include "game/AFollowPositions.h"
#include "game/APlayer.h"

extern const TFLOAT g_fPi __asm__("lbl_80136CAC");


// How wide the part of the circle is that the followers are on.
static TFLOAT s_fSpread = g_fPi * 0.8f;

// Doesn't hit one object.
class AIgnoreFunctor : public ACollisionFunctor {
public:
    AIgnoreFunctor(ACollisionObject *a_pIgnored) : m_pIgnored(a_pIgnored) {}
    virtual TBOOL HitIgnorableObject(ACollisionObject *a_pObject);

    ACollisionObject *m_pIgnored; // 0x4
};

template <> AFollowPositions::Follower *AFollowPositions::Followers::PushBack();
template <> AFollowPositions::Followers::Iterator AFollowPositions::Followers::GetIterator(TINT a_iIndex);
template <> AFollowPositions::Followers::Iterator AFollowPositions::Followers::Erase(const Iterator &a_rIterator);
template <> void AFollowPositions::Followers::Clear();

AFollowPositions::AFollowPositions(APlayer *a_pPlayer)
    : m_pPlayer(a_pPlayer)
{
}

AFollowPositions::~AFollowPositions() {}

void AFollowPositions::Add(ABaseEntity *a_pEntity)
{
    m_oFollowers.PushBack()->m_pEntity = a_pEntity;
    Update();
}

const TVector4 &AFollowPositions::GetPosition(ABaseEntity *a_pEntity)
{
    for (TINT i = 0; i < m_oFollowers.Size(); i++) {
        if (m_oFollowers.m_aItems[i].m_pEntity == a_pEntity)
            return m_oFollowers.m_aItems[i].m_vPosition;
    }
    return TVector4::VEC_ZERO;
}

void AFollowPositions::Remove(ABaseEntity *a_pEntity)
{
    for (TINT i = 0; i < m_oFollowers.Size(); i++) {
        Follower *pFollowers = m_oFollowers.GetArray();
        if (pFollowers[i].m_pEntity == a_pEntity) {
            pFollowers[i].m_pEntity = TNULL;
            m_oFollowers.Erase(m_oFollowers.GetIterator(i));
            Update();
            return;
        }
    }
}

void AFollowPositions::Clear()
{
    for (TINT i = 0; i < m_oFollowers.Size(); i++)
        m_oFollowers.m_aItems[i].m_pEntity = TNULL;
    m_oFollowers.Clear();
}

TBOOL AFollowPositions::Contains(ABaseEntity *a_pEntity)
{
    for (TINT i = 0; i < m_oFollowers.Size(); i++) {
        if (m_oFollowers.m_aItems[i].m_pEntity == a_pEntity)
            return TTRUE;
    }
    return TFALSE;
}

void AFollowPositions::Update()
{
    if (m_oFollowers.Size() <= 0)
        return;
    TFLOAT fStart = g_fPi - s_fSpread * 0.5f;
    TFLOAT fStep = m_oFollowers.Size() > 1 ? s_fSpread / (TFLOAT)(m_oFollowers.Size() - 1) : 0.0f;
    ABaseEntity *apEntities[MAX_FOLLOWERS];
    TINT iNumEntities = 0;
    TVector4 vDirection = (const TVector4 &)m_pPlayer->m_pPlayer->GetTransform().m_f31;
    if (m_oFollowers.Size() <= 1)
        vDirection.RotateY(g_fPi);
    else
        vDirection.RotateY(fStart);
    TVector4 vNewPlace;
    TINT i;
    for (i = 0; i < m_oFollowers.Size(); i++) {
        vDirection.NormaliseXZ();
        vNewPlace = vDirection;
        apEntities[i] = m_oFollowers.m_aItems[i].m_pEntity;
        iNumEntities++;
        FindPlace(m_pPlayer->m_pPlayer, m_oFollowers.m_aItems[i].m_pEntity, vNewPlace);
        m_oFollowers.m_aItems[i].m_vPosition = vNewPlace;
        vDirection.RotateY(fStep);
    }
    // Each gets the place it is nearest to, seen from the player.
    for (i = 0; i < m_oFollowers.Size(); i++) {
        TVector4 vPlace;
        TVector4 vEntity;
        vPlace = m_oFollowers.GetArray()[i].m_vPosition - m_pPlayer->m_pPlayer->GetPosition();
        vPlace.Normalise();
        TINT iBest = -1;
        TFLOAT fBest = -2.0f;
        for (TINT j = 0; j < iNumEntities; j++) {
            if (!apEntities[j])
                continue;
            vEntity = apEntities[j]->GetPosition() - m_pPlayer->m_pPlayer->GetPosition();
            vEntity.Normalise();
            TFLOAT fDot = TVector4::DotProduct3(vEntity, vPlace);
            if (fDot >= fBest) {
                fBest = fDot;
                iBest = j;
            }
        }
        m_oFollowers.GetArray()[i].m_pEntity = apEntities[iBest];
        apEntities[iBest] = TNULL;
    }
}

void AFollowPositions::FindPlace(ABaseEntity *a_pLeader, ABaseEntity *a_pFollower, TVector4 &a_rvPlace)
{
    TFLOAT fDistance = APlayerEntity::ms_pData->m_fFollowMaxDistance;
    TFLOAT fMinDistance = APlayerEntity::ms_pData->m_fFollowMinDistance;
    TVector4 vAhead = (const TVector4 &)a_pLeader->GetTransform().m_f31 * APlayerEntity::ms_pData->m_fFollowCircleDistance;
    TVector4 vFrom = a_pLeader->GetCollisionObject()->GetCenter();
    vFrom -= vAhead;
    AIgnoreFunctor oFunctor(a_pFollower->GetCollisionObject());
    if (ACollisionManager2::GetSingleton()->CollideRaySolidFast(vFrom, a_rvPlace, fDistance, a_pLeader->GetCollisionObject(), &oFunctor, 0,
                                                  a_pFollower->m_iCollisionMask, 0x27))
        fDistance -= a_pFollower->m_fEntityRadius * 1.1f;
    TFLOAT fGround = -1.0f;
    TVector4 vEye = ((ACharEntity *)a_pLeader)->GetEyePosition();
    vEye -= vAhead;
    while (fDistance > fMinDistance) {
        vFrom = vEye + a_rvPlace * fDistance;
        fGround = 4.5f;
        if (AGndMotorComponent::IsStandableCollisionObject(
                ACollisionManager2::GetSingleton()->CollideRaySolidFast(vFrom, TVector4::VEC_POSY, fGround, a_pFollower->GetCollisionObject(),
                                                          TNULL, 0, a_pFollower->m_iCollisionMask, 0x27),
                TVector4::VEC_ZERO)) {
            a_rvPlace = vFrom;
            a_rvPlace.y += fGround;
            return;
        }
        fDistance -= 0.5f;
    }
    a_rvPlace = TVector4::VEC_ZERO;
}

void AFollowPositions::Unk7F10D020() {}

// T2Vector's own code (toshi/T2Vector.h), written out so that it comes here.
template <> AFollowPositions::Follower *AFollowPositions::Followers::PushBack()
{
    return &m_aItems[m_iNumElements++];
}

template <> AFollowPositions::Followers::Iterator AFollowPositions::Followers::GetIterator(TINT a_iIndex)
{
    return Iterator(a_iIndex, this);
}

template <> AFollowPositions::Followers::Iterator AFollowPositions::Followers::Erase(const Iterator &a_rIterator)
{
    for (TINT i = a_rIterator.m_iIndex; i < m_iNumElements - 1; i++)
        m_aItems[i] = m_aItems[i + 1];

    m_aItems[m_iNumElements - 1] = AFollowPositions::Follower();
    m_iNumElements--;
    return Iterator(a_rIterator.m_iIndex, this);
}

template <> void AFollowPositions::Followers::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        m_aItems[i] = AFollowPositions::Follower();

    m_iNumElements = 0;
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AFollowPositions_Stripped()
{
    return -1.0f;
}

inline AFollowPositions::FollowerBase::FollowerBase() { m_pEntity = TNULL; }

inline TBOOL AIgnoreFunctor::HitIgnorableObject(ACollisionObject *a_pObject) { return m_pIgnored == a_pObject; }
