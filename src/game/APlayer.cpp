// Unit 0x7F0FE0AC-0x7F0FEF50: APlayer, a player
// (include/game/APlayer.h).
#include <new>
#include "game/AConsoleVar.h"
#include "game/APickupData.h"
#include "game/APlayerEntity.h"
#include "game/GUICommon.h"
#include "game/PoolBlocks.h"
#include "game/ALocationIcon.h"
#include "game/APlayerHud.h"
#include "game/ACharacterEffects.h"
#include "game/ABonusGame.h"
#include "game/APlayer.h"
#include "game/AInputManager2.h"
#include "game/APlayerManager.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"

extern const TFLOAT g_fMinSpeed = 0.1f;

// The cheats, by CHEAT.
static AConsoleVar s_aCheats[APlayer::NUM_CHEATS] = {
    AConsoleVar("player_unlimited_health", false),        AConsoleVar("player_unlimited_power", false),
    AConsoleVar("player_enable_damage_boost", false),     AConsoleVar("player_enable_half_power_drain", false),
    AConsoleVar("player_enable_extra_ammo_slot", false),
};

APlayer::APlayer()
    : m_pPlayer(TNULL), m_iCharacter(-1), m_iHealth(0), m_fEnergy(0.0f), m_iNumKills(0), m_oFollowPositions(this), m_pIcon(TNULL), m_iInvulnerable(0),
      m_fSpeedTime(0.0f), m_fSpeedFadeTime(0.0f), m_fSpeedFactor(1.0f), m_fDamageTime(0.0f), m_fDamageFactor(1.0f), m_fInvulnerableTime(0.0f),
      m_fUnlimitedEnergyTime(0.0f), m_iSpecialAction(13), m_iAttackAction(14)
{
    m_bExtraAmmoSlot = s_aCheats[CHEAT_ExtraAmmoSlot].GetInt() ^ 1;
    m_oTrail.m_pOwner = this;
    for (TINT i = 0; i < NUM_CHEATS; i++) {
    }
}

APlayer::~APlayer() {}

void APlayer::Reset()
{
    m_pPlayer = TNULL;
    m_fEnergy = 0.0f;
    m_iNumKills = 0;
    m_iHealth = APlayerEntity::ms_pData->m_iMaxHealth;
    delete m_pIcon;
    m_pIcon = TNULL;
    ResetPickups();
    m_oFollowPositions.Clear();
    m_bExtraAmmoSlot = s_aCheats[CHEAT_ExtraAmmoSlot].GetInt() ^ 1;
}

void APlayer::SetCharacter(APlayerEntity *a_pCharacter)
{
    if (m_pPlayer)
        ACharacterEffects::GetSingleton()->MoveEffects(m_pPlayer, a_pCharacter);
    m_pPlayer = a_pCharacter;
    if (a_pCharacter)
        m_iCharacter = a_pCharacter->GetCharacter();
    if (!m_pIcon) {
        m_pIcon = new (g_apPoolBlocks[0]) ALocationIcon;
        m_pIcon->m_bCanBeSeen = TTRUE;
    }
    m_pIcon->SetOwner(m_pPlayer);
}

void APlayer::Refill()
{
    m_iHealth = APlayerEntity::ms_pData->m_iMaxHealth;
    m_fEnergy = GetMaxEnergy();
}

void APlayer::RefillEnergy() { m_fEnergy = GetMaxEnergy(); }

void APlayer::TakeDamage(TINT a_iDamage)
{
    if (m_fInvulnerableTime > 0.0f)
        return;
    m_iHealth = TMath::Max(m_iHealth - a_iDamage, 0);
    m_fEnergy = TMath::Min(m_fEnergy + (TFLOAT)a_iDamage * APlayerEntity::ms_pData->m_fEnergyPerDamage, GetMaxEnergy());
    if (m_iHealth <= 0)
        ACharacterEffects::GetSingleton()->StopEffects(m_pPlayer);
}

void APlayer::AddHitEnergy()
{
    m_fEnergy = TMath::Min(m_fEnergy + APlayerEntity::ms_pData->m_fHitEnergy, GetMaxEnergy());
}

void APlayer::AddKillEnergy()
{
    ABonusGame::ms_pSingleton->m_iNumKills++;
    m_iNumKills++;
    m_fEnergy = TMath::Min(m_fEnergy + APlayerEntity::ms_pData->m_fKillEnergy, GetMaxEnergy());
}

void APlayer::UseEnergy(TFLOAT a_fEnergy)
{
    m_fEnergy = TMath::Max(m_fEnergy - a_fEnergy * GetEnergyFactor(), 0.0f);
}

TFLOAT APlayer::GetEnergyFactor()
{
    TFLOAT fFactor = 1.0f;
    if (s_aCheats[CHEAT_HalfPowerDrain].GetInt() == TTRUE)
        fFactor = 0.5f;
    return fFactor;
}

void APlayer::Update(TFLOAT a_fDeltaTime)
{
    if (m_fEnergy < APlayerEntity::ms_pData->m_fEnergyRefillLimit ||
        (s_aCheats[CHEAT_UnlimitedPower].GetInt() == TTRUE && m_fEnergy < GetMaxEnergy()))
        m_fEnergy += APlayerEntity::ms_pData->m_fEnergyRefillSpeed * a_fDeltaTime;

    AConsoleVar &rExtraAmmoSlot = s_aCheats[CHEAT_ExtraAmmoSlot];
    if (m_bExtraAmmoSlot != rExtraAmmoSlot.GetInt()) {
        m_bExtraAmmoSlot = rExtraAmmoSlot.GetInt();
        APlayerHud::ms_pSingleton->SetHighlighted(rExtraAmmoSlot.GetInt());
        if (!rExtraAmmoSlot.GetInt()) {
            APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
            TINT iNumPlayers = pPlayers->m_oPlayers.Size();
            for (TINT i = 0; i < iNumPlayers; i++)
                pPlayers->GetPlayerAt(i)->LimitEnergy();
        }
    }

    m_oFollowPositions.Update();
    m_oTrail.Update(a_fDeltaTime);
    if (m_pPlayer && !APlayerManager::ms_pSingleton->IsAnyPlayerCelebrating())
        UpdatePickups(a_fDeltaTime);
    if (m_fUnlimitedEnergyTime > 0.0f)
        m_fEnergy = GetMaxEnergy();
    if (s_aCheats[CHEAT_UnlimitedHealth].GetInt() == TTRUE || m_iInvulnerable == 1)
        m_iHealth = APlayerEntity::ms_pData->m_iMaxHealth;
}

void APlayer::UpdatePickups(TFLOAT a_fDeltaTime)
{
    if (m_fSpeedTime > 0.0f) {
        m_fSpeedTime -= a_fDeltaTime;
        if (m_fSpeedTime <= 0.0f)
            ACharacterEffects::GetSingleton()->StopEffect(m_pPlayer, ACharacterEffects::TYPE_SPEEDBOOST);
    }
    if (m_fDamageTime > 0.0f) {
        m_fDamageTime -= a_fDeltaTime;
        if (m_fDamageTime <= 0.0f)
            ACharacterEffects::GetSingleton()->StopEffect(m_pPlayer, ACharacterEffects::TYPE_DAMAGEBOOST);
    }
    if (m_fInvulnerableTime > 0.0f) {
        m_fInvulnerableTime -= a_fDeltaTime;
        if (m_fInvulnerableTime <= 0.0f)
            ACharacterEffects::GetSingleton()->StopEffect(m_pPlayer, ACharacterEffects::TYPE_INVULNERABILITY);
    }
    if (m_fUnlimitedEnergyTime > 0.0f)
        m_fUnlimitedEnergyTime -= a_fDeltaTime;
}

void APlayer::ResetPickups()
{
    m_fSpeedTime = 0.0f;
    m_fDamageTime = 0.0f;
    m_fInvulnerableTime = 0.0f;
    m_fUnlimitedEnergyTime = 0.0f;
}

void APlayer::ToggleUnlimitedHealth() { SetCheat(s_aCheats[CHEAT_UnlimitedHealth].GetInt() ^ 1, CHEAT_UnlimitedHealth); }
void APlayer::ToggleUnlimitedPower() { SetCheat(s_aCheats[CHEAT_UnlimitedPower].GetInt() ^ 1, CHEAT_UnlimitedPower); }
void APlayer::ToggleDamageBoost() { SetCheat(s_aCheats[CHEAT_DamageBoost].GetInt() ^ 1, CHEAT_DamageBoost); }
void APlayer::ToggleHalfPowerDrain() { SetCheat(s_aCheats[CHEAT_HalfPowerDrain].GetInt() ^ 1, CHEAT_HalfPowerDrain); }
void APlayer::ToggleExtraAmmoSlot() { SetCheat(s_aCheats[CHEAT_ExtraAmmoSlot].GetInt() ^ 1, CHEAT_ExtraAmmoSlot); }

void APlayer::HideIcon()
{
    if (m_pIcon)
        m_pIcon->m_bHiddenFrame = TTRUE;
}

void APlayer::AddHealth(TINT a_iHealth)
{
    m_iHealth = TMath::Min(m_iHealth + a_iHealth, APlayerEntity::ms_pData->m_iMaxHealth);
}

void APlayer::AddEnergy(TINT a_iEnergy)
{
    m_fEnergy = TMath::Min(m_fEnergy + (TFLOAT)a_iEnergy, GetMaxEnergy());
}

void APlayer::StartSpeedBoost(TFLOAT a_fTime, TFLOAT a_fFadeTime, TFLOAT a_fFactor)
{
    m_fSpeedTime = a_fTime;
    m_fSpeedFadeTime = a_fFadeTime;
    m_fSpeedFactor = a_fFactor;
    ACharacterEffects::GetSingleton()->PlayEffect(m_pPlayer, ACharacterEffects::TYPE_SPEEDBOOSTPICKUP);
    ACharacterEffects::GetSingleton()->PlayEffect(m_pPlayer, ACharacterEffects::TYPE_SPEEDBOOST);
}

TFLOAT APlayer::GetSpeedFactor()
{
    if (m_fSpeedTime > 0.0f) {
        TFLOAT fPart = TMath::Min(1.0f, m_fSpeedTime / m_fSpeedFadeTime);
        return fPart * (m_fSpeedFactor - 1.0f) + 1.0f;
    }
    return 1.0f;
}

void APlayer::StartDamageBoost(TFLOAT a_fTime, TFLOAT a_fFactor)
{
    m_fDamageTime = a_fTime;
    m_fDamageFactor = a_fFactor;
    ACharacterEffects::GetSingleton()->PlayEffect(m_pPlayer, ACharacterEffects::TYPE_DAMAGEBOOSTPICKUP);
    ACharacterEffects::GetSingleton()->PlayEffect(m_pPlayer, ACharacterEffects::TYPE_DAMAGEBOOST);
}

TFLOAT APlayer::GetDamageFactor()
{
    if (s_aCheats[CHEAT_DamageBoost].GetInt() == TTRUE)
        return APickupData::ms_pSingleton->m_pData->m_fDamageFactor;
    if (m_fDamageTime <= 0.0f)
        return 1.0f;
    return m_fDamageFactor;
}

void APlayer::StartInvulnerability(TFLOAT a_fTime)
{
    m_iHealth = APlayerEntity::ms_pData->m_iMaxHealth;
    m_fInvulnerableTime = a_fTime;
    ACharacterEffects::GetSingleton()->PlayEffect(m_pPlayer, ACharacterEffects::TYPE_INVULNERABILITYPICKUP);
    ACharacterEffects::GetSingleton()->PlayEffect(m_pPlayer, ACharacterEffects::TYPE_INVULNERABILITY);
}

void APlayer::StartUnlimitedEnergy(TFLOAT a_fTime)
{
    RefillEnergy();
    m_fUnlimitedEnergyTime = a_fTime;
}

void APlayer::LoadControls()
{
    if (m_oController.IsValid() == TTRUE)
        SetControls(AInputManager2::ms_pSingleton->GetPerDeviceButtonConfig(AInputManager2::GetDevicePort((TInputDevice *)m_oController.m_pDevice)));
}

void APlayer::SetControls(TINT a_iControls)
{
    AInputManager2::ms_pSingleton->SetPerDeviceButtonConfig(AInputManager2::GetDevicePort((TInputDevice *)m_oController.m_pDevice), a_iControls);
    if (a_iControls == 0) {
        m_iAttackAction = 14;
        m_iSpecialAction = 13;
    } else if (a_iControls == 1) {
        m_iAttackAction = 13;
        m_iSpecialAction = 14;
    }
}

void APlayer::SetController(AInputDeviceHandle a_oController)
{
    m_oController = a_oController;
    LoadControls();
}

TFLOAT APlayer::GetMaxEnergy()
{
    if (s_aCheats[CHEAT_ExtraAmmoSlot].GetInt() == TTRUE)
        return APlayerEntity::ms_pData->m_fMaxEnergy + 1.0f;
    return APlayerEntity::ms_pData->m_fMaxEnergy;
}

void APlayer::LimitEnergy() { m_fEnergy = TMath::Min(m_fEnergy, GetMaxEnergy()); }

TINT APlayer::GetCheat(TINT a_iCheat) { return s_aCheats[a_iCheat].GetInt(); }

void APlayer::SetCheat(TINT a_iValue, TINT a_iCheat) { s_aCheats[a_iCheat].SetBool(a_iValue); }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT APlayer_Stripped()
{
    return -1.0f;
}
