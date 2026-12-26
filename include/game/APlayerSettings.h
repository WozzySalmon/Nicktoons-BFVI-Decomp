#ifndef GAME_APLAYERSETTINGS_H
#define GAME_APLAYERSETTINGS_H

#include "game/ACharEntity.h"
#include "toshi/Defines.h"
#include "toshi/TVector4.h"

// The settings of all player characters (0x13C bytes), from
// data/entities/Players/data.trb (APlayerEntity::InitialiseStatic).
class APlayerSettings {
public:
    const TCHAR *m_szName; // 0x0: "Players"; not read
    TINT m_iMaxHealth;
    TFLOAT m_fSwapRange; // 0x8: how far away a character can be to change to it
    TFLOAT m_fSwapDistanceWeight; // 0xC: how much its distance counts, not the angle to it
    TFLOAT m_fRunSpeed; // 0x10: how fast it runs
    TFLOAT m_fMaxFallSpeed; // 0x14: the most it falls
    TFLOAT m_fWalkSpeed; // 0x18: how fast it walks
    TFLOAT m_fCatchUpSpeed; // 0x1C: how fast the companion catches up
    TFLOAT m_fClimbSpeed; // 0x20: how fast it climbs
    TFLOAT m_fJumpSpeed; // 0x24: the speed of a jump
    TFLOAT m_fDoubleJumpSpeed; // 0x28: and of the second jump
    TFLOAT m_fWallJumpSpeed; // 0x2C: and away from a wall
    TFLOAT m_fWallLeapHeight; // 0x30: how high it leaps along a wall
    TFLOAT m_fAcceleration; // 0x34: the acceleration by the stick
    TFLOAT m_fMaxEnergy; // 0x38: the most energy
    TFLOAT m_fEnergyRefillLimit;
    TFLOAT m_fEnergyRefillSpeed;
    TFLOAT m_fEnergyPerDamage;
    TFLOAT m_fHitEnergy;
    TFLOAT m_fKillEnergy;
    TFLOAT m_fSkidRunTime; // 0x50: how long it runs before it needs a moment to stop
    TFLOAT m_fRunStick; // 0x54: how far the stick is pushed to run
    TFLOAT m_fStepUpHeight; // 0x58: how high it can step up
    TVector4 *m_pvWindFriction; // 0x5C: the friction in the wind
    TFLOAT m_fWindBob; // 0x60: how much it bobs there
    TFLOAT m_fWindBobSpeed; // 0x64: and how fast
    TFLOAT m_fWindTilt; // 0x68: how much it tilts there
    TFLOAT m_fWindTiltSpeed; // 0x6C: and how fast
    TVector4 *m_pvWindTraction; // 0x70: the traction in the wind
    TFLOAT m_fUseRange; // 0x74: how far away it can use things
    ACharEntity::TurnSettings m_oTurn; // 0x78: how it turns
    ACharEntity::TurnSettings m_oAttackTurn; // 0x8C: how it turns while it attacks
    ACharEntity::TurnSettings m_oWindTurn; // 0xA0: how it turns in the wind
    TFLOAT m_fTargetMinDot; // 0xB4: the cosine of how far off its target it may face
    TFLOAT m_fUnusedB8; // 0xB8: 0.5
    TFLOAT m_fMinFidgetTime; // 0xBC: how long it stands still before it fidgets
    TFLOAT m_fMaxFidgetTime;
    TFLOAT m_fPoundMaxStartSpeed; // 0xC4: the most it rises or falls when it starts the ground attack
    TFLOAT m_fPoundGravity; // 0xC8: the gravity of the ground attack
    TFLOAT m_fUnusedCC; // 0xCC: 0.3; one of the ground attack's by its place
    TFLOAT m_fPoundMaxFallSpeed; // 0xD0: the most it falls then
    TFLOAT m_fPoundRange; // 0xD4: how far it reaches
    TINT m_iPoundDamage;   // 0xD8: its damage and its recoil
    TINT m_iPoundRecoil;
    TFLOAT m_fPoundShake; // 0xE0: how it shakes the camera
    TFLOAT m_fPoundShakeTime;
    TFLOAT m_fTeleportViewDistance;
    TFLOAT m_fTeleportTime;
    TFLOAT m_fNearNodesTime;
    TFLOAT m_fLostTeleportTime; // 0xF4: how long it is out of sight before it teleports
    TFLOAT m_fLostSoundTime; // 0xF8: and before the sound of that
    TINT m_iTeleportPlaces;   // 0xFC: how many places around the other player it tries
    TFLOAT m_fCompanionLostTime; // 0x100: the same time for the companion
    TFLOAT m_fCompanionRetryTime; // 0x104: and between its tries
    TFLOAT m_fUnused108; // 0x108: 1.6
    TFLOAT m_fFollowMinDistance; // 0x10C: how far from it the followers of a player go, at least and at most
    TFLOAT m_fFollowMaxDistance;
    TFLOAT m_fFollowStartDistance;
    TFLOAT m_fFollowCircleDistance; // 0x118: the middle of their circle is this far behind it
    TFLOAT m_fFollowFarDistance;
    TFLOAT m_fFollowNearDistance;
    TFLOAT m_fRecoilTime1; // 0x124: how long recoils 1 to 5 take
    TFLOAT m_fRecoilTime2;
    TFLOAT m_fRecoilTime3;
    TFLOAT m_fRecoilTime4;
    TFLOAT m_fRecoilTime5;
    TFLOAT m_fLevel9SpecialRange; // 0x138: the range of the special attack in level 9
};

#endif
