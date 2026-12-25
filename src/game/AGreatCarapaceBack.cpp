// Unit 0x7F0ECF50-0x7F0EE004: AGreatCarapaceBack, the parts of the great
// carapace's shell.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMemory.h"
#include "game/AAttackMessage.h"
#include "game/AEntityModelComponent.h"
#include "game/AGreatCarapace.h"
#include "game/AGreatCarapaceBack.h"
#include "game/AModel.h"
#include "game/AModelInstance.h"
#include "game/ARandom.h"
#include "game/ACollisionModelSet.h"
#include "game/ACollisionModelInstance.h"
#include "game/ACollisionObject.h"
#include "game/AEntityFlags.h"
#include "game/ACollisionMasks.h"

TDEFINE_CLASS(AGreatCarapaceBack, ABaseEntity, 0x10000, 16);

AGreatCarapaceBack::AGreatCarapaceBack()
    : m_iPart(PART_LeftShoulder), m_pOwner(TNULL), m_pModel(TNULL), m_pCollision(TNULL), m_iShake(-1), m_fShakeAngle(0.0f),
      m_bShakeBack(TFALSE)
{
    TVector4 vHalfSize(1.75f, 1.5f, 2.5f, 1.0f);
    SetBBox(vHalfSize);
    SetVisible(TTRUE);
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Boss;
    m_oRestMatrix = TMatrix44::IDENTITY;
}

AGreatCarapaceBack::~AGreatCarapaceBack()
{
    delete m_pModel;
    if (m_pCollision) {
        delete m_pCollision->m_pModelInstance;
        delete m_pCollision;
    }
}

void AGreatCarapaceBack::CreatePart(AGreatCarapace *a_pOwner, TINT a_iPart, const TCHAR *a_szDebris)
{
    m_iPart = a_iPart;
    m_pOwner = a_pOwner;
    ABaseEntity::Create();
    switch (m_iPart) {
        case PART_LeftShoulder:
            m_pModel = new AEntityModelComponent(this, "Lshoulder.trb");
            break;
        case PART_RightShoulder:
            m_pModel = new AEntityModelComponent(this, "Rshoulder.trb");
            break;
        case PART_Carapace:
            m_pModel = new AEntityModelComponent(this, "cara.trb");
            break;
    }
    if (!m_pCollision) {
        m_pCollision = new ACollisionObject(this, 2, -1);
        ACollisionModelSet *pMeshes = m_pModel->m_pModelInstance->m_pModel->m_pCollision;
        if (pMeshes) {
            ACollisionModelInstance *pMesh = new ACollisionModelInstance();
            pMesh->Create(pMeshes, m_pModel->m_pModelInstance->m_pSceneObject);
            m_pCollision->m_pModelInstance = pMesh;
        } else {
            m_pCollision->SetHalfSize(GetHalfSize());
        }
        m_pCollision->m_uiFlags80 |= ACollisionObject::FLAG_ORIENTED;
    }
    m_iCollisionMask = CollisionMask_Props;
    m_pCollision->m_iGroups = CollisionMask_Solid;
}

void AGreatCarapaceBack::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_PlayerAttack) {
        const AAttackMessage *pMessage = (const AAttackMessage *)a_rcPacket.m_pData;
        if (pMessage->m_eType == AAttackMessage::ATTACK_Coconuke)
            m_pOwner->OnPartHit(a_pCaller, m_iPart);
    }
}

void AGreatCarapaceBack::SetMatrix(const TMatrix44 &a_rcMatrix)
{
    ABaseEntity::SetMatrix(a_rcMatrix);
    if (m_iShake < 0)
        m_oRestMatrix = a_rcMatrix;
    if (m_pCollision->IsOriented()) {
        TMatrix44 oMatrix = a_rcMatrix;
        TVector4 vPosition = oMatrix.GetTranslation();
        oMatrix.ClearTranslation();
        m_pCollision->SetCenter(vPosition);
        m_pCollision->SetMatrix(oMatrix);
    }
}

void AGreatCarapaceBack::SetBBox(TVector4 a_vHalfSize)
{
    ABaseEntity::SetBBox(a_vHalfSize);
    m_fEntityRadius = a_vHalfSize.Magnitude();
    if (m_pCollision) {
        m_pCollision->SetHalfSize(a_vHalfSize);
        m_pCollision->m_iGroups = CollisionMask_Solid;
    }
}

void AGreatCarapaceBack::SetPosition(const TVector4 &a_rcPosition)
{
    ABaseEntity::SetPosition(a_rcPosition);
    const TMatrix44 &rcMatrix = GetTransform();
    TVector4 vUp;
    vUp.Set(rcMatrix.AsBasisVector3(BASISVECTOR_UP) * GetCollisionObject()->m_vHalfSize.y);
    TVector4 vCenter = a_rcPosition - vUp;
    m_pCollision->SetCenter(vCenter);
}

TVector4 AGreatCarapaceBack::GetBasePosition()
{
    if (m_pCollision)
        return m_pCollision->GetCenter();
    return ABaseEntity::GetBasePosition();
}

void AGreatCarapaceBack::SetVisible(TBOOL a_bVisible)
{
    ABaseEntity::SetVisible(a_bVisible);
    if (m_pModel)
        m_pModel->m_pModelInstance->SetVisible(a_bVisible);
    if (m_pCollision) {
        if (a_bVisible)
            m_pCollision->m_iGroups = CollisionMask_Solid;
        else
            m_pCollision->m_iGroups = 0;
    }
}

void AGreatCarapaceBack::PreRenderUpdate()
{
    if (IsFlagged(AEntityFlags::FLAG_Moved))
        m_pModel->SetTransform(m_oMatrix);
    if ((GetFlags() & AEntityFlags::LOD_Mask) != AEntityFlags::LOD_High) {
        m_pModel->m_pModelInstance->SetVisible(TFALSE);
    } else {
        AModelInstance *pInstance = m_pModel->m_pModelInstance;
        pInstance->SetVisible(IsFlagged(AEntityFlags::FLAG_Visible));
    }
}

void AGreatCarapaceBack::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pModel)
        m_pModel->Tick(a_fDeltaTime);
    if (m_iShake >= 0) {
        UpdateShaking(a_fDeltaTime);
        if (m_iShake > NUM_SHAKES)
            m_iShake = -1;
    }
    ABaseEntity::Tick(a_fDeltaTime);
}

void AGreatCarapaceBack::StartShaking()
{
    if (!IsFlagged(AEntityFlags::FLAG_Visible))
        return;
    TFLOAT fBest = 0.0f;
    TVector4 vDirection(ARandom::GetSingleton()->m_oRandom.GetFloat() * 2.0f - 1.0f, 0.0f,
                        ARandom::GetSingleton()->m_oRandom.GetFloat() * 2.0f - 1.0f);
    vDirection.NormaliseXZ();
    TFLOAT fAngle = 0.175f;
    for (TINT i = 0; i < NUM_SHAKES; i++) {
        TINT iDirection = 0;
        fBest = TVector4::DotProduct4(vDirection, TVector4::VEC_POSX);
        TFLOAT fDot = TVector4::DotProduct4(vDirection, TVector4::VEC_NEGX);
        if (fDot > fBest) {
            fBest = fDot;
            iDirection = 1;
        }
        fDot = TVector4::DotProduct4(vDirection, TVector4::VEC_NEGZ);
        if (fDot > fBest) {
            fBest = fDot;
            iDirection = 2;
        }
        fDot = TVector4::DotProduct4(vDirection, TVector4::VEC_POSZ);
        if (fDot > fBest)
            iDirection = 3;
        m_aShakes[i].m_iDirection = iDirection;
        if (iDirection % 2 == 1)
            fAngle = -fAngle;
        m_aShakes[i].m_fAngle = fAngle;
        fAngle *= -0.9f;
    }
    m_iShake = 0;
    m_fShakeAngle = 0.0f;
    m_bShakeBack = TFALSE;
}

void AGreatCarapaceBack::UpdateShaking(TFLOAT a_fDeltaTime)
{
    TMatrix44 oMatrix = GetTransform();
    TFLOAT fTarget = m_aShakes[m_iShake].m_fAngle;
    TFLOAT fStep = a_fDeltaTime * 3.2f;
    if (m_bShakeBack == TTRUE)
        fTarget = -fTarget;
    if (fTarget > 0.0f && fStep + m_fShakeAngle > fTarget)
        fStep = fTarget - m_fShakeAngle;
    else if (fTarget < 0.0f && m_fShakeAngle - fStep < fTarget)
        fStep = m_fShakeAngle - fTarget;
    TFLOAT fAngle = fStep;
    if (fTarget < 0.0f)
        fAngle = -fAngle;
    if (m_aShakes[m_iShake].m_iDirection == 0 || m_aShakes[m_iShake].m_iDirection == 1)
        oMatrix.RotateZ2(fAngle);
    else
        oMatrix.RotateX2(fAngle);
    SetMatrix(oMatrix);
    m_fShakeAngle += fAngle;
    if ((fAngle < 0.0f && m_fShakeAngle <= fTarget) || (fAngle >= 0.0f && m_fShakeAngle >= fTarget)) {
        if (!m_bShakeBack) {
            m_bShakeBack = TTRUE;
            m_fShakeAngle = 0.0f;
        } else {
            m_iShake++;
            m_bShakeBack = TFALSE;
            m_fShakeAngle = 0.0f;
        }
    }
}

void AGreatCarapaceBack::Reset() { SetVisible(TTRUE); }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AGreatCarapaceBack_Stripped() { return -1.0f; }
