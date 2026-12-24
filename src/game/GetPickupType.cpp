// Unit 0x7F13CB74-0x7F13CE1C: turns the name of a pickup type into its number.
#include <new>
#include "toshi/TStringManager.h"

TINT GetPickupType(const TCHAR *a_szName)
{
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_BoarTusks", -1) == 0)
        return 0;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_BoarTusksGolden", -1) == 0)
        return 1;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_AlienFruit", -1) == 0)
        return 4;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_AlienFruitGolden", -1) == 0)
        return 5;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_Statuette", -1) == 0)
        return 6;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_StatuetteGolden", -1) == 0)
        return 7;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_Crystal", -1) == 0)
        return 8;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_CrystalGolden", -1) == 0)
        return 9;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_Cogs", -1) == 0)
        return 10;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_CogsGolden", -1) == 0)
        return 11;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_Shell", -1) == 0)
        return 12;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_ShellGolden", -1) == 0)
        return 13;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_Health", -1) == 0)
        return 14;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_Ammo", -1) == 0)
        return 15;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_SpeedBoost", -1) == 0)
        return 16;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_DamageBoost", -1) == 0)
        return 17;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_Invulnerability", -1) == 0)
        return 18;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_SamPowerSuit", -1) == 0)
        return 19;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_BonusLevel", -1) == 0)
        return 20;
    if (TStringManager::String8Compare(a_szName, "PICKUPTYPE_BonusLevelTime", -1) == 0)
        return 21;
    return 23;
}
