#ifndef GAME_APLAYER_H
#define GAME_APLAYER_H

#include "game/AFollowPositions.h"
#include "game/AInputManager2.h"
#include "game/APlayerTrail.h"
#include "toshi/T2DList.h"

class APlayerEntity;
class ALocationIcon;

// A player (0x130 bytes): the controller, the character it has, its health and
// energy, and what it picked up. Code in game/APlayer.cpp.
class APlayer : public T2DList<APlayer>::Node {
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

    APlayer();
    ~APlayer();

    // Forgets the character, and takes one.
    void Reset();
    void SetCharacter(APlayerEntity *a_pCharacter);
    // All of the health and energy, or of the energy.
    void Refill();
    void RefillEnergy();
    // Loses health; that gives it a bit of energy.
    void TakeDamage(TINT a_iDamage);
    // Two more ways to get energy.
    void AddHitEnergy();
    void AddKillEnergy();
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
    void SetController(AInputDeviceHandle a_oController);
    TFLOAT GetMaxEnergy();
    // After the cheat for more energy is off again.
    void LimitEnergy();

    AInputDeviceHandle GetController() const { return m_oController; }
    APlayerEntity *GetCharacter() const { return m_pPlayer; }
    TBOOL HasDamageBoost() const { return m_fDamageTime > 0.0f; }

    static void ToggleUnlimitedHealth();
    static void ToggleUnlimitedPower();
    static void ToggleDamageBoost();
    static void ToggleHalfPowerDrain();
    static void ToggleExtraAmmoSlot();
    static TINT GetCheat(TINT a_iCheat);
    static void SetCheat(TINT a_iValue, TINT a_iCheat);

    AInputDeviceHandle m_oController; // 0x8
    APlayerEntity *m_pPlayer;             // 0x10: its character
    TINT m_iCharacter;                        // 0x14: the number of the character, or -1
    TINT m_iHealth;                        // 0x18: the health
    TFLOAT m_fEnergy;                      // 0x1C: the energy
    TINT m_iNumKills;                        // 0x20
    TUINT8 m_aUnk24[0x0C];
    AFollowPositions m_oFollowPositions;                // 0x30: the places of its followers
    ALocationIcon *m_pIcon;                // 0xB0: shows where it is
    TUINT8 m_aUnkB4[0x0C];
    APlayerTrail m_oTrail;                // 0xC0: which way it moves
    TINT m_iInvulnerable;                       // 0x100: 1 while it can't lose health
    TFLOAT m_fSpeedTime;                  // 0x104
    TFLOAT m_fSpeedFadeTime;              // 0x108: it wears off from here on
    TFLOAT m_fSpeedFactor;                // 0x10C
    TFLOAT m_fDamageTime;                 // 0x110
    TFLOAT m_fDamageFactor;               // 0x114
    TFLOAT m_fInvulnerableTime;           // 0x118
    TFLOAT m_fUnlimitedEnergyTime;        // 0x11C
    TINT m_iSpecialAction;                       // 0x120: the action of the special attack
    TINT m_iAttackAction;                       // 0x124: and of the attack
    TBOOL m_bExtraAmmoSlot;               // 0x128: the cheat, as it was last
    TUINT8 m_aUnk12C[4];
};

#endif
