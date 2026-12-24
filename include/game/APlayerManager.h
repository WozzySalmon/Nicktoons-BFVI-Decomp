#ifndef GAME_APLAYERMANAGER_H
#define GAME_APLAYERMANAGER_H

#include "toshi/Defines.h"
#include "game/APlayer.h"
#include "game/AInputManager2.h"
#include "game/TStaticSingleton.h"
#include "toshi/T2DList.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TVector4.h"

class APlayerEntity;

// The players (0x54 bytes), kept in lbl_8013558C. Code in
// game/APlayerManager.cpp.
class APlayerManager : public TStaticSingleton<APlayerManager> {
public:
    typedef T2DynamicVector<APlayerEntity *> Characters;
    typedef Characters::Iterator CharacterIterator;
    typedef T2DynamicVector<APlayer *> Players;

    enum {
        MAX_PLAYERS = 2,
        MAX_CHARACTERS = 4
    };

    APlayerManager();
    ~APlayerManager();

    void Update(TFLOAT a_fDeltaTime);

    // Puts a character in the list, sorted by its number.
    void AddCharacter(APlayerEntity *a_pCharacter);
    // Teleports the characters there, each a bit apart.
    void SetPosition(const TVector4 &a_rcPosition);
    void TeleportToStart();
    // Gives the characters to the controllers there are.
    void AssignCharacters();
    void AddPlayer(TINT a_iPlayer, const AInputDeviceHandle &a_rcController);
    // Forgets the characters.
    void ClearCharacters();
    // Whether one of the players has this controller.
    TBOOL HasController(const AInputDeviceHandle &a_rcController);
    // A character without a player, or TNULL.
    APlayerEntity *GetFreeCharacter();
    // Gives a player another character.
    void ChangeCharacter(APlayerEntity *a_pFrom, APlayerEntity *a_pTo);
    void ReplaceCharacter(APlayerEntity *a_pOld, APlayerEntity *a_pNew);
    void RemovePlayer(APlayerEntity *a_pCharacter);
    void RemoveAllPlayers();

    APlayer *GetPlayerAt(TINT a_iPlayer);
    // The main player, or the other one.
    APlayer *GetPlayer(TINT a_iOther) TSTRIPPED;
    // The players' entities, TNULL for those not playing.
    void GetCharacters(APlayerEntity **a_ppOut);
    // The player with this controller.
    APlayer *FindPlayer(AInputDeviceHandle *a_pController);
    // The player closest to a_rcPosition; only those a human plays with
    // a_bHuman.
    APlayerEntity *GetClosestCharacter(const TVector4 &a_rcPosition, TBOOL a_bHuman);
    // The entity of a character (its number in the level's data), or TNULL.
    APlayerEntity *FindCharacter(TINT a_iCharacter);
    APlayerEntity *GetCharacterAt(TINT a_iIndex);
    // The two players' entities, TNULL for one that isn't playing.
    void GetPlayerEntities(APlayerEntity **a_ppOut);
    void SetTrapped(TINT a_iUnk);
    // A player closer to a_rcPosition than a_fRange (the last in the list).
    APlayerEntity *GetCharacterInRange(const TVector4 &a_rcPosition, TFLOAT a_fRange, TBOOL a_bHuman);
    TVector4 GetFollowPosition(APlayerEntity *a_pPlayer, APlayerEntity *a_pFollower);
    // The index of the player with this entity.
    TINT GetPlayerIndex(void *a_pEntity);
    // The player who isn't the main one, or -1.
    TINT GetOtherPlayer();
    void SwapPlayers();
    TBOOL Unk7F10EC08();
    void MarkButtonsUsed();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

private:
    void UpdateNearNodes(TFLOAT a_fDeltaTime);
    void UpdateNextEnvironment();

public:
    static APlayerManager *ms_pSingleton __asm__("lbl_8013558C");

    Players m_oPlayers;                    // 0x4: the players
    T2DList<APlayer> m_oUnusedPlayers; // 0x1C: the unused ones
    Characters m_oCharacters;                 // 0x24: the characters
    TBOOL m_bAllDead;                                // 0x3C: all are dead
    TFLOAT m_fRestartTime;                               // 0x40: until the level starts again
    TFLOAT m_fNearNodesTime;                               // 0x44
    TINT m_iNearNodesPlayer;                                 // 0x48
    TINT m_iLastEnvironment;                                 // 0x4C
    TINT m_iMainPlayer;                                 // 0x50: the main player's index
};

inline APlayer *APlayerManager::GetPlayer(TINT a_iOther)
{
    return GetPlayerAt(a_iOther == 0 ? m_iMainPlayer : GetOtherPlayer());
}

extern APlayerManager *lbl_8013558C __asm__("lbl_8013558C");

#endif
