#ifndef GAME_APLAYERSETTINGS_H
#define GAME_APLAYERSETTINGS_H

#include "game/ACharEntity.h"
#include "toshi/Defines.h"
#include "toshi/TVector4.h"

// The settings of all player characters (0x13C bytes), from
// data/entities/Players/data.trb (APlayerEntity::InitialiseStatic).
class APlayerSettings {
public:
    TINT m_iUnk00;
    TINT m_iUnk04;
    TFLOAT m_fUnk08; // 0x8: how far away a character can be to change to it
    TFLOAT m_fUnk0C; // 0xC: how much its distance counts, not the angle to it
    TFLOAT m_fUnk10; // 0x10: how fast it runs
    TFLOAT m_fUnk14; // 0x14: the most it falls
    TFLOAT m_fUnk18; // 0x18: how fast it walks
    TFLOAT m_fUnk1C; // 0x1C: how fast the companion catches up
    TFLOAT m_fUnk20; // 0x20: how fast it climbs
    TFLOAT m_fUnk24; // 0x24: the speed of a jump
    TFLOAT m_fUnk28; // 0x28: and of the second jump
    TFLOAT m_fUnk2C; // 0x2C: and away from a wall
    TFLOAT m_fUnk30; // 0x30: how high it leaps along a wall
    TFLOAT m_fUnk34; // 0x34: the acceleration by the stick
    TFLOAT m_fUnk38; // 0x38: the most energy
    TFLOAT m_fUnk3C;
    TFLOAT m_fUnk40;
    TFLOAT m_fUnk44;
    TFLOAT m_fUnk48;
    TFLOAT m_fUnk4C;
    TFLOAT m_fUnk50; // 0x50: how long it runs before it needs a moment to stop
    TFLOAT m_fUnk54; // 0x54: how far the stick is pushed to run
    TFLOAT m_fUnk58; // 0x58: how high it can step up
    TVector4 *m_pvUnk5C; // 0x5C: the friction in the wind
    TFLOAT m_fUnk60; // 0x60: how much it bobs there
    TFLOAT m_fUnk64; // 0x64: and how fast
    TFLOAT m_fUnk68; // 0x68: how much it tilts there
    TFLOAT m_fUnk6C; // 0x6C: and how fast
    TVector4 *m_pvUnk70; // 0x70: the traction in the wind
    TFLOAT m_fUnk74; // 0x74: how far away it can use things
    ACharEntity::TurnSettings m_oUnk78; // 0x78: how it turns
    ACharEntity::TurnSettings m_oUnk8C; // 0x8C: how it turns while it attacks
    ACharEntity::TurnSettings m_oUnkA0; // 0xA0: how it turns in the wind
    TFLOAT m_fUnkB4; // 0xB4: the cosine of how far off its target it may face
    TUINT8 m_aUnkB8[0x4];
    TFLOAT m_fUnkBC; // 0xBC: how long it stands still before it fidgets
    TFLOAT m_fUnkC0;
    TFLOAT m_fUnkC4; // 0xC4: the most it rises or falls when it starts the ground attack
    TFLOAT m_fUnkC8; // 0xC8: the gravity of the ground attack
    TUINT8 m_aUnkCC[0x4];
    TFLOAT m_fUnkD0; // 0xD0: the most it falls then
    TFLOAT m_fUnkD4; // 0xD4: how far it reaches
    TINT m_iUnkD8;   // 0xD8: its damage and its recoil
    TINT m_iUnkDC;
    TFLOAT m_fUnkE0; // 0xE0: how it shakes the camera
    TFLOAT m_fUnkE4;
    TFLOAT m_fUnkE8;
    TFLOAT m_fUnkEC;
    TFLOAT m_fUnkF0;
    TFLOAT m_fUnkF4; // 0xF4: how long it is out of sight before it teleports
    TFLOAT m_fUnkF8; // 0xF8: and before the sound of that
    TINT m_iUnkFC;   // 0xFC: how many places around the other player it tries
    TFLOAT m_fUnk100; // 0x100: the same time for the companion
    TFLOAT m_fUnk104; // 0x104: and between its tries
    TUINT8 m_aUnk108[0x4];
    TFLOAT m_fUnk10C; // 0x10C: how far from it the followers of a player go, at least and at most
    TFLOAT m_fUnk110;
    TFLOAT m_fUnk114;
    TFLOAT m_fUnk118; // 0x118: the middle of their circle is this far behind it
    TFLOAT m_fUnk11C;
    TFLOAT m_fUnk120;
    TFLOAT m_fUnk124; // 0x124: how long recoils 1 to 5 take
    TFLOAT m_fUnk128;
    TFLOAT m_fUnk12C;
    TFLOAT m_fUnk130;
    TFLOAT m_fUnk134;
    TFLOAT m_fUnk138; // 0x138: the range of the special attack in level 9
};

#endif
