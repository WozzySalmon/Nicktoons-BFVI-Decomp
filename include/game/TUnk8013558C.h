#ifndef GAME_TUNK8013558C_H
#define GAME_TUNK8013558C_H

#include "toshi/Defines.h"
#include "game/TUnk7F10E30CEntry.h"
#include "game/TUnk80135098.h"
#include "game/TUnkSingletonBase.h"
#include "toshi/T2DList.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TVector4.h"

class APlayerEntity;

// The players (0x54 bytes), kept in lbl_8013558C. Code in
// game/Unk7F10D2DC.cpp.
class TUnk8013558C : public TUnkSingletonBase<TUnk8013558C> {
public:
    typedef T2DynamicVector<APlayerEntity *> Characters;
    typedef Characters::Iterator CharacterIterator;
    typedef T2DynamicVector<TUnk7F10E30CEntry *> Players;

    enum {
        MAX_PLAYERS = 2,
        MAX_CHARACTERS = 4
    };

    TUnk8013558C();
    ~TUnk8013558C();

    void Unk7F10E558(TFLOAT a_fDeltaTime);

    // Puts a character in the list, sorted by its number.
    void AddCharacter(APlayerEntity *a_pCharacter);
    // Teleports the characters there, each a bit apart.
    void SetPosition(const TVector4 &a_rcPosition);
    void Unk7F10D6F8();
    // Gives the characters to the controllers there are.
    void AssignCharacters();
    void AddPlayer(TINT a_iPlayer, const TUnk80135098Controller &a_rcController);
    // Forgets the characters.
    void ClearCharacters();
    // Whether one of the players has this controller.
    TBOOL HasController(const TUnk80135098Controller &a_rcController);
    // A character without a player, or TNULL.
    APlayerEntity *GetFreeCharacter();
    // Gives a player another character.
    void ChangeCharacter(APlayerEntity *a_pFrom, APlayerEntity *a_pTo);
    void ReplaceCharacter(APlayerEntity *a_pOld, APlayerEntity *a_pNew);
    void RemovePlayer(APlayerEntity *a_pCharacter);
    void Unk7F10E048();

    TUnk7F10E30CEntry *Unk7F10E2B8(TINT a_iPlayer);
    // The main player, or the other one.
    TUnk7F10E30CEntry *GetPlayer(TINT a_iOther) TSTRIPPED;
    // The players' entities, TNULL for those not playing.
    void Unk7F10E480(APlayerEntity **a_ppOut);
    // The player with this controller.
    TUnk7F10E30CEntry *Unk7F10E30C(TUnk80135098Controller *a_pController);
    // The player closest to a_rcPosition; only those a human plays with
    // a_bHuman.
    APlayerEntity *Unk7F10E0E8(const TVector4 &a_rcPosition, TBOOL a_bHuman);
    // The entity of a character (its number in the level's data), or TNULL.
    APlayerEntity *Unk7F10E378(TINT a_iCharacter);
    APlayerEntity *Unk7F10E400(TINT a_iIndex);
    // The two players' entities, TNULL for one that isn't playing.
    void Unk7F10E410(APlayerEntity **a_ppOut);
    void Unk7F10E4EC(TINT a_iUnk);
    // A player closer to a_rcPosition than a_fRange (the last in the list).
    APlayerEntity *Unk7F10E1D4(const TVector4 &a_rcPosition, TFLOAT a_fRange, TBOOL a_bHuman);
    TVector4 Unk7F10EA28(APlayerEntity *a_pPlayer, APlayerEntity *a_pFollower);
    // The index of the player with this entity.
    TINT Unk7F10EB48(void *a_pEntity);
    // The player who isn't the main one, or -1.
    TINT GetOtherPlayer();
    void Unk7F10EBF4();
    TBOOL Unk7F10EC08();
    void Unk7F10EC9C();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

private:
    void Unk7F10E8CC(TFLOAT a_fDeltaTime);
    void Unk7F10E950();

public:
    static TUnk8013558C *ms_pSingleton __asm__("lbl_8013558C");

    Players m_oUnk04;                    // 0x4: the players
    T2DList<TUnk7F10E30CEntry> m_oUnk1C; // 0x1C: the unused ones
    Characters m_oUnk24;                 // 0x24: the characters
    TBOOL m_bUnk3C;                                // 0x3C: all are dead
    TFLOAT m_fUnk40;                               // 0x40: until the level starts again
    TFLOAT m_fUnk44;                               // 0x44
    TINT m_iUnk48;                                 // 0x48
    TINT m_iUnk4C;                                 // 0x4C
    TINT m_iUnk50;                                 // 0x50: the main player's index
};

inline TUnk7F10E30CEntry *TUnk8013558C::GetPlayer(TINT a_iOther)
{
    return Unk7F10E2B8(a_iOther == 0 ? m_iUnk50 : GetOtherPlayer());
}

extern TUnk8013558C *lbl_8013558C __asm__("lbl_8013558C");

#endif
