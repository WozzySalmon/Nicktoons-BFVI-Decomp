#ifndef GAME_TUNK7F14A068_H
#define GAME_TUNK7F14A068_H

#include "game/AAINetwork.h"
#include "toshi/TVector4.h"

class ABaseEntity;
class APlayerEntity;

// The search for a place the companion can teleport to, near the player and
// out of the camera's sight (Nicktoons Unite!'s TUnk7F0B2034), 0xFE0 bytes:
// tries a few candidates each time. The behaviour of game/Unk7F165BF8.cpp
// has one at 0x100. Code in game/Unk7F14A068.cpp.
class TUnk7F14A068 {
public:
    TUnk7F14A068();
    ~TUnk7F14A068();

    // Starts a search: the network nodes near a_rcPosition (at most
    // a_iMaxNodes within a_fRange) are the candidates.
    void Unk7F14A0F8(const TVector4 &a_rcPosition, TINT a_iMaxNodes, APlayerEntity *a_pPlayer, TFLOAT a_fRange,
                     ABaseEntity *a_pEntity);
    // Ends the search.
    void Unk7F14A220();
    // Tries the next candidates; TTRUE while there are more.
    TBOOL Unk7F14A23C();

    AAINetwork::ClosestNodes m_oNodes;                // 0x0: the candidates
    AAINetwork::ClosestNodes::Iterator m_itCandidate; // 0xFA4: the next one
    AAINode *m_pPlayerNode;                           // 0xFAC: the player's closest node
    APlayerEntity *m_pPlayer;                         // 0xFB0
    ABaseEntity *m_pEntity;                           // 0xFB4: who teleports
    TBOOL m_bActive;                                  // 0xFB8
    TBOOL m_bFound;                                   // 0xFBC
    TVector4 m_vPosition __attribute__((aligned(16))); // 0xFC0: the place found
    AAINode *m_pBestNode;                             // 0xFD0
    TFLOAT m_fBestCost;                               // 0xFD4
};

#endif
