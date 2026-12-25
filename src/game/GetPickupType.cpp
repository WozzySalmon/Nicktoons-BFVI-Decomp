// Unit 0x7F13CB74-0x7F13CE1C: turns the name of a pickup type into its number.
#include <new>
#include "toshi/TStringManager.h"
#include "game/APickupTypes.h"

TINT GetPickupType(const TCHAR *a_szName)
{
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_BoarTusks", -1) == 0)
        return PICKUPTYPE_BoarTusks;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_BoarTusksGolden", -1) == 0)
        return PICKUPTYPE_BoarTusksGolden;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_AlienFruit", -1) == 0)
        return PICKUPTYPE_AlienFruit;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_AlienFruitGolden", -1) == 0)
        return PICKUPTYPE_AlienFruitGolden;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_Statuette", -1) == 0)
        return PICKUPTYPE_Statuette;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_StatuetteGolden", -1) == 0)
        return PICKUPTYPE_StatuetteGolden;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_Crystal", -1) == 0)
        return PICKUPTYPE_Crystal;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_CrystalGolden", -1) == 0)
        return PICKUPTYPE_CrystalGolden;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_Cogs", -1) == 0)
        return PICKUPTYPE_Cogs;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_CogsGolden", -1) == 0)
        return PICKUPTYPE_CogsGolden;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_Shell", -1) == 0)
        return PICKUPTYPE_Shell;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_ShellGolden", -1) == 0)
        return PICKUPTYPE_ShellGolden;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_Health", -1) == 0)
        return PICKUPTYPE_Health;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_Ammo", -1) == 0)
        return PICKUPTYPE_Ammo;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_SpeedBoost", -1) == 0)
        return PICKUPTYPE_SpeedBoost;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_DamageBoost", -1) == 0)
        return PICKUPTYPE_DamageBoost;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_Invulnerability", -1) == 0)
        return PICKUPTYPE_Invulnerability;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_SamPowerSuit", -1) == 0)
        return PICKUPTYPE_SamPowerSuit;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_BonusLevel", -1) == 0)
        return PICKUPTYPE_BonusLevel;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_BonusLevelTime", -1) == 0)
        return PICKUPTYPE_BonusLevelTime;
    return PICKUPTYPE_None;
}
