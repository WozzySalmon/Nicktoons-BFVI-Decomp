// Unit 0x7F0EE004-0x7F0EE7E8: AGreatCarapaceHead, the great carapace's head.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMemory.h"
#include "game/AAttackMessage.h"
#include "game/AGreatCarapace.h"
#include "game/AGreatCarapaceHead.h"
#include "game/ACollisionObject.h"
#include "game/AEntityFlags.h"
#include "game/ACollisionMasks.h"

TDEFINE_CLASS(AGreatCarapaceHead, ABaseEntity, 0x10000, 16);

AGreatCarapaceHead::AGreatCarapaceHead() : m_pOwner(TNULL), m_pCollision(TNULL)
{
    TVector4 vHalfSize(0.75f, 1.5f, 0.75f, 1.0f);
    SetBBox(vHalfSize);
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Visible;
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Boss;
}

AGreatCarapaceHead::~AGreatCarapaceHead() { delete m_pCollision; }

void AGreatCarapaceHead::CreateHead(AGreatCarapace *a_pOwner)
{
    m_pOwner = a_pOwner;
    ABaseEntity::Create();
    if (!m_pCollision) {
        m_pCollision = new ACollisionObject(this, 2, -1);
        m_pCollision->SetHalfSize(GetHalfSize());
        m_pCollision->m_uiFlags80 |= ACollisionObject::FLAG_ORIENTED;
    }
    m_iCollisionMask = CollisionMask_Props;
    m_pCollision->m_iGroups = CollisionMask_Solid;
}

void AGreatCarapaceHead::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_PlayerAttack) {
        const AAttackMessage *pMessage = (const AAttackMessage *)a_rcPacket.m_pData;
        if (pMessage->m_eType == AAttackMessage::ATTACK_Coconuke)
            m_pOwner->OnHeadHit(a_pCaller);
    }
}

void AGreatCarapaceHead::SetMatrix(const TMatrix44 &a_rcMatrix)
{
    ABaseEntity::SetMatrix(a_rcMatrix);
    if (m_pCollision->IsOriented()) {
        TMatrix44 oMatrix = a_rcMatrix;
        TVector4 vPosition = oMatrix.GetTranslation();
        oMatrix.ClearTranslation();
        m_pCollision->SetCenter(vPosition);
        m_pCollision->SetMatrix(oMatrix);
    }
}

void AGreatCarapaceHead::SetBBox(TVector4 a_vHalfSize)
{
    ABaseEntity::SetBBox(a_vHalfSize);
    m_fEntityRadius = a_vHalfSize.Magnitude();
    if (m_pCollision) {
        m_pCollision->SetHalfSize(a_vHalfSize);
        m_pCollision->m_iGroups = CollisionMask_Solid;
    }
}

void AGreatCarapaceHead::SetPosition(const TVector4 &a_rcPosition)
{
    ABaseEntity::SetPosition(a_rcPosition);
    const TMatrix44 &rcMatrix = GetTransform();
    TVector4 vUp;
    vUp.Set(rcMatrix.AsBasisVector3(BASISVECTOR_UP) * GetCollisionObject()->m_vHalfSize.y);
    TVector4 vCenter = a_rcPosition - vUp;
    m_pCollision->SetCenter(vCenter);
}

TVector4 AGreatCarapaceHead::GetBasePosition()
{
    if (m_pCollision)
        return m_pCollision->GetCenter();
    return ABaseEntity::GetBasePosition();
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AGreatCarapaceHead_Stripped() { return -1.0f; }
