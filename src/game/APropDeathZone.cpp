// Unit 0x7F11F360-0x7F120160: APropDeathZone, a place that takes the players out for a while when they touch it.
#include <new>
#include "toshi/TMemory.h"
#include "toshi/TObject.h"
#include "game/ACamera.h"
#include "game/AEntityIOPacket.h"
#include "game/AInvisibleEntity.h"
#include "game/APlayerEntity.h"
#include "game/AEntityParams.h"
#include "game/ACollisionObject.h"
#include "game/AGameEventManager.h"
#include "game/AGndMotorComponent.h"
#include "game/ACameraManager.h"
#include "game/AWaypointData.h"
#include "game/APropDeathZone.h"
#include "game/APlayerManager.h"
#include "toshi/T2DList.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"


inline TBOOL APropDeathZone::IsZoneFlag(TUINT a_uiFlag) const { return (m_uiZoneFlags & a_uiFlag) != 0; }
inline void APropDeathZone::SetActive(TBOOL a_bActive)
{
    if (a_bActive)
        m_uiZoneFlags |= FLAG_Active;
    else
        m_uiZoneFlags &= ~FLAG_Active;
}

TClass *APropDeathZone::GetClass() const { return &ms_oClass; }
TObject *APropDeathZone::CreateTObject() { return (TObject *)new APropDeathZone(); }
TObject *APropDeathZone::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropDeathZone(); }
void APropDeathZone::InitialiseClass() {}
void APropDeathZone::DeinitialiseClass() {}
TClass APropDeathZone::ms_oClass("APropDeathZone", &AInvisibleEntity::ms_oClass, APropDeathZone::CreateTObject, APropDeathZone::CreateTObjectInPlace,
                       APropDeathZone::InitialiseClass, APropDeathZone::DeinitialiseClass, 0x10000,
                       sizeof(APropDeathZone), 16);

T2DList<APropDeathZone::Victim> APropDeathZone::ms_oFreeVictims;

APropDeathZone::APropDeathZone()
    : m_vRespawnPoint(TVector4::VEC_ZERO), m_uiZoneFlags(FLAG_Active), m_szLevelCompleteDependency(TNULL), m_szLevelEndDependency(TNULL)
{
}

APropDeathZone::~APropDeathZone() { FreeVictims(); }

void APropDeathZone::ProcessParams(AEntityParams *a_pProperties)
{
    AInvisibleEntity::ProcessParams(a_pProperties);
    if (a_pProperties->m_iPairCount > 0) {
        AWaypointDataPath oPath = g_pWaypointData->GetPath(a_pProperties->m_pPairs[0].m_iPath);
        m_vRespawnPoint = oPath.GetPoint(0).m_pNode->m_vPosition;
        m_uiZoneFlags |= FLAG_HasRespawnPoint;
    }
    TBOOL bActive = TTRUE;
    a_pProperties->GetBoolValue(&bActive, "Active");
    SetActive(bActive);
    a_pProperties->GetValue(&m_szLevelCompleteDependency, "LevelCompleteDependency");
    a_pProperties->GetValue(&m_szLevelEndDependency, "LevelEndDependency");
}

void APropDeathZone::PostCreate()
{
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

void APropDeathZone::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Touched) {
        if (!IsZoneFlag(FLAG_Active))
            return;
        if (!(a_pCaller->GetFlags() & AEntityFlags::FLAG_Player)) {
            a_pCaller->HandleEntityIO(this, AEntityIOPacket::ms_oKill);
            return;
        }
        APlayerEntity *pPlayer = (APlayerEntity *)a_pCaller;
        if (pPlayer->m_bInDeathZone == 1)
            return;
        pPlayer->HandleEntityIO(this, AEntityIOPacket::ms_oKill);
        if (IsZoneFlag(FLAG_HasRespawnPoint))
            pPlayer->m_vRespawnPoint = m_vRespawnPoint;
        T2DList<Victim>::Iterator it = m_oVictims.Begin();
        T2DList<Victim>::Iterator itEnd = m_oVictims.End();
        for (; it != itEnd; ++it) {
            if (pPlayer->m_iEntityID == it->m_pPlayer->m_iEntityID) {
                if (it->m_eState == Victim::STATE_Respawned) {
                    it->m_eState = Victim::STATE_Waiting;
                    it->m_fRespawnTime = ((Data *)GetTypeData())->m_fRespawnTime;
                    it->m_fForgetTime = ((Data *)GetTypeData())->m_fForgetTime;
                    pPlayer->SetInDeathZone(TTRUE);
                }
                return;
            }
        }
        if (ms_oFreeVictims.IsEmpty()) {
            for (TINT i = 0; i < 4; i++)
                ms_oFreeVictims.PushBack(new Victim);
        }
        Victim *pVictim = ms_oFreeVictims.PopBack();
        pVictim->m_eState = Victim::STATE_Waiting;
        pVictim->m_pPlayer = pPlayer;
        pVictim->m_fRespawnTime = ((Data *)GetTypeData())->m_fRespawnTime;
        pVictim->m_fForgetTime = ((Data *)GetTypeData())->m_fForgetTime;
        pPlayer->SetInDeathZone(TTRUE);
        m_oVictims.PushBack(pVictim);
        m_pFlags->m_uFlags |= AEntityFlags::FLAG_AlwaysUpdate;
        m_pFlags->m_uFlags &= ~AEntityFlags::FLAG_Asleep;
    } else if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Trigger) {
        SetActive(!IsZoneFlag(FLAG_Active));
    } else if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Reset) {
        if (!m_oVictims.IsEmpty()) {
            T2DList<Victim>::Iterator it = m_oVictims.Begin();
            while (it != m_oVictims.End()) {
                Victim *pVictim = it;
                ++it;
                pVictim->Remove();
                ms_oFreeVictims.PushBack(pVictim);
            }
        }
    }
}

void APropDeathZone::Tick(TFLOAT a_fDeltaTime)
{
    AInvisibleEntity::Tick(a_fDeltaTime);
    if (!m_oVictims.IsEmpty()) {
        T2DList<Victim>::Iterator it = m_oVictims.Begin();
        while (it != m_oVictims.End()) {
            Victim *pVictim = it;
            ++it;
            if (pVictim->m_eState == Victim::STATE_Waiting)
                UpdateWaiting(pVictim, a_fDeltaTime);
            else if (pVictim->m_eState == Victim::STATE_Respawned)
                UpdateRespawned(pVictim, a_fDeltaTime);
        }
    } else {
        m_pFlags->m_uFlags &= ~AEntityFlags::FLAG_AlwaysUpdate;
        m_pFlags->m_uFlags |= AEntityFlags::FLAG_Asleep;
    }
}

void APropDeathZone::UpdateWaiting(Victim *a_pVictim, TFLOAT a_fDeltaTime)
{
    a_pVictim->m_fRespawnTime -= a_fDeltaTime;
    if (a_pVictim->m_fRespawnTime < 0.0f) {
        a_pVictim->m_pPlayer->GetMotor()->SetVelocity(TVector4::VEC_ZERO);
        a_pVictim->m_pPlayer->SetInDeathZone(TFALSE);
        a_pVictim->m_eState = Victim::STATE_Respawned;
        TVector4 vPosition = a_pVictim->m_pPlayer->m_vRespawnPoint;
        if (a_pVictim->m_pPlayer->m_bHuman) {
            APlayerEntity *pMain = APlayerManager::ms_pSingleton->GetPlayerAt(APlayerManager::ms_pSingleton->m_iMainPlayer)->m_pPlayer;
            if (pMain != a_pVictim->m_pPlayer && !TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->IsPointInsideFrustum(vPosition) &&
                a_pVictim->m_pPlayer->TeleportTo(pMain, 0))
                return;
        }
        TParticleEffectManager *pManager = TParticleSystem::s_pSingleton->GetEffectManager();
        TINT iEffect = pManager->FindEffect("Chr_MagicPoof");
        if (iEffect >= 0) {
            TParticleEffectInstance *pEffect = pManager->StartEffect(pManager->GetEffect(iEffect));
            if (pEffect) {
                TMatrix44 oMatrix = TMatrix44::IDENTITY;
                oMatrix.SetTranslation(vPosition);
                oMatrix.Translate(0.0f, -a_pVictim->m_pPlayer->GetCollisionObject()->GetBounds().y, 0.0f);
                pEffect->SetTransform(oMatrix);
            }
        }
        a_pVictim->m_pPlayer->SetPosition(vPosition);
    }
}

void APropDeathZone::UpdateRespawned(Victim *a_pVictim, TFLOAT a_fDeltaTime)
{
    a_pVictim->m_fForgetTime -= a_fDeltaTime;
    if (a_pVictim->m_fForgetTime < 0.0f) {
        a_pVictim->Remove();
        ms_oFreeVictims.PushBack(a_pVictim);
    }
}

void APropDeathZone::FreeVictims()
{
    while (!m_oVictims.IsEmpty())
        ms_oFreeVictims.PushBack(m_oVictims.PopBack());
}

void APropDeathZone::CreateVictims()
{
    for (TINT i = 0; i < 8; i++)
        ms_oFreeVictims.PushBack(new Victim);
}

void APropDeathZone::DeleteVictims() { ms_oFreeVictims.DeleteAll(); }

TFLOAT APropDeathZone::UnkStripped() { return -1.0f; }
