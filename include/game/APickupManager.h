#ifndef GAME_APICKUPMANAGER_H
#define GAME_APICKUPMANAGER_H

#include "toshi/TStaticSingleton.h"
#include "toshi/TMatrix44.h"

class ASavedGame;

// What the players have collected, and the spin of the pickups (OpenToshi's
// APickupManager has that): 0x390 bytes, the object at APickupManager::ms_pSingleton. Code in
// game/APickupManager.cpp.
class APickupManager : public TStaticSingleton<APickupManager> {
public:
    static APickupManager *ms_pSingleton;

    enum {
        ROTATION_COUNT = 4,
        NUM_PICKUP_TYPES = 22,
        NUM_PLAYERS = 2
    };

    APickupManager();
    virtual ~APickupManager();

    // Copy the counts from and to a_pOther (TNULL: the main saved game).
    void LoadCounts();
    void SaveCounts(ASavedGame *a_pOther);
    void ClearCounts();
    void ClearLevelCounts();
    void LoadDemolitionCounts();
    void SaveDemolitionCounts(ASavedGame *a_pOther);
    void ClearDemolitionCounts();
    void AddDemolition(TINT a_iIndex);
    TINT GetDemolitionCount(TINT a_iIndex);
    // A player got some of a type.
    void AddPickups(TINT a_iType, TINT a_iPlayer, TINT a_iCount);
    // Unlocks what enough of a type gives.
    void CheckUnlock(TINT a_iType);
    // How many of a type and the next one (worth 5) the players have, at most
    // 999.
    TINT GetCount(TINT a_iType);
    // The same of one player in this level.
    TINT GetLevelCount(TINT a_iType, TINT a_iPlayer);
    void Update(TFLOAT a_fDeltaTime);
    void UpdateRotations(TFLOAT a_fDeltaTime);

    // The spin of the pickups with this index (0-3).
    const TMatrix44 *GetRotation(TINT a_iIndex) const TSTRIPPED;

    TINT m_aaiCounts[NUM_PICKUP_TYPES][NUM_PLAYERS];      // 0x4
    TINT m_aaiLevelCounts[NUM_PICKUP_TYPES][NUM_PLAYERS]; // 0xB4
    TMatrix44 m_aRotations[ROTATION_COUNT];               // 0x170
    TMatrix44 m_aRotations2[ROTATION_COUNT];              // 0x270: the other way round
    TUINT16 m_au16DemolitionCounts[4];                              // 0x370
    TINT m_aiUnused378[2];                                // 0x378: something is here: the vtable comes after it
    // 0x380: vtable
};

inline const TMatrix44 *APickupManager::GetRotation(TINT a_iIndex) const { return &m_aRotations[a_iIndex]; }

#endif
