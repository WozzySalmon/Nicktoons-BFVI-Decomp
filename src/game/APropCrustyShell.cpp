// Unit 0x7F12E5FC-0x7F12F718: APropCrustyShell, the shell of the crabs.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ACrustyArmoured.h"
#include "game/AEntityIOPacket.h"
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "game/APlayerEntity.h"
#include "game/APropCrustyShell.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"
#include "game/AGndMotorComponent.h"
#include "game/APickupableComponent.h"
#include "game/AAttackMessage.h"
#include "game/AEntityHash.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TModelSceneObject.h"
#include "toshi/TMathConstants.h"
#include "game/ACollisionMasks.h"


TDEFINE_CLASS(APropCrustyShell, AProp, 0x10000, 16);

APropCrustyShell::APropCrustyShell()
    : m_pPickupable(TNULL), m_fExplosionRadius(2.0f), m_iExplosionDamage(1), m_iExplosionRecoil(1)
{
    SetVisible(TFALSE);
    SetHash(0);
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_AlwaysUpdate;
    m_iCollisionMask = 0;
}

APropCrustyShell::~APropCrustyShell()
{
    delete m_pPickupable;
}

void APropCrustyShell::ProcessParams(AEntityParams *a_pProperties)
{
    ABaseEntity::ProcessParams(a_pProperties);
    CreateModelComponent();
    CreateCollision();
    SetState(STATE_Idle);
    SetVisible(TTRUE);
    CreatePickupable();
}

void APropCrustyShell::SetBBox(TVector4 a_vHalfSize)
{
    TVector4 vHalfSize(0.4f, 0.3f, 0.4f, 1.0f);
    ABaseEntity::SetBBox(vHalfSize);
    m_fEntityRadius = vHalfSize.Magnitude();
    GetCollisionObject()->SetHalfSize(vHalfSize);
}

void APropCrustyShell::Initialise(ACrustyArmoured *a_pOwner)
{
    CreateModelComponent();
    CreateCollision();
    m_pOwner = a_pOwner;
    GetCollisionObject()->m_iGroups = 0;
    CreatePickupable();
    SetState(STATE_Free);
}

void APropCrustyShell::SetActive(TBOOL a_bActive, TBOOL a_bHiding)
{
    if (a_bActive) {
        SetState(STATE_Idle);
        SetHash(1);
        m_pPickupable->ResetComponent();
        if (a_bHiding) {
            SetState(STATE_Hiding);
        } else {
            m_iCollisionMask = 0;
            SetState(STATE_Worn);
            ACrustyArmoured *pOwner = m_pOwner;
            m_fExplosionRadius = pOwner->GetShellRadius();
            m_iExplosionDamage = pOwner->GetShellDamage();
            m_iExplosionRecoil = pOwner->GetShellRecoil();
        }
        GetModelComponent()->m_pModelInstance->m_pSceneObject->SetOpacity(1.0f);
        SetVisible(TTRUE);
    } else {
        SetState(STATE_Free);
        SetOwner(TNULL);
    }
}

void APropCrustyShell::CreateCollision()
{
    if (!GetCollisionObject()) {
        m_pCollisionObject = new ACollisionObject(this, 1, -1);
        SetBBox(TVector4::VEC_ZERO);
    }
}

void APropCrustyShell::CreatePickupable()
{
    m_pPickupable = new APickupableComponent(this, 2, 1, 1.0f);
    m_oEffect.Initialize("Wpn_Expl_CrustyBoomerang");
}

const TCHAR *APropCrustyShell::GetModelName() { return "CrustyShell.trb"; }

void APropCrustyShell::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (GetState() < 0)
        return;
    switch (a_rcPacket.m_iMessage) {
    case AEntityIOPacket::MESSAGE_Use:
        if (GetState() != STATE_Uncovered && GetState() != STATE_Worn && GetState() != STATE_Thrown && GetState() != STATE_Hiding)
            OnHit(a_pCaller, a_rcPacket);
        break;
    case AEntityIOPacket::MESSAGE_Kill:
    case AEntityIOPacket::MESSAGE_Throw:
        m_pPickupable->HandleEntityIO(a_pCaller, a_rcPacket);
        break;
    }
}

void APropCrustyShell::OnHit(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (m_pOwner) {
        if (GetState() == STATE_Hiding) {
            m_iCollisionMask = 0;
            GetCollisionObject()->m_iGroups = 0;
            SetState(STATE_Uncovered);
        }
    } else if (GetState() == STATE_Idle || GetState() == STATE_Targeted) {
        m_pHitter = a_pCaller;
        SetState(STATE_Hit);
        m_pPickupable->HandleEntityIO(a_pCaller, a_rcPacket);
    }
}

void APropCrustyShell::Tick(TFLOAT a_fDeltaTime)
{
    AProp::Tick(a_fDeltaTime);
    m_pPickupable->Tick(a_fDeltaTime);
    switch (m_iEntityState) {
    case STATE_Thrown: {
        TVector4 vGravity(0.0f, m_fGravity, 0.0f, 1.0f);
        SetPosition(GetPosition() + m_vVelocity * a_fDeltaTime);
        m_vVelocity += vGravity * a_fDeltaTime;
        if (m_vVelocity.y > 100.0f) {
            SetState(STATE_Exploding);
            return;
        }
        if (m_fThrowTime < m_fRiseTime * 2.0f) {
            m_fThrowTime += a_fDeltaTime;
            TFLOAT fAngle = TMath::Abs(a_fDeltaTime / m_fRiseTime) * g_fPi;
            TMatrix44 oMatrix = GetTransform();
            oMatrix.RotateZ2(fAngle);
            SetMatrix(oMatrix);
        }
        TFLOAT fDistance = 0.2f;
        ACollisionObject *pHit = ACollisionManager2::GetSingleton()->CollideRaySolidFast(GetPosition(), TVector4::VEC_POSY, fDistance, GetCollisionObject(), TNULL, 0, ~0xB0, 39);
        if (pHit && !pHit->m_pOwner->IsA(&ACrustyArmoured::ms_oClass)) {
            m_pOwner = TNULL;
            if (pHit->m_iType == 1 || pHit->m_iType == 2)
                SetState(STATE_Triggered);
            else
                SetState(STATE_Idle);
        }
        break;
    }
    case STATE_Triggered:
        SetState(STATE_Exploding);
        break;
    case STATE_Idle:
        if (m_fStateTime > 3.5f)
            SetState(STATE_FadeOut);
        break;
    case STATE_FadeOut: {
        TFLOAT fAlpha = TMath::Max(0.0f, 1.0f - m_fStateTime);
        GetModelComponent()->m_pModelInstance->m_pSceneObject->SetOpacity(fAlpha);
        if (fAlpha == 0.0f)
            SetState(STATE_Free);
        break;
    }
    case STATE_Exploding:
        SetState(STATE_Free);
        break;
    }
    if (m_pPickupable->m_iState == APickupableComponent::STATE_Dropped && GetState() != STATE_Exploding && GetState() != STATE_Free)
        SetState(STATE_Triggered);
    m_oEffect.Update(a_fDeltaTime);
}

void APropCrustyShell::Throw(const TVector4 &a_rcVelocity)
{
    SetState(STATE_Thrown);
    m_vVelocity = a_rcVelocity;
    m_fThrowTime = 0.0f;
    m_fGravity = m_pOwner->GetMotor()->GetGravity();
    m_fRiseTime = TMath::Abs(m_vVelocity.y / m_fGravity);
}

void APropCrustyShell::OnLeaveState(TINT a_iState) {}

void APropCrustyShell::OnEnterState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_Hiding:
        m_iCollisionMask = CollisionMask_Props;
        GetCollisionObject()->m_iGroups = CollisionMask_Solid;
        break;
    case STATE_Exploding: {
        SetVisible(TFALSE);
        SetHash(0);
        TMatrix44 oMatrix = GetTransform();
        TVector4 vPosition = oMatrix.GetTranslation();
        vPosition.y -= GetHalfSize().y;
        oMatrix.SetTranslation(vPosition);
        m_oEffect.TriggerEffect(oMatrix);
        TUINT32 uiCount;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(GetPosition(), m_fExplosionRadius, &uiCount, TNULL, TTRUE, 500, 0, TTRUE);
        for (TUINT32 i = 0; i < uiCount; i++) {
            ABaseEntity *pEntity = GetHashResult(pResults, i).m_pEntity;
            if (pEntity->IsA(&APlayerEntity::ms_oClass)) {
                TVector4 vDirection = pEntity->GetPosition() - GetPosition();
                vDirection.Normalise();
                AAttackMessage oHit(AAttackMessage::ATTACK_Other, pEntity->GetPosition(), m_iExplosionDamage, m_iExplosionRecoil, vDirection, 0);
                AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_PropAttack, &oHit);
                pEntity->HandleEntityIO(this, oPacket);
            }
        }
        break;
    }
    case STATE_Idle:
        m_iCollisionMask = CollisionMask_Props;
        GetCollisionObject()->m_iGroups = CollisionMask_Solid;
        break;
    case STATE_Thrown:
        GetCollisionObject()->m_iGroups = CollisionMask_Solid;
        break;
    case STATE_Worn:
        GetCollisionObject()->m_iGroups = 0;
        m_iCollisionMask = 0;
        break;
    case STATE_FadeOut:
        GetCollisionObject()->m_iGroups = CollisionMask_Fallen;
        m_iCollisionMask = CollisionMask_Fallen;
        break;
    case STATE_Free:
        SetVisible(TFALSE);
        SetHash(0);
        SetOwner(TNULL);
        break;
    }
}

void APropCrustyShell::SetOwner(ACrustyArmoured *a_pOwner) { m_pOwner = a_pOwner; }

void APropCrustyShell::PutOn(ACrustyArmoured *a_pOwner)
{
    SetOwner(a_pOwner);
    SetState(STATE_Worn);
}

void APropCrustyShell::SetTargeted(TBOOL a_bTargeted)
{
    if (a_bTargeted == TTRUE) {
        SetState(STATE_Targeted);
    } else if (a_bTargeted == TFALSE) {
        if (GetState() == STATE_Targeted)
            SetState(STATE_Idle);
    }
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT APropCrustyShell_Stripped()
{
    return -1.0f;
}
