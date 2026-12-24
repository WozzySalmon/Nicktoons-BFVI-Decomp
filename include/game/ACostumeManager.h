#ifndef GAME_ACOSTUMEMANAGER_H
#define GAME_ACOSTUMEMANAGER_H

#include "game/TStaticSingleton.h"

// The characters' costumes, which are bought with pickups (0xB0 bytes). Code
// in game/ACostumeManager.cpp.
class ACostumeManager : public TStaticSingleton<ACostumeManager> {
public:
    enum COSTUME {
        COSTUME_Bob,
        COSTUME_Danny,
        COSTUME_Patrick,
        COSTUME_Sandy,
        COSTUME_Sam,
        COSTUME_Timmy,
        NUM_COSTUMES
    };

    // The model files of a character, "" for those it doesn't have.
    struct Entry {
        const TCHAR *m_szModel;          // 0x00
        const TCHAR *m_szSuitModel;      // 0x04: in the diving suit
        const TCHAR *m_szCostume;        // 0x08
        const TCHAR *m_szTurretModel;    // 0x0C: SpongeBob as a turret
        const TCHAR *m_szTurretCostume;  // 0x10
        TINT m_iPickupType;              // 0x14: what it costs
        TBOOL m_bSuit;                   // 0x18: the suit's model is asked for
    };

    ACostumeManager();
    ~ACostumeManager();

    TBOOL IsWorn(TINT a_iCostume);
    void SetWorn(TINT a_iCostume, TBOOL a_bWorn);
    // Are there enough pickups for it?
    TBOOL CanBuy(TINT a_iCostume);
    TINT GetCount(TINT a_iCostume);
    TINT GetPrice(TINT a_iCostume);
    TINT GetPickupType(TINT a_iCostume);
    // The costume that costs this pickup, or -1.
    TINT FindByPickupType(TINT a_iType);
    // Is a model used now, or the other one of the character?
    TBOOL IsModelUsed(const TCHAR *a_szFile);
    // The model that a costume is for.
    const TCHAR *GetBaseModel(const TCHAR *a_szPath);
    const TCHAR *GetFileName(const TCHAR *a_szPath);
    // Keeps what is worn in the save file.
    void Save();

    static ACostumeManager *ms_pSingleton __asm__("lbl_80135504");

    TBOOL m_bFree;                   // 0x4: they cost nothing
    Entry m_aEntries[NUM_COSTUMES];  // 0x8
};

#endif
