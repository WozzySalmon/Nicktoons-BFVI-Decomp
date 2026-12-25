// Unit 0x7F1208D4-0x7F123C34: APropInteractable.
#pragma implementation "APropExplosionFilter.h"

#include <new>
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TModelAnimInterface.h"
#include "toshi/TObject.h"
#include "toshi/TStringManager.h"
#include "toshi/TVector4.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TModelSceneObject.h"
#include "game/AAttackMessage.h"
#include "game/ACamera.h"
#include "game/ACharEntity.h"
#include "game/AEntityModelComponent.h"
#include "game/AEntityParams.h"
#include "game/AModelInstance.h"
#include "game/APickupableComponent.h"
#include "game/APickupData.h"
#include "game/APickupSolid.h"
#include "game/APlayerEntity.h"
#include "game/APropInteractable.h"
#include "game/APropExplosionFilter.h"
#include "game/ARandom.h"
#include "game/AShakerComponent.h"
#include "game/SoundFunctions.h"
#include "game/AVibrationManager.h"
#include "game/ADebrisSoundData.h"
#include "game/AUsePrompt.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"
#include "game/AShadow.h"
#include "game/AEntityFlags.h"
#include "game/APlayer.h"
#include "game/ABounceMatComponent.h"
#include "game/ACameraManager.h"
#include "game/AUsePromptManager.h"
#include "game/AEntityHash.h"
#include "game/ACollisionMasks.h"


// The pickup with this name, or 23 (game/GetPickupType.cpp).
TINT GetPickupType(const TCHAR *a_szName);

// A random speed for a thing that is dropped (game/RandomVelocity.cpp).
TVector4 RandomVelocityAlong(TVector4 a_vDirection, TFLOAT a_fSpeed, TFLOAT a_fLift, TINT a_iMinDivisor, TINT a_iMaxDivisor) __asm__("RandomVelocityAlong__FR8TVector4PC8TVector4iiff");

static inline TFLOAT DegToRad(TFLOAT a_fDeg) { return a_fDeg * 0.017453294f; }

// Inline, but in this file only: the others call the copy here.
inline TBOOL APropExplosionFilter::Accept(ABaseEntity *a_pEntity)
{
    if (m_pOwner != a_pEntity &&
        ((a_pEntity->GetFlags() & AEntityFlags::FLAG_Player) || a_pEntity->IsFlagged(AEntityFlags::FLAG_Enemy) || a_pEntity->IsA(&APropInteractable::ms_oClass)))
        return TTRUE;
    return TFALSE;
}

TDEFINE_CLASS(APropInteractable, AProp, 0x10000, 16);

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT APropInteractable_Stripped1() { return 0.0f; }

APropInteractable::APropInteractable()
    : m_iState(STATE_Idle), m_iIdleAnim(-1), m_iInteractAnim(-1), m_iDestroyAnim(-1), m_iPickupType(23), m_iPickupCount(0), m_iUnused160(0),
      m_pCaller(TNULL), m_bSpawnPickups(TFALSE), m_iMaxHitPoints(-1), m_iHitPoints(-1), m_fTimer(0.0f), m_fDestructionDelay(0.0f),
      m_fRespawnDelay(5.0f), m_fDamageRadius(2.0f), m_iDamage(0), m_iRecoil(0), m_fTimeoutTime(0.0f), m_fTimeout(0.0f),
      m_fFadeOutTime(0.0f), m_fFadeInTime(0.0f), m_fSpawnPickupsDelay(0.0f), m_fSpawnPickupsTime(0.0f), m_pPickupable(TNULL),
      m_pShaker(TNULL), m_oUnused3A0(&g_oGlobalAllocator, 0, 2), m_bDone(TFALSE), m_bUnlocked(TFALSE), m_iImpactSound(-1),
      m_iExplosionSound(-1), m_pShadow(TNULL), m_pIcon(TNULL)
{
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Boss;
    m_pMat = new ABounceMatComponent(this);
}

APropInteractable::~APropInteractable()
{
    delete m_pShadow;
    delete m_pPickupable;
    delete m_pMat;
    delete m_pShaker;
}

void APropInteractable::ProcessParams(AEntityParams *a_pParams)
{
    AProp::ProcessParams(a_pParams);
    m_pMat->FindAnimations();
    TBOOL bValue = TFALSE;
    a_pParams->GetBoolValue(&bValue, "Pickupable");
    m_oFlags.Set(FLAG_Pickupable, bValue);
    a_pParams->GetBoolValue(&bValue, "HasShadow");
    if (bValue)
        m_pShadow = new AShadow(0, 1.0f);
    a_pParams->GetBoolValue(&bValue, "DestroyOnTouch");
    m_oFlags.Set(FLAG_DestroyOnTouch, bValue);
    a_pParams->GetBoolValue(&bValue, "AnimateOnTouch");
    m_oFlags.Set(FLAG_AnimateOnTouch, bValue);
    a_pParams->GetBoolValue(&bValue, "TriggerOnTouch");
    m_oFlags.Set(FLAG_TriggerOnTouch, bValue);
    a_pParams->GetBoolValue(&bValue, "SpawnPickupsOnTouch");
    m_oFlags.Set(FLAG_SpawnPickupsOnTouch, bValue);
    a_pParams->GetBoolValue(&bValue, "DamageOnTouch");
    m_oFlags.Set(FLAG_DamageOnTouch, bValue);
    a_pParams->GetBoolValue(&bValue, "AnimateOnAttack");
    m_oFlags.Set(FLAG_AnimateOnAttack, bValue);
    if (bValue) {
        const TCHAR *szImpact = TNULL;
        a_pParams->GetValue(&szImpact, "ImpactFX");
        if (TStringManager::String8Length(szImpact) != 0) {
            m_oImpactFX.Initialize(szImpact);
            m_oFlags.Set(FLAG_HasImpactFX);
        }
        m_iImpactSound = FindSound(ADebrisSoundData::ms_pSingleton->GetSound(szImpact));
    }
    a_pParams->GetBoolValue(&bValue, "TriggerOnAttack");
    m_oFlags.Set(FLAG_TriggerOnAttack, bValue);
    a_pParams->GetBoolValue(&bValue, "SpawnPickupsOnAttack");
    m_oFlags.Set(FLAG_SpawnPickupsOnAttack, bValue);
    a_pParams->GetBoolValue(&bValue, "DestroyOnInteract");
    m_oFlags.Set(FLAG_DestroyOnInteract, bValue);
    a_pParams->GetBoolValue(&bValue, "AnimateOnInteract");
    m_oFlags.Set(FLAG_AnimateOnInteract, bValue);
    a_pParams->GetBoolValue(&bValue, "TriggerOnInteract");
    m_oFlags.Set(FLAG_TriggerOnInteract, bValue);
    a_pParams->GetBoolValue(&bValue, "SpawnPickupsOnInteract");
    m_oFlags.Set(FLAG_SpawnPickupsOnInteract, bValue);
    a_pParams->GetBoolValue(&bValue, "DestroyOnTriggered");
    m_oFlags.Set(FLAG_DestroyOnTriggered, bValue);
    a_pParams->GetBoolValue(&bValue, "AnimateOnTriggered");
    m_oFlags.Set(FLAG_AnimateOnTriggered, bValue);
    a_pParams->GetBoolValue(&bValue, "SpawnPickupsOnTriggered");
    m_oFlags.Set(FLAG_SpawnPickupsOnTriggered, bValue);
    a_pParams->GetBoolValue(&bValue, "TriggerOnDestroy");
    m_oFlags.Set(FLAG_TriggerOnDestroy, bValue);
    a_pParams->GetBoolValue(&bValue, "SpawnPickupsOnDestroy");
    m_oFlags.Set(FLAG_SpawnPickupsOnDestroy, bValue);
    a_pParams->GetBoolValue(&bValue, "RespawnOnDestroy");
    m_oFlags.Set(FLAG_RespawnOnDestroy, bValue);
    a_pParams->GetBoolValue(&bValue, "CameraShakeOnAnimationEnd");
    m_oFlags.Set(FLAG_CameraShakeOnAnimationEnd, bValue);
    a_pParams->GetBoolValue(&bValue, "BigBash");
    m_oFlags.Set(FLAG_BigBash, bValue);
    a_pParams->GetBoolValue(&bValue, "JumpSlam");
    m_oFlags.Set(FLAG_JumpSlam, bValue);
    a_pParams->GetBoolValue(&bValue, "CodedAnimation");
    m_oFlags.Set(FLAG_CodedAnimation, bValue);
    a_pParams->GetBoolValue(&bValue, "AnimateOnce");
    m_oFlags.Set(FLAG_AnimateOnce, bValue);
    a_pParams->GetBoolValue(&bValue, "TriggerOnce");
    m_oFlags.Set(FLAG_TriggerOnce, bValue);
    a_pParams->GetBoolValue(&bValue, "SpawnPickupsOnce");
    m_oFlags.Set(FLAG_SpawnPickupsOnce, bValue);
    const TCHAR *szPickup;
    a_pParams->GetValue(&szPickup, "PickupType");
    m_iPickupType = GetPickupType(szPickup);
    a_pParams->GetValue(&m_iPickupCount, "PickupCount");
    a_pParams->GetValue(&m_iMaxHitPoints, "HitPoints");
    m_iHitPoints = m_iMaxHitPoints;
    if (m_iMaxHitPoints == -1)
        m_oFlags.Set(FLAG_Indestructible);
    if (m_iHitPoints >= 0 || m_oFlags.IsSet(FLAG_Pickupable)) {
        const TCHAR *szExplosion = TNULL;
        a_pParams->GetValue(&szExplosion, "ExplosionFX");
        if (TStringManager::String8Length(szExplosion) != 0) {
            m_oExplosionFX.Initialize(szExplosion);
            m_oFlags.Set(FLAG_HasExplosionFX);
        }
        m_iExplosionSound = FindSound(ADebrisSoundData::ms_pSingleton->GetSound(szExplosion));
    }
    if (m_iExplosionSound == -1) {
        const TCHAR *szSound = TNULL;
        a_pParams->GetValue(&szSound, "ExplosionSoundID");
        if (TStringManager::String8Length(szSound) != 0)
            m_iExplosionSound = FindSound(szSound);
    }
    a_pParams->GetValue(&m_fDestructionDelay, "DestructionDelay");
    a_pParams->GetValue(&m_fRespawnDelay, "RespawnDelay");
    a_pParams->GetValue(&m_fDamageRadius, "DamageRadius");
    a_pParams->GetValue(&m_iDamage, "Damage");
    a_pParams->GetValue(&m_iRecoil, "Recoil");
    if (!m_oFlags.IsSet(FLAG_CodedAnimation)) {
        m_iIdleAnim = CreateManualAnimation("anim_idle");
        m_iInteractAnim = CreateManualAnimation("anim_interact");
        m_iDestroyAnim = CreateManualAnimation("anim_destroy");
        PlayIdleAnimation();
    } else {
        m_pShaker = new AShakerComponent(this);
    }
    if (m_oFlags.IsSet(FLAG_BigBash) && !m_pShaker)
        m_pShaker = new AShakerComponent(this);
    a_pParams->GetValue(&m_fTimeoutTime, "TimeoutTime");
    a_pParams->GetBoolValue(&bValue, "FadeOutOnAnimationEnd");
    m_oFlags.Set(FLAG_FadeOutOnAnimationEnd, bValue);
    a_pParams->GetValue(&m_fFadeOutTime, "FadeOutTime");
    a_pParams->GetValue(&m_fFadeInTime, "FadeInTime");
    a_pParams->GetValue(&m_fSpawnPickupsDelay, "SpawnPickupsDelay");
}

void APropInteractable::PostCreate()
{
    AProp::PostCreate();
    if (m_oFlags.IsSet(FLAG_Pickupable) == TTRUE)
        m_pPickupable = new APickupableComponent(this, m_iDamage, m_iRecoil, m_fDamageRadius);
    m_oStartMatrix = GetTransform();
}

void APropInteractable::PlayIdleAnimation()
{
    if (!AddManualAnimation(m_iIdleAnim, 0.0f, 0.15f, 1.0f, 1.0f)) {
        GetModelComponent()->m_pModelInstance->m_pAnimInterface->SetInvalidPose();
        m_iLastAnimation = -1;
    }
}

void APropInteractable::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_EventDone || (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_EventStarted && !m_bUnlocked)) {
        OnTouch(a_pCaller, a_rcPacket);
        OnAttack(a_pCaller, a_rcPacket);
        OnInteract(a_pCaller, a_rcPacket);
        OnTriggered(a_pCaller, a_rcPacket);
        m_bDone = TTRUE;
    } else if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Reset) {
        m_bUnlocked = TFALSE;
        if (m_oFlags.IsSet(FLAG_DestroyOnTouch) || m_oFlags.IsSet(FLAG_DestroyOnInteract) || m_oFlags.IsSet(FLAG_DestroyOnTriggered) ||
            !m_oFlags.IsSet(FLAG_Indestructible) || m_oFlags.IsSet(FLAG_FadeOutOnAnimationEnd)) {
            SetMatrix(m_oStartMatrix);
            SetPosition(m_oStartMatrix.GetTranslation());
            m_iState = STATE_Idle;
            KillManualAllAnimations();
            PlayIdleAnimation();
            m_iHitPoints = m_iMaxHitPoints;
            GetCollisionObject()->m_iGroups = CollisionMask_Solid;
            SetVisible(TTRUE);
            SetHash(1);
        }
        if (m_oFlags.IsSet(FLAG_AnimateOnTouch) || m_oFlags.IsSet(FLAG_AnimateOnAttack) || m_oFlags.IsSet(FLAG_AnimateOnInteract)) {
            // Back to the start of the animation.
            AddManualAnimation(m_iInteractAnim, 0.0f, 0.15f, 1.0f, 0.0f);
            GetModelComponent()->Tick(0.1f);
            KillManualAllAnimations();
            m_oFlags.Clear(FLAG_HasAnimated);
        }
        m_bDone = TFALSE;
        m_iHitPoints = m_iMaxHitPoints;
        SendReset(this);
    } else if (!m_bDone && HasUnlockEvent()) {
        switch (a_rcPacket.m_iMessage) {
            case AEntityIOPacket::MESSAGE_Touched:
                if (m_oFlags.IsSet(FLAG_DestroyOnTouch) || m_oFlags.IsSet(FLAG_AnimateOnTouch) || m_oFlags.IsSet(FLAG_TriggerOnTouch) ||
                    m_oFlags.IsSet(FLAG_SpawnPickupsOnTouch) || m_oFlags.IsSet(FLAG_DamageOnTouch))
                    DoLevelEvent();
                break;
            case AEntityIOPacket::MESSAGE_PlayerAttack:
            case AEntityIOPacket::MESSAGE_PropAttack:
                if (m_oFlags.IsSet(FLAG_AnimateOnAttack) || m_oFlags.IsSet(FLAG_TriggerOnAttack) || m_oFlags.IsSet(FLAG_SpawnPickupsOnAttack))
                    OnAttack(a_pCaller, a_rcPacket);
                break;
            case AEntityIOPacket::MESSAGE_Use:
                if (m_oFlags.IsSet(FLAG_DestroyOnInteract) || m_oFlags.IsSet(FLAG_AnimateOnInteract) || m_oFlags.IsSet(FLAG_TriggerOnInteract) ||
                    m_oFlags.IsSet(FLAG_SpawnPickupsOnInteract))
                    DoLevelEvent();
                break;
            case AEntityIOPacket::MESSAGE_Trigger:
                if (m_oFlags.IsSet(FLAG_DestroyOnTriggered) || m_oFlags.IsSet(FLAG_AnimateOnTriggered) ||
                    m_oFlags.IsSet(FLAG_SpawnPickupsOnTriggered))
                    DoLevelEvent();
                break;
        }
    } else if (m_oFlags.IsSet(FLAG_Pickupable)) {
        if (m_iState != STATE_FadeIn)
            m_pPickupable->HandleEntityIO(a_pCaller, a_rcPacket);
    } else if (!m_oFlags.IsSet(FLAG_Timeout)) {
        TBOOL bReacted = TFALSE;
        switch (a_rcPacket.m_iMessage) {
            case AEntityIOPacket::MESSAGE_Touched:
                bReacted = OnTouch(a_pCaller, a_rcPacket);
                break;
            case AEntityIOPacket::MESSAGE_PlayerAttack:
            case AEntityIOPacket::MESSAGE_PropAttack:
                bReacted = OnAttack(a_pCaller, a_rcPacket);
                break;
            case AEntityIOPacket::MESSAGE_Use:
                bReacted = OnInteract(a_pCaller, a_rcPacket);
                break;
            case AEntityIOPacket::MESSAGE_Trigger:
                bReacted = OnTriggered(a_pCaller, a_rcPacket);
                break;
        }
        if (bReacted && m_fTimeoutTime > 0.0f && !m_oFlags.IsSet(FLAG_Timeout)) {
            m_fTimeout = m_fTimeoutTime;
            m_oFlags.Set(FLAG_Timeout);
        }
    }
}

// The data of a touch: the name of the surface.
struct TouchData {
    TUINT8 m_aUnk00[0x20];
    const TCHAR *m_szSurface; // 0x20
};

TBOOL APropInteractable::OnTouch(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    TBOOL bReacted = TFALSE;
    if (m_oFlags.IsSet(FLAG_DestroyOnTouch)) {
        StartDestruction(a_pCaller);
        bReacted = TTRUE;
    }
    if (m_oFlags.IsSet(FLAG_AnimateOnTouch)) {
        PlayAnimation(m_iInteractAnim);
        bReacted = TTRUE;
    }
    if (m_oFlags.IsSet(FLAG_TriggerOnTouch)) {
        TriggerLinks();
        bReacted = TTRUE;
    }
    if (m_oFlags.IsSet(FLAG_SpawnPickupsOnTouch)) {
        StartSpawningPickups(a_pCaller);
        bReacted = TTRUE;
    }
    if (m_oFlags.IsSet(FLAG_DamageOnTouch)) {
        DamageEntity(a_pCaller);
        bReacted = TTRUE;
    }
    if (a_rcPacket.m_iMessage != AEntityIOPacket::MESSAGE_EventStarted && a_rcPacket.m_iMessage != AEntityIOPacket::MESSAGE_EventDone &&
        TStringManager::String8CompareNoCase(((TouchData *)a_rcPacket.m_pData)->m_szSurface, "mat", -1) == 0) {
        m_pMat->AddEntity(a_pCaller);
        bReacted = TTRUE;
    }
    return bReacted;
}

TBOOL APropInteractable::IsHitBy(const AEntityIOPacket &a_rcPacket)
{
    const AAttackMessage *pMessage = (const AAttackMessage *)a_rcPacket.m_pData;
    if (!pMessage)
        return TTRUE;
    if (m_oFlags.IsSet(FLAG_BigBash))
        return pMessage->m_iDamageBoost == 1;
    if (m_oFlags.IsSet(FLAG_JumpSlam))
        return pMessage->m_eType == AAttackMessage::ATTACK_Pound;
    return TTRUE;
}

TBOOL APropInteractable::OnAttack(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    TBOOL bReacted = TFALSE;
    if (m_iState == STATE_FadeIn)
        return TFALSE;
    // Only what the camera sees can be hit.
    if (GetHalfSize().MagnitudeSq() > 0.0f) {
        TFLOAT fRadius = GetHalfSize().Magnitude();
        if (!ACameraManager::ms_pSingleton->GetCurrentCamera()->IsInViewCone(GetBasePosition(), fRadius, 100.0f))
            return TFALSE;
    }
    const AAttackMessage *pMessage = (const AAttackMessage *)a_rcPacket.m_pData;
    TINT iDamage = 100;
    if (pMessage)
        iDamage = pMessage->m_iDamage;
    TBOOL bAnimated = TFALSE;
    if (m_oFlags.IsSet(FLAG_AnimateOnAttack)) {
        bAnimated = TTRUE;
        PlayRumble(a_pCaller, 2);
        if (IsHitBy(a_rcPacket)) {
            if (pMessage)
                PlayFX(GetBasePosition(), TFALSE);
            if (m_oFlags.IsSet(FLAG_CodedAnimation)) {
                m_pShaker->HandleEntityIO(a_pCaller, a_rcPacket);
                m_iState = STATE_Animating;
            } else {
                PlayAnimation(m_iInteractAnim);
                DoLevelEvent();
            }
        } else if (!m_oFlags.IsSet(FLAG_HasAnimated)) {
            m_pShaker->HandleEntityIO(a_pCaller, a_rcPacket);
            m_iState = STATE_Animating;
            m_oFlags.Set(FLAG_Shaking);
        }
        bReacted = TTRUE;
    }
    if (m_oFlags.IsSet(FLAG_TriggerOnAttack) && IsHitBy(a_rcPacket)) {
        TriggerLinks();
        bReacted = TTRUE;
    }
    if (m_oFlags.IsSet(FLAG_SpawnPickupsOnAttack)) {
        StartSpawningPickups(a_pCaller);
        bReacted = TTRUE;
    }
    if (!m_oFlags.IsSet(FLAG_Indestructible)) {
        if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_EventStarted || a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_EventDone) {
            m_iHitPoints = 0;
            StartDestruction(a_pCaller);
        } else if (IsHitBy(a_rcPacket)) {
            if (m_oFlags.IsSet(FLAG_SpawnPickupsOnAttack) && (m_iPickupType == 14 || m_iPickupType == 15))
                m_iHitPoints -= 2;
            else
                m_iHitPoints -= iDamage;
            if (m_iHitPoints <= 0) {
                DoLevelEvent();
                StartDestruction(a_pCaller);
            } else if (!bAnimated) {
                PlayRumble(a_pCaller, 4);
            }
        }
        bReacted = TTRUE;
    }
    return bReacted;
}

TBOOL APropInteractable::OnInteract(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    TBOOL bReacted = TFALSE;
    if (m_iState != STATE_FadeIn) {
        if (m_oFlags.IsSet(FLAG_DestroyOnInteract)) {
            StartDestruction(a_pCaller);
            bReacted = TTRUE;
        }
        if (m_oFlags.IsSet(FLAG_AnimateOnInteract)) {
            PlayAnimation(m_iInteractAnim);
            bReacted = TTRUE;
        }
        if (m_oFlags.IsSet(FLAG_TriggerOnInteract)) {
            TriggerLinks();
            bReacted = TTRUE;
        }
        if (m_oFlags.IsSet(FLAG_SpawnPickupsOnInteract)) {
            StartSpawningPickups(a_pCaller);
            bReacted = TTRUE;
        }
    }
    return bReacted;
}

TBOOL APropInteractable::OnTriggered(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    TBOOL bReacted = TFALSE;
    if (m_oFlags.IsSet(FLAG_DestroyOnTriggered)) {
        StartDestruction(a_pCaller);
        bReacted = TTRUE;
    }
    if (m_oFlags.IsSet(FLAG_AnimateOnTriggered)) {
        PlayAnimation(m_iInteractAnim);
        bReacted = TTRUE;
    }
    if (m_oFlags.IsSet(FLAG_SpawnPickupsOnTriggered)) {
        StartSpawningPickups(a_pCaller);
        bReacted = TTRUE;
    }
    return bReacted;
}

void APropInteractable::StartDestruction(ABaseEntity *a_pCaller)
{
    if (m_iState != STATE_WaitForDestruction && m_iState != STATE_Destroying) {
        m_iState = STATE_WaitForDestruction;
        m_pCaller = a_pCaller;
        m_fTimer = m_fDestructionDelay;
    }
    if (m_oFlags.IsSet(FLAG_BigBash) == TTRUE)
        AVibrationManager::ms_pSingleton->PlayForPlayers(5);
    else
        AVibrationManager::ms_pSingleton->PlayForPlayers(7);
}

void APropInteractable::OnDestroyed()
{
    if (m_oFlags.IsSet(FLAG_TriggerOnDestroy))
        TriggerLinks();
    if (m_oFlags.IsSet(FLAG_SpawnPickupsOnDestroy))
        SpawnPickups(m_pCaller);
    if (m_oFlags.IsSet(FLAG_RespawnOnDestroy)) {
        m_iState = STATE_WaitForRespawn;
        m_fTimer = m_fRespawnDelay;
        m_pFlags->m_uFlags |= AEntityFlags::FLAG_AlwaysUpdate;
    } else {
        m_iState = STATE_Idle;
    }
    if (m_fDamageRadius > 0.0f) {
        // A thrown one has already hurt what was near.
        if (!m_oFlags.IsSet(FLAG_Pickupable) || m_pPickupable->m_iState != APickupableComponent::STATE_Dropped)
            DamageNearbyEntities();
    }
    SetVisible(TFALSE);
    SetHash(0);
    TVector4 vPosition = GetPosition();
    vPosition.y -= GetHalfSize().y;
    PlayFX(vPosition, TTRUE);
    if (m_pPickupable)
        m_pPickupable->ResetComponent();
}

void APropInteractable::DamageEntity(ABaseEntity *a_pEntity)
{
    TVector4 vDirection = a_pEntity->GetPosition() - GetPosition();
    vDirection.Normalise();
    AAttackMessage oMessage(AAttackMessage::ATTACK_Other, GetPosition(), m_iDamage, m_iRecoil, vDirection, 0);
    AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_PropAttack, &oMessage);
    a_pEntity->HandleEntityIO(this, oPacket);
}

void APropInteractable::DamageNearbyEntities()
{
    APropExplosionFilter oFilter(this);
    TUINT32 uiCount;
    AEntityHashResult *pResults =
        AEntityHash::ms_pSingleton->Query(GetPosition(), m_fDamageRadius, &uiCount, &oFilter, TTRUE, 500, 0, TTRUE);
    for (TUINT32 i = 0; i < uiCount; i++)
        DamageEntity(pResults[i].m_pEntity);
}

void APropInteractable::OnLODChanging(TINT a_iLOD)
{
    if ((a_iLOD & 0x200) && m_iState == STATE_PickedUp && m_oFlags.IsSet(FLAG_Pickupable))
        OnDestroyed();
    AProp::OnLODChanging(a_iLOD);
}

void APropInteractable::Tick(TFLOAT a_fDeltaTime)
{
    AProp::Tick(a_fDeltaTime);
    switch (m_iState) {
        case STATE_PickedUp:
            if (m_oFlags.IsSet(FLAG_Pickupable) && m_pPickupable->m_iState == APickupableComponent::STATE_Dropped)
                OnDestroyed();
            break;
        case STATE_Animating:
            if (m_oFlags.IsSet(FLAG_CodedAnimation) || m_oFlags.IsSet(FLAG_Shaking)) {
                m_pShaker->Tick(a_fDeltaTime);
                if (m_pShaker->HasFinished()) {
                    m_iState = STATE_Idle;
                    m_oFlags.Clear(FLAG_Shaking);
                    m_pShaker->Stop();
                }
            } else if (IsManualAnimationFinished(m_iLastAnimation)) {
                if (!m_oFlags.IsSet(FLAG_AnimateOnce)) {
                    PlayIdleAnimation();
                    m_iState = STATE_Idle;
                } else if (m_oFlags.IsSet(FLAG_FadeOutOnAnimationEnd)) {
                    m_iState = STATE_FadeOut;
                    m_fTimer = m_fFadeOutTime;
                } else {
                    m_iState = STATE_Idle;
                }
                if (m_oFlags.IsSet(FLAG_CameraShakeOnAnimationEnd))
                    ACameraManager::ms_pSingleton->GetCurrentCamera()->AddShake(2, 0.1f, 0.4f);
            }
            break;
        case STATE_WaitForDestruction:
            m_fTimer -= a_fDeltaTime;
            if (m_fTimer < 0.0f) {
                m_iState = STATE_Destroying;
                if (m_oFlags.IsSet(FLAG_CodedAnimation)) {
                    AAttackMessage oMessage(AAttackMessage::ATTACK_Other, TVector4::VEC_ZERO, 0, 0, TVector4::VEC_POSX, 0);
                    AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_Trigger, &oMessage);
                    m_pShaker->HandleEntityIO(m_pCaller, oPacket);
                } else {
                    AddManualAnimation(m_iDestroyAnim, 0.0f, 0.15f, 1.0f, 1.0f);
                }
            }
            break;
        case STATE_Destroying:
            if (m_oFlags.IsSet(FLAG_CodedAnimation)) {
                m_pShaker->Tick(a_fDeltaTime);
                if (m_pShaker->HasFinished()) {
                    OnDestroyed();
                    m_pShaker->Stop();
                }
            } else if (m_iDestroyAnim == -1 || IsManualAnimationFinished(m_iDestroyAnim)) {
                OnDestroyed();
            }
            break;
        case STATE_WaitForRespawn:
        case STATE_FadeIn:
            UpdateRespawn(a_fDeltaTime);
            break;
        case STATE_Idle:
            if (IsManualAnimationFinished(m_iDestroyAnim))
                KillManualAllAnimations();
            if (m_oFlags.IsSet(FLAG_Pickupable) && m_pPickupable->IsInUse())
                m_iState = STATE_PickedUp;
            break;
        case STATE_FadeOut: {
            m_fTimer -= a_fDeltaTime;
            TFLOAT fOpacity = m_fTimer / m_fFadeOutTime;
            TMath::Clip(fOpacity, 0.0f, 1.0f);
            GetModelComponent()->m_pModelInstance->m_pSceneObject->SetOpacity(fOpacity);
            if (m_fTimer < 0.0f) {
                GetModelComponent()->m_pModelInstance->m_pSceneObject->SetOpacity(0.0f);
                SetVisible(TFALSE);
                SetHash(0);
                m_iState = STATE_Idle;
            }
            break;
        }
    }
    if (m_bSpawnPickups) {
        m_fSpawnPickupsTime += a_fDeltaTime;
        if (m_fSpawnPickupsTime > m_fSpawnPickupsDelay) {
            SpawnPickups(m_pCaller);
            m_bSpawnPickups = TFALSE;
        }
    }
    if (m_oFlags.IsSet(FLAG_Timeout)) {
        m_fTimeout -= a_fDeltaTime;
        if (m_fTimeout < 0.0f)
            m_oFlags.Clear(FLAG_Timeout);
    }
    if (m_oFlags.IsSet(FLAG_Pickupable))
        m_pPickupable->Tick(a_fDeltaTime);
    m_pMat->Tick(a_fDeltaTime);
    m_oExplosionFX.Update(a_fDeltaTime);
    m_oImpactFX.Update(a_fDeltaTime);
    if (m_pShadow && IsFlagged(AEntityFlags::FLAG_Visible) && !m_oImpactFX.IsFinished())
        m_pShadow->Update(GetPosition(), GetCollisionObject(), IsFlagged(AEntityFlags::FLAG_Moved));
    ShowIcon(m_oFlags.IsSet(FLAG_Pickupable) && m_iState == STATE_Idle && (GetFlags() & AEntityFlags::LOD_Mask) == AEntityFlags::LOD_High && IsFlagged(AEntityFlags::FLAG_Visible));
}

void APropInteractable::SetVisible(TBOOL a_bVisible)
{
    AProp::SetVisible(a_bVisible);
    if (m_pShadow)
        m_pShadow->SetVisible(a_bVisible);
}

TBOOL APropInteractable::CanRespawnAt(const TVector4 &a_rcPosition)
{
    TVector4 vCenter = a_rcPosition;
    vCenter.y -= GetCollisionObject()->m_vHalfSize.y;
    return !ACollisionManager2::GetSingleton()->CollideAABB(vCenter, GetCollisionObject()->GetHalfSize(), GetCollisionObject(), TNULL, 2, -0xB1, 0x27);
}

void APropInteractable::UpdateRespawn(TFLOAT a_fDeltaTime)
{
    if (m_iState == STATE_WaitForRespawn) {
        m_fTimer -= a_fDeltaTime;
        if (m_fTimer < 0.0f) {
            SetMatrix(m_oStartMatrix);
            SetPosition(m_oStartMatrix.GetTranslation());
            if (CanRespawnAt(m_oStartMatrix.GetTranslation())) {
                SetVisible(TTRUE);
                SetHash(1);
                GetModelComponent()->m_pModelInstance->m_pSceneObject->SetOpacity(0.0f);
                m_iState = STATE_FadeIn;
                m_fTimer = m_fFadeInTime;
                m_pFlags->m_uFlags &= ~AEntityFlags::FLAG_AlwaysUpdate;
                GetCollisionObject()->m_iGroups = CollisionMask_Solid;
            }
        }
    } else if (m_iState == STATE_FadeIn) {
        m_fTimer -= a_fDeltaTime;
        TFLOAT fOpacity = 1.0f - m_fTimer / m_fFadeOutTime;
        TMath::Clip(fOpacity, 0.0f, 1.0f);
        GetModelComponent()->m_pModelInstance->m_pSceneObject->SetOpacity(fOpacity);
        if (m_fTimer < 0.0f) {
            GetModelComponent()->m_pModelInstance->m_pSceneObject->SetOpacity(1.0f);
            m_iState = STATE_Idle;
            PlayIdleAnimation();
            m_iHitPoints = m_iMaxHitPoints;
        }
    }
}

void APropInteractable::PlayAnimation(TINT a_iAnim)
{
    if (a_iAnim == -1)
        return;
    if (m_oFlags.IsSet(FLAG_AnimateOnce) && m_oFlags.IsSet(FLAG_HasAnimated))
        return;
    if (!GetPlayingManualAnimation()) {
        AddManualAnimation(a_iAnim, 0.0f, 0.15f, 1.0f, 1.0f);
        m_iState = STATE_Animating;
        m_oFlags.Set(FLAG_HasAnimated);
    }
}

void APropInteractable::TriggerLinks()
{
    if (m_oFlags.IsSet(FLAG_TriggerOnce) && m_oFlags.IsSet(FLAG_HasTriggered))
        return;
    TriggerAllTargets(this);
    m_oFlags.Set(FLAG_HasTriggered);
}

// The data of its type.
struct APropInteractableData {
    TUINT8 m_aUnk00[0x4];
    TFLOAT m_fDropSpeed;  // 0x4: of the pickups
    TFLOAT m_fDropHeight; // 0x8
};

void APropInteractable::SpawnPickups(ABaseEntity *a_pCaller)
{
    if (m_oFlags.IsSet(FLAG_SpawnPickupsOnce) && m_oFlags.IsSet(FLAG_HasSpawnedPickups))
        return;
    if (m_iPickupCount <= 0 || m_iPickupType == 23 || !a_pCaller)
        return;
    // Only for a player who is played by a human.
    if ((a_pCaller->GetFlags() & AEntityFlags::FLAG_Player) && !((ACharEntity *)a_pCaller)->m_bHuman)
        return;
    TVector4 vDirection = a_pCaller->GetPosition() - GetPosition();
    vDirection.NormaliseXZ();
    TFLOAT fSpeed = ((APropInteractableData *)GetTypeData())->m_fDropSpeed;
    TFLOAT fHeight = ((APropInteractableData *)GetTypeData())->m_fDropHeight;
    for (TINT i = 0; i < m_iPickupCount; i++) {
        TVector4 vVelocity = vDirection;
        vVelocity.RotateY(DegToRad(ARandom::GetSingleton()->m_oRandom.GetInt(90) - 45));
        vVelocity = RandomVelocityAlong(vVelocity, fSpeed, fHeight, 2, 4);
        APickup *pPickup = APickupData::ms_pSingleton->GetPickup(m_iPickupType);
        if (pPickup) {
            pPickup->SetPosition(GetPosition());
            pPickup->SetMatrix(GetTransform());
            pPickup->Drop(this, vVelocity);
            if (pPickup->IsA(&APickupSolid::ms_oClass))
                ((APickupSolid *)pPickup)->StartDying();
            m_oFlags.Set(FLAG_HasSpawnedPickups);
        }
    }
}

void APropInteractable::PlayFX(TVector4 a_vPosition, TBOOL a_bExplosion)
{
    TMatrix44 oMatrix = GetTransform();
    oMatrix.SetTranslation(a_vPosition);
    if (a_bExplosion) {
        if (m_oFlags.IsSet(FLAG_HasExplosionFX) && m_oExplosionFX.IsFinished()) {
            m_oExplosionFX.TriggerEffect(oMatrix);
            PlaySoundAtPosition(m_iExplosionSound, GetPosition(), -1, -1.0f);
        }
    } else if (m_oFlags.IsSet(FLAG_HasImpactFX) && m_oImpactFX.IsFinished()) {
        m_oImpactFX.TriggerEffect(oMatrix);
        PlaySoundAtPosition(m_iImpactSound, GetPosition(), -1, -1.0f);
    }
}

TFLOAT APropInteractable::GetInteractionRadius()
{
    if (m_oFlags.IsSet(FLAG_Pickupable))
        return m_fEntityRadius + 0.3f;
    return 2.5f;
}

TBOOL APropInteractable::CanBeAttacked()
{
    if (m_oFlags.IsSet(FLAG_AnimateOnAttack) &&
        (m_oFlags.IsSet(FLAG_CodedAnimation) || !m_oFlags.IsSet(FLAG_AnimateOnce) || !m_oFlags.IsSet(FLAG_HasAnimated)))
        return TTRUE;
    if (m_oFlags.IsSet(FLAG_SpawnPickupsOnAttack) && (!m_oFlags.IsSet(FLAG_SpawnPickupsOnce) || !m_oFlags.IsSet(FLAG_HasSpawnedPickups)))
        return TTRUE;
    if (m_oFlags.IsSet(FLAG_TriggerOnAttack) && (!m_oFlags.IsSet(FLAG_TriggerOnce) || !m_oFlags.IsSet(FLAG_HasTriggered)))
        return TTRUE;
    if (m_iMaxHitPoints > -1 && m_iHitPoints > 0)
        return TTRUE;
    return TFALSE;
}

void APropInteractable::PlayRumble(ABaseEntity *a_pPlayer, TINT a_iEffect)
{
    if (!a_pPlayer || !(a_pPlayer->GetFlags() & AEntityFlags::FLAG_Player))
        return;
    APlayer *pEntry = ((APlayerEntity *)a_pPlayer)->m_pEntry;
    if (!pEntry)
        return;
    AInputDeviceHandle oController = pEntry->GetController();
    if (oController.IsValid() == TTRUE)
        AVibrationManager::ms_pSingleton->Play(oController.GetIndex(), a_iEffect, -1, 0, 0);
}

TBOOL APropInteractable::DoLevelEvent()
{
    m_bUnlocked = TTRUE;
    return AProp::DoLevelEvent();
}

void APropInteractable::StartSpawningPickups(ABaseEntity *a_pCaller)
{
    if (m_iInteractAnim == -1) {
        SpawnPickups(a_pCaller);
    } else {
        m_bSpawnPickups = TTRUE;
        m_fSpawnPickupsTime = 0.0f;
        m_pCaller = a_pCaller;
    }
}

void APropInteractable::ShowIcon(TBOOL a_bShow)
{
    if (a_bShow) {
        if (!m_pIcon) {
            m_pIcon = AUsePromptManager::ms_pSingleton->AddPicture(0);
            m_pIcon->m_pOwner = this;
        }
    } else if (m_pIcon) {
        AUsePromptManager::ms_pSingleton->RemovePicture(m_pIcon);
        m_pIcon = TNULL;
    }
}

template void T2DynamicVector<const TClass *>::Clear();
template TBOOL T2DynamicVector<const TClass *>::IsEmpty() const;
template TINT T2DynamicVector<const TClass *>::Size() const;

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT APropInteractable_Stripped() { return -1.0f; }
