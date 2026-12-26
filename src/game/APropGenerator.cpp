// Unit 0x7F136790-0x7F137578: APropGenerator, a machine that fires enemies into the level.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AEntityIOPacket.h"
#include "game/AProjectileGenOoze.h"
#include "game/AProjectileManager.h"
#include "game/APropGenerator.h"
#include "game/AShakerComponent.h"
#include "game/SoundFunctions.h"
#include "game/ADebrisSoundData.h"
#include "game/AEntityParams.h"
#include "game/ACollisionObject.h"
#include "game/AGameEventManager.h"
#include "game/APickupManager.h"
#include "game/AAttackMessage.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"


TClass *APropGenerator::GetClass() const { return &ms_oClass; }
TObject *APropGenerator::CreateTObject() { return (TObject *)new APropGenerator(); }
TObject *APropGenerator::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropGenerator(); }
void APropGenerator::InitialiseClass() {}
void APropGenerator::DeinitialiseClass() {}
TClass APropGenerator::ms_oClass("APropGenerator", &AProp::ms_oClass, APropGenerator::CreateTObject, APropGenerator::CreateTObjectInPlace,
                       APropGenerator::InitialiseClass, APropGenerator::DeinitialiseClass, 0x10000,
                       sizeof(APropGenerator), 16);

APropGenerator::APropGenerator()
    : m_bInvulnerable(TFALSE), m_bRespawn(TTRUE), m_eState(STATE_Idle), m_iSpawnAnim(-1), m_iIdleAnim(-1), m_iFireAnim(-1),
      m_iDestroyAnim(-1), m_iHitAnim(-1), m_iMaxHitPoints(0), m_iHitPoints(0), m_fRespawnDelay(1.0f), m_fRespawnTimer(0.0f),
      m_fMissileVelocity(5.0f), m_fMissileMass(1.0f), m_pTrigger(TNULL), m_iDemolitionIndex(-2), m_szLevelCompleteDependency(TNULL),
      m_szLevelEndDependency(TNULL)
{
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Boss;
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_AlwaysUpdate;
    m_pShaker = new AShakerComponent(this);
}

APropGenerator::~APropGenerator() { delete m_pShaker; }

void APropGenerator::ProcessParams(AEntityParams *a_pProperties)
{
    AProp::ProcessParams(a_pProperties);
    m_iSpawnAnim = CreateManualAnimation("anim_spawn");
    m_iIdleAnim = CreateManualAnimation("anim_idle");
    m_iFireAnim = CreateManualAnimation("anim_fire");
    m_iDestroyAnim = CreateManualAnimation("anim_destroy");
    m_iHitAnim = CreateManualAnimation("anim_hit");
    a_pProperties->GetValue(&m_iMaxHitPoints, "HitPoints");
    m_iHitPoints = m_iMaxHitPoints;
    const TCHAR *szName = TNULL;
    if (m_iMaxHitPoints == -1) {
        m_bInvulnerable = TTRUE;
    } else {
        a_pProperties->GetValue(&szName, "ExplosionFX");
        if (TStringManager::String8Length(szName) != 0)
            m_oExplosionFX.Initialize(szName);
        m_iExplosionSound = FindSound(ADebrisSoundData::ms_pSingleton->GetSound(szName));
    }
    a_pProperties->GetValue(&szName, "ImpactFX");
    if (TStringManager::String8Length(szName) != 0)
        m_oImpactFX.Initialize(szName);
    m_iImpactSound = FindSound(ADebrisSoundData::ms_pSingleton->GetSound(szName));
    a_pProperties->GetValue(&m_fRespawnDelay, "DelayRespawn");
    if (m_fRespawnDelay < 0.0f)
        m_bRespawn = TFALSE;
    a_pProperties->GetValue(&m_fMissileVelocity, "MissileVelocity");
    a_pProperties->GetValue(&m_fMissileMass, "MissileMass");
    a_pProperties->GetValue(&m_szLevelCompleteDependency, "LevelCompleteDependency");
    a_pProperties->GetValue(&m_szLevelEndDependency, "LevelEndDependency");
}

void APropGenerator::PostCreate()
{
    AProp::PostCreate();
    AProjectileManager::GetSingleton()->InitPool(PROJECTILETYPE_GenOoze, 5);
    AGameEventManager *pGame = AGameEventManager::ms_pSingleton;
    if ((TStringManager::String8Compare(m_szLevelEndDependency, "", -1) != 0 &&
         (pGame->HasLevelFlags(m_szLevelEndDependency, 4) == TTRUE || !pGame->HasLevelFlags(m_szLevelCompleteDependency, 4))) == TTRUE) {
        // Not in this level's state: it is switched off.
        GetCollisionObject()->m_iGroups = 0;
        SetVisible(TFALSE);
        SetHash(0);
        m_pFlags->m_uFlags |= AEntityFlags::FLAG_Asleep;
    }
}

void APropGenerator::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_PlayerAttack) {
        if (GetState() == STATE_Idle || GetState() == STATE_Firing) {
            if (!m_bInvulnerable) {
                m_iHitPoints -= ((AAttackMessage *)a_rcPacket.m_pData)->m_iDamage;
                if (m_oImpactFX.IsFinished()) {
                    m_oImpactFX.TriggerEffect(m_oMatrix);
                    PlaySoundAtPosition(m_iImpactSound, GetPosition(), -1, -1.0f);
                }
                if (m_iHitPoints <= 0)
                    SetState(STATE_Dying);
            }
            if (m_eState != STATE_Dying) {
                if (m_iHitAnim == -1)
                    m_pShaker->HandleEntityIO(a_pCaller, a_rcPacket);
                else
                    AddManualAnimation(m_iHitAnim, 0.0f, 0.15f, 1.0f, 1.0f);
                SetState(STATE_Hit);
            }
        }
    } else if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Reset) {
        m_pFlags->m_uFlags &= ~AEntityFlags::FLAG_Asleep;
        m_iHitPoints = m_iMaxHitPoints;
        SetState(STATE_Idle);
        SetVisible(TTRUE);
        SetHash(1);
    }
}

void APropGenerator::Fire(const TVector4 &a_rcTarget)
{
    SetState(STATE_Firing);
    TVector4 vPosition = GetPosition();
    TVector4 vDirection = a_rcTarget - vPosition;
    vDirection.Normalise();
    // As fast as it needs to come down on the target.
    TFLOAT fTime = TVector4::DistanceXZ(vPosition, a_rcTarget) / m_fMissileVelocity;
    TFLOAT fGravity = m_fMissileMass * 9.8f;
    TFLOAT fDrop = 0.5f * fGravity * fTime * fTime;
    TVector4 vVelocity = vDirection;
    vVelocity.Multiply(m_fMissileVelocity);
    vVelocity.y = -(vPosition.y - a_rcTarget.y + fDrop) / fTime;
    AProjectileGenOoze *pOoze = (AProjectileGenOoze *)AProjectileManager::GetSingleton()->CreateProjectile(PROJECTILETYPE_GenOoze);
    if (pOoze) {
        pOoze->m_vPosition = vPosition;
        pOoze->SetVelocity(vVelocity);
        pOoze->SetAcceleration(TVector4(0.0f, fGravity, 0.0f, 1.0f));
        pOoze->m_iAttackType = AAttackMessage::ATTACK_Other;
        pOoze->m_iDamage = 0;
        pOoze->m_iRecoil = 0;
        pOoze->Activate(this);
        pOoze->m_uiProjectileFlags |= 3;
        pOoze->SetTarget(a_rcTarget);
    }
}

void APropGenerator::Tick(TFLOAT a_fDeltaTime)
{
    AProp::Tick(a_fDeltaTime);
    switch (m_eState) {
    case STATE_Dying:
        if (IsManualAnimationFinished(m_iDestroyAnim)) {
            SetVisible(TFALSE);
            SetHash(0);
            m_pShaker->Stop();
            if (m_oExplosionFX.IsFinished()) {
                m_oExplosionFX.TriggerEffect(m_oMatrix);
                PlaySoundAtPosition(m_iExplosionSound, GetPosition(), -1, -1.0f);
            }
            TriggerAllTargets(this);
            if (m_iDemolitionIndex >= 0)
                APickupManager::ms_pSingleton->AddDemolition(m_iDemolitionIndex);
            if (m_bRespawn) {
                SetState(STATE_Dead);
                m_fRespawnTimer = m_fRespawnDelay;
            } else {
                m_pFlags->m_uFlags |= AEntityFlags::FLAG_Asleep;
            }
        }
        break;
    case STATE_Dead:
        m_fRespawnTimer -= a_fDeltaTime;
        if (m_fRespawnTimer < 0.0f) {
            SetVisible(TTRUE);
            SetHash(1);
            m_iHitPoints = m_iMaxHitPoints;
            SetState(STATE_Spawning);
        }
        break;
    case STATE_Spawning:
        if (IsManualAnimationFinished(m_iSpawnAnim))
            SetState(STATE_Idle);
        break;
    case STATE_Firing:
        if (IsManualAnimationFinished(m_iFireAnim))
            SetState(STATE_Idle);
        break;
    case STATE_Hit:
        if (m_iHitAnim == -1) {
            m_pShaker->Tick(a_fDeltaTime);
            if (m_pShaker->HasFinished()) {
                SetState(STATE_Idle);
                m_pShaker->Stop();
            }
        } else if (IsManualAnimationFinished(m_iHitAnim)) {
            SetState(STATE_Idle);
        }
        break;
    }
    m_oExplosionFX.Update(a_fDeltaTime);
    m_oImpactFX.Update(a_fDeltaTime);
}

void APropGenerator::SetState(TINT a_eState)
{
    switch (a_eState) {
    case STATE_Spawning:
        AddManualAnimation(m_iSpawnAnim, 0.0f, 0.15f, 1.0f, 1.0f);
        break;
    case STATE_Idle:
        AddManualAnimation(m_iIdleAnim, 0.0f, 0.15f, 1.0f, 1.0f);
        break;
    case STATE_Firing:
        AddManualAnimation(m_iFireAnim, 0.0f, 0.15f, 1.0f, 1.0f);
        break;
    case STATE_Dying:
        AddManualAnimation(m_iDestroyAnim, 0.0f, 0.15f, 1.0f, 1.0f);
        break;
    }
    m_eState = a_eState;
}

TFLOAT APropGenerator::UnkStripped() { return -1.0f; }

inline TINT APropGenerator::GetTargettingPriority() { return PRIORITY_Normal; }
inline TINT APropGenerator::IsTargetable() { return m_eState == STATE_Idle; }
inline TBOOL APropGenerator::IsIdle() { return m_eState == STATE_Idle; }
