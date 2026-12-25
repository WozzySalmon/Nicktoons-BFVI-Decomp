#ifndef GAME_APICKUPTYPES_H
#define GAME_APICKUPTYPES_H

// The kinds of pickups. The names are the game's own: GetPickupType reads them
// from the level files (only the two feathers have none there).
enum PICKUPTYPE {
    PICKUPTYPE_BoarTusks,
    PICKUPTYPE_BoarTusksGolden,
    PICKUPTYPE_ParrotFeather,
    PICKUPTYPE_ParrotFeatherGolden,
    PICKUPTYPE_AlienFruit,
    PICKUPTYPE_AlienFruitGolden,
    PICKUPTYPE_Statuette,
    PICKUPTYPE_StatuetteGolden,
    PICKUPTYPE_Crystal,
    PICKUPTYPE_CrystalGolden,
    PICKUPTYPE_Cogs,
    PICKUPTYPE_CogsGolden,
    PICKUPTYPE_Shell,
    PICKUPTYPE_ShellGolden,
    PICKUPTYPE_Health,
    PICKUPTYPE_Ammo,
    PICKUPTYPE_SpeedBoost,
    PICKUPTYPE_DamageBoost,
    PICKUPTYPE_Invulnerability,
    PICKUPTYPE_SamPowerSuit,
    PICKUPTYPE_BonusLevel,
    PICKUPTYPE_BonusLevelTime,
    PICKUPTYPE_None = 23
};

#endif
