#ifndef GAME_TUNK8013558C_H
#define GAME_TUNK8013558C_H

#include "toshi/Defines.h"
#include "game/TUnk80135098.h"
#include "toshi/TVector4.h"

class APlayerEntity;
struct TUnk7F10E30CEntry;

// What the game keeps of each player.
struct TUnk7F10E2B8Player {
    TUINT8 m_aUnk00[0x8];
    TUnk80135098Controller m_oController; // 0x8
    APlayerEntity *m_pPlayer;            // 0x10
    TINT m_iUnk14;                       // 0x14
    TINT m_iUnk18;                       // 0x18
    TFLOAT m_fUnk1C;                     // 0x1C
};

// The object at lbl_8013558C: the players.
class TUnk8013558C {
public:
    void Unk7F10E558(TFLOAT a_fDeltaTime) __asm__("fn_7F10E558");
    void Unk7F10E048() __asm__("fn_7F10E048");
    TUnk7F10E2B8Player *Unk7F10E2B8(TINT a_iPlayer) __asm__("fn_7F10E2B8");
    // The players' entities, TNULL for those not playing.
    void Unk7F10E480(APlayerEntity **a_ppOut) __asm__("fn_7F10E480");
    // The player with this controller.
    TUnk7F10E30CEntry *Unk7F10E30C(TUnk80135098Controller *a_pController) __asm__("fn_7F10E30C");
    // The player closest to a_rcPosition; only those a human plays with
    // a_bHuman.
    APlayerEntity *Unk7F10E0E8(const TVector4 &a_rcPosition, TBOOL a_bHuman) __asm__("fn_7F10E0E8");
    // The entity of a character (its number in the level's data), or TNULL.
    APlayerEntity *Unk7F10E378(TINT a_iCharacter) __asm__("fn_7F10E378");
    // The two players' entities, TNULL for one that isn't playing.
    void Unk7F10E410(APlayerEntity **a_ppOut) __asm__("fn_7F10E410");
    // The player closest to a_rcPosition within a range.
    APlayerEntity *Unk7F10E1D4(const TVector4 &a_rcPosition, TFLOAT a_fRangeSq, TBOOL a_bUnk) __asm__("fn_7F10E1D4");
    TVector4 Unk7F10EA28(APlayerEntity *a_pPlayer, APlayerEntity *a_pFollower) __asm__("fn_7F10EA28");
    // The index of the player with this entity.
    TINT Unk7F10EB48(void *a_pEntity) __asm__("fn_7F10EB48");

    // A list with the number of players.
    struct TUnk24 {
        TINT GetCount() __asm__("fn_7F0050B0");

        TUINT8 m_aUnk00[0x8];
        TINT m_iCount; // 0x8
    };

    struct TUnk4 {
        TINT Unk7F0050A8() __asm__("fn_7F0050A8");

        TUINT8 m_aUnk00[0x20];
    };

    TUINT8 m_aUnk00[0x4];
    TUnk4 m_oUnk04;        // 0x4
    TUnk24 m_oUnk24;       // 0x24
    TUINT8 m_aUnk30[0x20];
    TINT m_iUnk50; // 0x50: the main player's index
};

extern TUnk8013558C *lbl_8013558C __asm__("lbl_8013558C");

#endif
