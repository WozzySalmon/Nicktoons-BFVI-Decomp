#ifndef GAME_TUNK7F10E30CENTRY_H
#define GAME_TUNK7F10E30CENTRY_H

#include "game/TUnk7F10C694.h"
#include "game/TUnk80135098.h"
#include "game/TUnk7F165750.h"
#include "toshi/T2DList.h"

class APlayerEntity;
class TUnk7F0785C0;

// A player (0x130 bytes): the controller, the character it has, its health and
// energy, and what it picked up. Code in game/Unk7F0FE0AC.cpp.
class TUnk7F10E30CEntry : public T2DList<TUnk7F10E30CEntry>::Node {
public:
    // The cheats, by the names of their console variables
    enum CHEAT {
        CHEAT_UnlimitedHealth,
        CHEAT_UnlimitedPower,
        CHEAT_DamageBoost,
        CHEAT_HalfPowerDrain,
        CHEAT_ExtraAmmoSlot,
        NUM_CHEATS
    };

    TUnk7F10E30CEntry();
    ~TUnk7F10E30CEntry();

    // Forgets the character, and takes one.
    void Reset();
    void SetCharacter(APlayerEntity *a_pCharacter);
    // All of the health and energy, or of the energy.
    void Refill();
    void RefillEnergy();
    // Loses health; that gives it a bit of energy.
    void TakeDamage(TINT a_iDamage);
    // Two more ways to get energy.
    void Unk7F0FE470();
    void Unk7F0FE4D8();
    // Uses up energy, times the factor by the cheat.
    void UseEnergy(TFLOAT a_fEnergy);
    TFLOAT GetEnergyFactor();
    void Update(TFLOAT a_fDeltaTime);
    void UpdatePickups(TFLOAT a_fDeltaTime);
    void ResetPickups();
    // Not the icon that shows where it is for one frame.
    void HideIcon();
    void AddHealth(TINT a_iHealth);
    void AddEnergy(TINT a_iEnergy);
    // Faster for a while; it wears off after a_fFullTime.
    void StartSpeedBoost(TFLOAT a_fTime, TFLOAT a_fFadeTime, TFLOAT a_fFactor);
    TFLOAT GetSpeedFactor();
    void StartDamageBoost(TFLOAT a_fTime, TFLOAT a_fFactor);
    TFLOAT GetDamageFactor();
    void StartInvulnerability(TFLOAT a_fTime);
    void StartUnlimitedEnergy(TFLOAT a_fTime);
    // The buttons for the controls that this controller has chosen.
    void LoadControls();
    void SetControls(TINT a_iControls);
    void SetController(TUnk80135098Controller a_oController);
    TFLOAT GetMaxEnergy();
    // After the cheat for more energy is off again.
    void LimitEnergy();

    TUnk80135098Controller GetController() const { return m_oController; }
    APlayerEntity *GetCharacter() const { return m_pPlayer; }
    TBOOL HasDamageBoost() const { return m_fDamageTime > 0.0f; }

    static void ToggleUnlimitedHealth();
    static void ToggleUnlimitedPower();
    static void ToggleDamageBoost();
    static void ToggleHalfPowerDrain();
    static void ToggleExtraAmmoSlot();
    static TINT GetCheat(TINT a_iCheat);
    static void SetCheat(TINT a_iValue, TINT a_iCheat);

    TUnk80135098Controller m_oController; // 0x8
    APlayerEntity *m_pPlayer;             // 0x10: its character
    TINT m_iUnk14;                        // 0x14: the number of the character, or -1
    TINT m_iUnk18;                        // 0x18: the health
    TFLOAT m_fUnk1C;                      // 0x1C: the energy
    TINT m_iUnk20;                        // 0x20
    TUINT8 m_aUnk24[0x0C];
    TUnk7F10C694 m_oUnk30;                // 0x30: the places of its followers
    TUnk7F0785C0 *m_pIcon;                // 0xB0: shows where it is
    TUINT8 m_aUnkB4[0x0C];
    TUnk7F165750 m_oUnkC0;                // 0xC0: which way it moves
    TINT m_iUnk100;                       // 0x100: 1 while it can't lose health
    TFLOAT m_fSpeedTime;                  // 0x104
    TFLOAT m_fSpeedFadeTime;              // 0x108: it wears off from here on
    TFLOAT m_fSpeedFactor;                // 0x10C
    TFLOAT m_fDamageTime;                 // 0x110
    TFLOAT m_fDamageFactor;               // 0x114
    TFLOAT m_fInvulnerableTime;           // 0x118
    TFLOAT m_fUnlimitedEnergyTime;        // 0x11C
    TINT m_iUnk120;                       // 0x120: the action of the special attack
    TINT m_iUnk124;                       // 0x124: and of the attack
    TBOOL m_bExtraAmmoSlot;               // 0x128: the cheat, as it was last
    TUINT8 m_aUnk12C[4];
};

#endif
