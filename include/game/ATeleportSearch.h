#ifndef GAME_ATELEPORTSEARCH_H
#define GAME_ATELEPORTSEARCH_H

#include "game/AAINetwork.h"
#include "toshi/TVector4.h"

class ABaseEntity;
class APlayerEntity;

// The search for a place the companion can teleport to, near the player and
// out of the camera's sight (Nicktoons Unite!'s ATeleportSearch), 0xFE0 bytes:
// tries a few candidates each time. The behaviour of game/APlayerBehaviour.cpp
// has one at 0x100. Code in game/ATeleportSearch.cpp.
class ATeleportSearch {
public:
    ATeleportSearch();
    ~ATeleportSearch();

    // Starts a search: the network nodes near a_rcPosition (at most
    // a_iMaxNodes within a_fRange) are the candidates.
    void StartSearch(const TVector4 &a_rcPosition, TINT a_iMaxNodes, TFLOAT a_fRange, APlayerEntity *a_pPlayer,
                     ABaseEntity *a_pEntity);
    // Ends the search.
    void EndSearch();
    // Tries the next candidates; TTRUE while there are more.
    TBOOL UpdateSearch();

    AAINetwork::ClosestNodes m_oNodes;                // 0x0: the candidates
    AAINetwork::ClosestNodes::Iterator m_itCandidate; // 0xFA4: the next one
    AAINode *m_pPlayerNode;                           // 0xFAC: the player's closest node
    APlayerEntity *m_pPlayer;                         // 0xFB0
    ABaseEntity *m_pEntity;                           // 0xFB4: who teleports
    TBOOL m_bActive;                                  // 0xFB8
    TBOOL m_bFound;                                   // 0xFBC
    TVector4 m_vPosition; // 0xFC0: the place found
    AAINode *m_pBestNode;                             // 0xFD0
    TFLOAT m_fBestCost;                               // 0xFD4
};

#endif
