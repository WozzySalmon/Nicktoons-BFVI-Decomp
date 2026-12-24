#ifndef GAME_APICKUPDATA_H
#define GAME_APICKUPDATA_H

#include "game/TStaticSingleton.h"
#include "toshi/Defines.h"

class APickup;
class TTRB;

// What all pickups share (OpenToshi's), 0x18 bytes: their settings, and the
// ones that a level needs, made when it loads. The object at lbl_801355B4.
// Code in game/APickupData.cpp.
class APickupData : public TStaticSingleton<APickupData> {
public:
    static APickupData *ms_pSingleton __asm__("lbl_801355B4");

    enum {
        NUM_LEVELS = 23,
        NUM_PICKUP_TYPES = 22
    };

    // data/entities/Pickups/data.trb
    struct Data {
        // Of the pickups that things are bought with (0x14 bytes).
        struct Currency {
            const TCHAR *m_aszModels[2]; // 0x0: worth 1 and 5
            TINT m_aiPrices[3];          // 0x8
        };

        TFLOAT m_fUnk00;
        TFLOAT m_fRange;            // 0x4: how near a player has to come
        TFLOAT m_fAcceleration;     // 0x8
        TFLOAT m_fUnk0C;
        Currency m_aCurrencies[6];  // 0x10
        TINT m_aiFeatherPrices[3];  // 0x88
        TFLOAT m_fDamageFactor;
        TFLOAT m_fSpeedFactor;
        TFLOAT m_fDropDelay;        // 0x9C: until a dropped one looks for a player
        TINT m_iUnlockCount;              // 0xA0
    };

    APickupData();
    ~APickupData();

    // Makes the pickups of the level, and lets go of them.
    void CreatePickups();
    void FreePickups();
    // One of those that isn't in use, or TNULL.
    APickup *GetPickup(TINT a_iType);
    APickup *CreatePickup(TINT a_iType, TBOOL a_bUnk);
    void LoadData();
    void UnloadData();
    // The model of a pickup type.
    const TCHAR *GetModelName(TUINT8 a_uiType);
    // How many of a type things cost (1 to 3).
    TINT GetPrice(TINT a_iType, TINT a_iPrice);
    // Whether a level has pickups of a type.
    static TBOOL HasPickups(TINT a_iType, TINT a_iLevel);

    // How many of each type a level needs; the last row is for no level.
    static const TINT s_aaiNumPickups[NUM_LEVELS][NUM_PICKUP_TYPES];

    APickup **m_ppPickups; // 0x4: by type
    TINT m_iNumPickups;    // 0x8
    TTRB *m_pTRB;          // 0xC
    Data *m_pData;         // 0x10
    TINT m_iParticleEffect;         // 0x14: the particle effect a picked-up thing gives off
};

extern APickupData *lbl_801355B4 __asm__("lbl_801355B4");

#endif
