// Unit 0x7F11B5E0-0x7F11C058: APickupableComponent (OpenToshi's).
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TQuaternion.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"
#include "toshi/TVector4.h"
#include "game/AAttackMessage.h"
#include "game/ABaseEntity.h"
#include "game/ACollisionFunctor.h"
#include "game/APickupableComponent.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"
#include "game/AEntityHash.h"
#include "game/ACollisionMasks.h"

TTRB *APickupableComponent::sm_pTRB;
APickupableComponent::Data *APickupableComponent::sm_pData;

// The players, and the one who threw it, aren't hit by the throw.
class HittableCollisionFunctor : public ACollisionFunctor {
public:
    HittableCollisionFunctor(ABaseEntity *a_pThrower) : m_pThrower(a_pThrower) {}
    virtual TBOOL HitIgnorableObject(ACollisionObject *a_pObject)
    {
        if ((a_pObject->m_iType == 1 || a_pObject->m_iType == 2) && (((ABaseEntity *)a_pObject->m_pOwner)->GetFlags() & AEntityFlags::FLAG_Player))
            return TTRUE;
        return a_pObject == m_pThrower->GetCollisionObject();
    }

    ABaseEntity *m_pThrower; // 0x4
};

APickupableComponent::APickupableComponent(ABaseEntity *a_pOwner, TINT a_iDamage, TINT a_iRecoil, TFLOAT a_fRadius)
    : AEntityComponent(a_pOwner), m_iState(STATE_Idle), m_pThrower(TNULL), m_vVelocity(TVector4::VEC_ZERO), m_fThrownTime(0.0f),
      m_iDamage(a_iDamage), m_iRecoil(a_iRecoil), m_fDamageRadius(a_fRadius)
{
}

APickupableComponent::~APickupableComponent() {}

void APickupableComponent::LoadData()
{
    TString8 strPath("data/entities/GlobalData/APickupableComponentData.trb");
    sm_pTRB = new TTRB();
    if (sm_pTRB->Load(strPath.GetBuffer(), 0) != TTRB::ERROR_OK) {
        delete sm_pTRB;
        sm_pTRB = TNULL;
        return;
    }
    sm_pData = (Data *)sm_pTRB->GetSymbolAddress("Main");
}

void APickupableComponent::UnloadData()
{
    delete sm_pTRB;
    sm_pTRB = TNULL;
    sm_pData = TNULL;
}

void APickupableComponent::ResetComponent()
{
    m_iState = STATE_Idle;
    m_fThrownTime = 0.0f;
    m_pThrower = TNULL;
}

void APickupableComponent::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    switch (a_rcPacket.m_iMessage) {
        case AEntityIOPacket::MESSAGE_Use:
            if (m_iState == STATE_Idle) {
                AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_PickedUp, TNULL);
                a_pCaller->HandleEntityIO(m_pOwner, oPacket);
                m_pThrower = a_pCaller;
                m_iState = STATE_PickedUp;
                m_pOwner->GetCollisionObject()->m_iGroups = 0;
            }
            break;
        case AEntityIOPacket::MESSAGE_Throw:
        case AEntityIOPacket::MESSAGE_Drop: {
            const ThrowData *pThrow = (const ThrowData *)a_rcPacket.m_pData;
            if (pThrow->m_bThrow) {
                TMatrix44::MatToQuat(m_qOrientation, m_pOwner->GetTransform());
                m_iState = STATE_Thrown;
                TVector4 vDirection = pThrow->m_vDirection;
                TVector4 vAxis;
                vAxis.CrossProduct(TVector4::VEC_POSY, vDirection);
                vAxis.Normalise();
                vDirection = TVector4::RotateAboutAxis(vDirection, vAxis, sm_pData->m_fThrowAngle);
                vDirection.Normalise();
                m_vVelocity = vDirection * sm_pData->m_fThrowSpeed;
                m_pOwner->GetCollisionObject()->m_iGroups = CollisionMask_Solid & ~CollisionMask_Players;
                break;
            }
            m_iState = STATE_Dropped;
            break;
        }
        case AEntityIOPacket::MESSAGE_Kill:
            m_iState = STATE_Dropped;
            break;
    }
}

void APickupableComponent::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iState == STATE_Thrown) {
        UpdatePosition(a_fDeltaTime);
        UpdateOrientation(a_fDeltaTime);
        m_fThrownTime += a_fDeltaTime;
        if (m_fThrownTime > 4.0f) {
            m_iState = STATE_Dropped;
            m_pOwner->GetCollisionObject()->m_iGroups = 0;
        }
    }
}

void APickupableComponent::UpdatePosition(TFLOAT a_fDeltaTime)
{
    TVector4 vOldPosition = m_pOwner->GetPosition();
    TVector4 vBase = m_pOwner->GetBasePosition();
    m_vVelocity.y += sm_pData->m_fGravity * a_fDeltaTime;
    TVector4 vMove = m_vVelocity * a_fDeltaTime;
    TFLOAT fDistance = vMove.Magnitude();
    TVector4 vDirection = vMove / fDistance;
    ACollisionObject *pCollision = m_pOwner->GetCollisionObject();
    TVector4 vNormal;
    HittableCollisionFunctor oFunctor(m_pThrower);
    TFLOAT fStep;
    ACollisionObject *pHit = ACollisionManager2::GetSingleton()->CollideSweptSphere(vBase, pCollision->GetRadius(), vDirection, fDistance, &vNormal, 0.0f,
                                                                   &fStep, &oFunctor, pCollision, 0x140, 0, 0x27);
    m_pOwner->SetPosition(vOldPosition + vDirection * fDistance);
    if (pHit) {
        if (m_fDamageRadius > 0.0f)
            DamageNearbyEntities(vDirection);
        m_iState = STATE_Dropped;
        m_pOwner->GetCollisionObject()->m_iGroups = 0;
    }
}

void APickupableComponent::UpdateOrientation(TFLOAT a_fDeltaTime)
{
    TVector4 vAxis;
    vAxis.CrossProduct(TVector4::VEC_NEGY, m_vVelocity);
    vAxis.Normalise();
    m_qOrientation.RotateAroundAxis(vAxis.AsVector3(), sm_pData->m_fSpinSpeed * a_fDeltaTime);
    TMatrix44 oMatrix;
    oMatrix.SetFromQuaternion(m_qOrientation);
    oMatrix.SetTranslation(m_pOwner->GetPosition());
    m_pOwner->SetMatrix(oMatrix);
}

void APickupableComponent::DamageNearbyEntities(TVector4 a_vDirection)
{
    AAttackMessage oMessage(AAttackMessage::ATTACK_ThrownShell, m_pOwner->GetPosition(), m_iDamage, m_iRecoil, a_vDirection, 1);
    AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_PropAttack, &oMessage);
    ACollisionObject *pCollision = m_pOwner->GetCollisionObject();
    TFLOAT fRadius = TMath::Max(m_fDamageRadius, pCollision->GetRadius());
    fRadius += 0.5f;
    TUINT32 uiCount;
    AEntityHashResult *pResults =
        AEntityHash::ms_pSingleton->Query(m_pOwner->GetBasePosition(), fRadius, &uiCount, TNULL, TTRUE, 500, 0, TTRUE);
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = pResults[i].m_pEntity;
        if (m_pOwner != pEntity && pEntity->GetCollisionObject()) {
            TVector4 vNormal;
            TVector4 vSphere = m_pOwner->GetBasePosition();
            vSphere.w = fRadius;
            TFLOAT fDepth;
            if (pEntity->GetCollisionObject()->CollideSphere(vSphere, fDepth, vNormal, 0xFFFFFFFF, TNULL))
                pEntity->HandleEntityIO(m_pOwner, oPacket);
        }
    }
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT APickupableComponent_Stripped() { return -1.0f; }
