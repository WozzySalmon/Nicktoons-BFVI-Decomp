// Unit 0x7F0FE0AC-0x7F0FEF50: TUnk7F10E30CEntry, a player
// (include/game/TUnk7F10E30CEntry.h).
#include <new>
#include "game/AConsoleVar.h"
#include "game/APickupData.h"
#include "game/APlayerEntity.h"
#include "game/GUICommon.h"
#include "game/PoolBlocks.h"
#include "game/TUnk7F0785C0.h"
#include "game/TUnk7F077878.h"
#include "game/TUnk7F090D4C.h"
#include "game/TUnk7F0AF39C.h"
#include "game/TUnk7F10E30CEntry.h"
#include "game/AInputManager2.h"
#include "game/TUnk8013558C.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"

// The cheats, by CHEAT.
static AConsoleVar s_aCheats[TUnk7F10E30CEntry::NUM_CHEATS] = {
    AConsoleVar("player_unlimited_health", false),        AConsoleVar("player_unlimited_power", false),
    AConsoleVar("player_enable_damage_boost", false),     AConsoleVar("player_enable_half_power_drain", false),
    AConsoleVar("player_enable_extra_ammo_slot", false),
};

TUnk7F10E30CEntry::TUnk7F10E30CEntry()
    : m_pPlayer(TNULL), m_iUnk14(-1), m_iUnk18(0), m_fUnk1C(0.0f), m_iUnk20(0), m_oUnk30(this), m_pIcon(TNULL), m_iUnk100(0),
      m_fSpeedTime(0.0f), m_fSpeedFadeTime(0.0f), m_fSpeedFactor(1.0f), m_fDamageTime(0.0f), m_fDamageFactor(1.0f), m_fInvulnerableTime(0.0f),
      m_fUnlimitedEnergyTime(0.0f), m_iUnk120(13), m_iUnk124(14)
{
    m_bExtraAmmoSlot = s_aCheats[CHEAT_ExtraAmmoSlot].GetInt() ^ 1;
    m_oUnkC0.m_pOwner = this;
    for (TINT i = 0; i < NUM_CHEATS; i++) {
    }
}

TUnk7F10E30CEntry::~TUnk7F10E30CEntry() {}

void TUnk7F10E30CEntry::Reset()
{
    m_pPlayer = TNULL;
    m_fUnk1C = 0.0f;
    m_iUnk20 = 0;
    m_iUnk18 = APlayerEntity::ms_pData->m_iUnk04;
    delete m_pIcon;
    m_pIcon = TNULL;
    ResetPickups();
    m_oUnk30.Clear();
    m_bExtraAmmoSlot = s_aCheats[CHEAT_ExtraAmmoSlot].GetInt() ^ 1;
}

void TUnk7F10E30CEntry::SetCharacter(APlayerEntity *a_pCharacter)
{
    if (m_pPlayer)
        TUnk7F090D4C::GetSingleton()->Unk7F0913A4(m_pPlayer, a_pCharacter);
    m_pPlayer = a_pCharacter;
    if (a_pCharacter)
        m_iUnk14 = a_pCharacter->GetCharacter();
    if (!m_pIcon) {
        m_pIcon = new (g_apPoolBlocks[0]) TUnk7F0785C0;
        m_pIcon->m_bUnk74 = TTRUE;
    }
    m_pIcon->SetOwner(m_pPlayer);
}

void TUnk7F10E30CEntry::Refill()
{
    m_iUnk18 = APlayerEntity::ms_pData->m_iUnk04;
    m_fUnk1C = GetMaxEnergy();
}

void TUnk7F10E30CEntry::RefillEnergy() { m_fUnk1C = GetMaxEnergy(); }

void TUnk7F10E30CEntry::TakeDamage(TINT a_iDamage)
{
    if (m_fInvulnerableTime > 0.0f)
        return;
    m_iUnk18 = TMath::Max(m_iUnk18 - a_iDamage, 0);
    m_fUnk1C = TMath::Min(m_fUnk1C + (TFLOAT)a_iDamage * APlayerEntity::ms_pData->m_fUnk44, GetMaxEnergy());
    if (m_iUnk18 <= 0)
        TUnk7F090D4C::GetSingleton()->Unk7F0912A0(m_pPlayer);
}

void TUnk7F10E30CEntry::Unk7F0FE470()
{
    m_fUnk1C = TMath::Min(m_fUnk1C + APlayerEntity::ms_pData->m_fUnk48, GetMaxEnergy());
}

void TUnk7F10E30CEntry::Unk7F0FE4D8()
{
    TUnk7F0AF39C::ms_pSingleton->m_iUnk50++;
    m_iUnk20++;
    m_fUnk1C = TMath::Min(m_fUnk1C + APlayerEntity::ms_pData->m_fUnk4C, GetMaxEnergy());
}

void TUnk7F10E30CEntry::UseEnergy(TFLOAT a_fEnergy)
{
    m_fUnk1C = TMath::Max(m_fUnk1C - a_fEnergy * GetEnergyFactor(), 0.0f);
}

TFLOAT TUnk7F10E30CEntry::GetEnergyFactor()
{
    TFLOAT fFactor = 1.0f;
    if (s_aCheats[CHEAT_HalfPowerDrain].GetInt() == TTRUE)
        fFactor = 0.5f;
    return fFactor;
}

void TUnk7F10E30CEntry::Update(TFLOAT a_fDeltaTime)
{
    if (m_fUnk1C < APlayerEntity::ms_pData->m_fUnk3C ||
        (s_aCheats[CHEAT_UnlimitedPower].GetInt() == TTRUE && m_fUnk1C < GetMaxEnergy()))
        m_fUnk1C += APlayerEntity::ms_pData->m_fUnk40 * a_fDeltaTime;

    AConsoleVar &rExtraAmmoSlot = s_aCheats[CHEAT_ExtraAmmoSlot];
    if (m_bExtraAmmoSlot != rExtraAmmoSlot.GetInt()) {
        m_bExtraAmmoSlot = rExtraAmmoSlot.GetInt();
        TUnk7F077878::ms_pSingleton->SetHighlighted(rExtraAmmoSlot.GetInt());
        if (!rExtraAmmoSlot.GetInt()) {
            TUnk8013558C *pPlayers = TUnk8013558C::ms_pSingleton;
            TINT iNumPlayers = pPlayers->m_oUnk04.Size();
            for (TINT i = 0; i < iNumPlayers; i++)
                pPlayers->Unk7F10E2B8(i)->LimitEnergy();
        }
    }

    m_oUnk30.Update();
    m_oUnkC0.Update(a_fDeltaTime);
    if (m_pPlayer && !TUnk8013558C::ms_pSingleton->Unk7F10EC08())
        UpdatePickups(a_fDeltaTime);
    if (m_fUnlimitedEnergyTime > 0.0f)
        m_fUnk1C = GetMaxEnergy();
    if (s_aCheats[CHEAT_UnlimitedHealth].GetInt() == TTRUE || m_iUnk100 == 1)
        m_iUnk18 = APlayerEntity::ms_pData->m_iUnk04;
}

void TUnk7F10E30CEntry::UpdatePickups(TFLOAT a_fDeltaTime)
{
    if (m_fSpeedTime > 0.0f) {
        m_fSpeedTime -= a_fDeltaTime;
        if (m_fSpeedTime <= 0.0f)
            TUnk7F090D4C::GetSingleton()->Unk7F091164(m_pPlayer, TUnk7F090D4C::TYPE_SPEEDBOOST);
    }
    if (m_fDamageTime > 0.0f) {
        m_fDamageTime -= a_fDeltaTime;
        if (m_fDamageTime <= 0.0f)
            TUnk7F090D4C::GetSingleton()->Unk7F091164(m_pPlayer, TUnk7F090D4C::TYPE_DAMAGEBOOST);
    }
    if (m_fInvulnerableTime > 0.0f) {
        m_fInvulnerableTime -= a_fDeltaTime;
        if (m_fInvulnerableTime <= 0.0f)
            TUnk7F090D4C::GetSingleton()->Unk7F091164(m_pPlayer, TUnk7F090D4C::TYPE_INVULNERABILITY);
    }
    if (m_fUnlimitedEnergyTime > 0.0f)
        m_fUnlimitedEnergyTime -= a_fDeltaTime;
}

void TUnk7F10E30CEntry::ResetPickups()
{
    m_fSpeedTime = 0.0f;
    m_fDamageTime = 0.0f;
    m_fInvulnerableTime = 0.0f;
    m_fUnlimitedEnergyTime = 0.0f;
}

void TUnk7F10E30CEntry::ToggleUnlimitedHealth() { SetCheat(s_aCheats[CHEAT_UnlimitedHealth].GetInt() ^ 1, CHEAT_UnlimitedHealth); }
void TUnk7F10E30CEntry::ToggleUnlimitedPower() { SetCheat(s_aCheats[CHEAT_UnlimitedPower].GetInt() ^ 1, CHEAT_UnlimitedPower); }
void TUnk7F10E30CEntry::ToggleDamageBoost() { SetCheat(s_aCheats[CHEAT_DamageBoost].GetInt() ^ 1, CHEAT_DamageBoost); }
void TUnk7F10E30CEntry::ToggleHalfPowerDrain() { SetCheat(s_aCheats[CHEAT_HalfPowerDrain].GetInt() ^ 1, CHEAT_HalfPowerDrain); }
void TUnk7F10E30CEntry::ToggleExtraAmmoSlot() { SetCheat(s_aCheats[CHEAT_ExtraAmmoSlot].GetInt() ^ 1, CHEAT_ExtraAmmoSlot); }

void TUnk7F10E30CEntry::HideIcon()
{
    if (m_pIcon)
        m_pIcon->m_bUnk78 = TTRUE;
}

void TUnk7F10E30CEntry::AddHealth(TINT a_iHealth)
{
    m_iUnk18 = TMath::Min(m_iUnk18 + a_iHealth, APlayerEntity::ms_pData->m_iUnk04);
}

void TUnk7F10E30CEntry::AddEnergy(TINT a_iEnergy)
{
    m_fUnk1C = TMath::Min(m_fUnk1C + (TFLOAT)a_iEnergy, GetMaxEnergy());
}

void TUnk7F10E30CEntry::StartSpeedBoost(TFLOAT a_fTime, TFLOAT a_fFadeTime, TFLOAT a_fFactor)
{
    m_fSpeedTime = a_fTime;
    m_fSpeedFadeTime = a_fFadeTime;
    m_fSpeedFactor = a_fFactor;
    TUnk7F090D4C::GetSingleton()->Unk7F090FCC(m_pPlayer, TUnk7F090D4C::TYPE_SPEEDBOOSTPICKUP);
    TUnk7F090D4C::GetSingleton()->Unk7F090FCC(m_pPlayer, TUnk7F090D4C::TYPE_SPEEDBOOST);
}

TFLOAT TUnk7F10E30CEntry::GetSpeedFactor()
{
    if (m_fSpeedTime > 0.0f) {
        TFLOAT fPart = TMath::Min(1.0f, m_fSpeedTime / m_fSpeedFadeTime);
        return fPart * (m_fSpeedFactor - 1.0f) + 1.0f;
    }
    return 1.0f;
}

void TUnk7F10E30CEntry::StartDamageBoost(TFLOAT a_fTime, TFLOAT a_fFactor)
{
    m_fDamageTime = a_fTime;
    m_fDamageFactor = a_fFactor;
    TUnk7F090D4C::GetSingleton()->Unk7F090FCC(m_pPlayer, TUnk7F090D4C::TYPE_DAMAGEBOOSTPICKUP);
    TUnk7F090D4C::GetSingleton()->Unk7F090FCC(m_pPlayer, TUnk7F090D4C::TYPE_DAMAGEBOOST);
}

TFLOAT TUnk7F10E30CEntry::GetDamageFactor()
{
    if (s_aCheats[CHEAT_DamageBoost].GetInt() == TTRUE)
        return lbl_801355B4->m_pData->m_fUnk94;
    if (m_fDamageTime <= 0.0f)
        return 1.0f;
    return m_fDamageFactor;
}

void TUnk7F10E30CEntry::StartInvulnerability(TFLOAT a_fTime)
{
    m_iUnk18 = APlayerEntity::ms_pData->m_iUnk04;
    m_fInvulnerableTime = a_fTime;
    TUnk7F090D4C::GetSingleton()->Unk7F090FCC(m_pPlayer, TUnk7F090D4C::TYPE_INVULNERABILITYPICKUP);
    TUnk7F090D4C::GetSingleton()->Unk7F090FCC(m_pPlayer, TUnk7F090D4C::TYPE_INVULNERABILITY);
}

void TUnk7F10E30CEntry::StartUnlimitedEnergy(TFLOAT a_fTime)
{
    RefillEnergy();
    m_fUnlimitedEnergyTime = a_fTime;
}

void TUnk7F10E30CEntry::LoadControls()
{
    if (m_oController.IsValid() == TTRUE)
        SetControls(AInputManager2::ms_pSingleton->GetPerDeviceButtonConfig(AInputManager2::Unk7F00AA0C((TInputDevice *)m_oController.m_pUnk0)));
}

void TUnk7F10E30CEntry::SetControls(TINT a_iControls)
{
    AInputManager2::ms_pSingleton->SetPerDeviceButtonConfig(AInputManager2::Unk7F00AA0C((TInputDevice *)m_oController.m_pUnk0), a_iControls);
    if (a_iControls == 0) {
        m_iUnk124 = 14;
        m_iUnk120 = 13;
    } else if (a_iControls == 1) {
        m_iUnk124 = 13;
        m_iUnk120 = 14;
    }
}

void TUnk7F10E30CEntry::SetController(AInputDeviceHandle a_oController)
{
    m_oController = a_oController;
    LoadControls();
}

TFLOAT TUnk7F10E30CEntry::GetMaxEnergy()
{
    if (s_aCheats[CHEAT_ExtraAmmoSlot].GetInt() == TTRUE)
        return APlayerEntity::ms_pData->m_fUnk38 + 1.0f;
    return APlayerEntity::ms_pData->m_fUnk38;
}

void TUnk7F10E30CEntry::LimitEnergy() { m_fUnk1C = TMath::Min(m_fUnk1C, GetMaxEnergy()); }

TINT TUnk7F10E30CEntry::GetCheat(TINT a_iCheat) { return s_aCheats[a_iCheat].GetInt(); }

void TUnk7F10E30CEntry::SetCheat(TINT a_iValue, TINT a_iCheat) { s_aCheats[a_iCheat].SetBool(a_iValue); }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT TUnk7F10E30CEntry_Stripped()
{
    return -1.0f;
}
