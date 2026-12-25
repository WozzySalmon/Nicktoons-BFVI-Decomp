// Unit 0x7F0B070C-0x7F0B0C54: ACostumeManager, the costumes that can be bought.
#include <new>
#include "game/AApplication.h"
#include "game/APickupData.h"
#include "game/APickupManager.h"
#include "game/ASaveFile.h"
#include "game/ACostumeManager.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "game/APickupTypes.h"

ACostumeManager *ACostumeManager::ms_pSingleton = TNULL;

ACostumeManager::ACostumeManager()
{
    m_bFree = TFALSE;
    m_aEntries[COSTUME_Danny].m_szModel = "danny.trb";
    m_aEntries[COSTUME_Danny].m_szSuitModel = "";
    m_aEntries[COSTUME_Danny].m_szCostume = "danny_bonus.trb";
    m_aEntries[COSTUME_Danny].m_iPickupType = PICKUPTYPE_Cogs;
    m_aEntries[COSTUME_Bob].m_szModel = "bob.trb";
    m_aEntries[COSTUME_Bob].m_szTurretModel = "bobsquirt.trb";
    m_aEntries[COSTUME_Bob].m_szTurretCostume = "bobsquirtbonus.trb";
    m_aEntries[COSTUME_Bob].m_szCostume = "bobbonus.trb";
    m_aEntries[COSTUME_Bob].m_iPickupType = PICKUPTYPE_Shell;
    m_aEntries[COSTUME_Patrick].m_szModel = "patrick.trb";
    m_aEntries[COSTUME_Patrick].m_szCostume = "patrickbonus.trb";
    m_aEntries[COSTUME_Sandy].m_szModel = "sandy.trb";
    m_aEntries[COSTUME_Sandy].m_szSuitModel = "sandy_diving.trb";
    m_aEntries[COSTUME_Sandy].m_szCostume = "sandybonus.trb";
    m_aEntries[COSTUME_Sandy].m_iPickupType = PICKUPTYPE_ParrotFeather;
    m_aEntries[COSTUME_Timmy].m_szModel = "timmy.trb";
    m_aEntries[COSTUME_Danny].m_szTurretModel = "";
    m_aEntries[COSTUME_Danny].m_szTurretCostume = "";
    m_aEntries[COSTUME_Danny].m_bSuit = 0;
    m_aEntries[COSTUME_Bob].m_szSuitModel = "";
    m_aEntries[COSTUME_Bob].m_bSuit = 0;
    m_aEntries[COSTUME_Patrick].m_szSuitModel = "";
    m_aEntries[COSTUME_Patrick].m_szTurretModel = "";
    m_aEntries[COSTUME_Patrick].m_szTurretCostume = "";
    m_aEntries[COSTUME_Patrick].m_iPickupType = PICKUPTYPE_BoarTusks;
    m_aEntries[COSTUME_Patrick].m_bSuit = 0;
    m_aEntries[COSTUME_Sandy].m_szTurretModel = "";
    m_aEntries[COSTUME_Sandy].m_szTurretCostume = "";
    m_aEntries[COSTUME_Sandy].m_bSuit = 0;
    m_aEntries[COSTUME_Timmy].m_szSuitModel = "";
    m_aEntries[COSTUME_Timmy].m_szTurretModel = "";
    m_aEntries[COSTUME_Timmy].m_szTurretCostume = "";
    m_aEntries[COSTUME_Timmy].m_szCostume = "timmybonus.trb";
    m_aEntries[COSTUME_Timmy].m_iPickupType = PICKUPTYPE_AlienFruit;
    m_aEntries[COSTUME_Sam].m_szModel = "samantha.trb";
    m_aEntries[COSTUME_Timmy].m_bSuit = 0;
    m_aEntries[COSTUME_Sam].m_szSuitModel = "";
    m_aEntries[COSTUME_Sam].m_szTurretModel = "";
    m_aEntries[COSTUME_Sam].m_szTurretCostume = "";
    m_aEntries[COSTUME_Sam].m_szCostume = "sambonus.trb";
    m_aEntries[COSTUME_Sam].m_iPickupType = PICKUPTYPE_Statuette;
    m_aEntries[COSTUME_Sam].m_bSuit = 0;
}

ACostumeManager::~ACostumeManager() {}

TBOOL ACostumeManager::IsWorn(TINT a_iCostume)
{
    return (g_oTheApp.m_pCurrentGame->m_uiCostumes >> a_iCostume) & 1;
}

void ACostumeManager::SetWorn(TINT a_iCostume, TBOOL a_bValue)
{
    if (a_bValue == 1) {
        g_oTheApp.m_pCurrentGame->m_uiCostumes |= (1 << a_iCostume);
    } else {
        g_oTheApp.m_pCurrentGame->m_uiCostumes &= ~(1 << a_iCostume);
    }
}

TBOOL ACostumeManager::CanBuy(TINT a_iCostume)
{
    TBOOL bResult = TFALSE;
    TINT iA = GetCount(a_iCostume);
    TINT iB = GetPrice(a_iCostume);
    if (iA >= iB || m_bFree != 0)
        bResult = TTRUE;
    return bResult;
}

TINT ACostumeManager::GetCount(TINT a_iCostume)
{
    return APickupManager::ms_pSingleton->GetCount(m_aEntries[a_iCostume].m_iPickupType);
}

TINT ACostumeManager::GetPrice(TINT a_iCostume)
{
    return APickupData::ms_pSingleton->GetPrice(m_aEntries[a_iCostume].m_iPickupType, 3);
}

TINT ACostumeManager::GetPickupType(TINT a_iCostume)
{
    return m_aEntries[a_iCostume].m_iPickupType;
}

TINT ACostumeManager::FindByPickupType(TINT a_iType)
{
    for (TINT i = 0; i < NUM_COSTUMES; i++) {
        if (m_aEntries[i].m_iPickupType == a_iType)
            return i;
    }
    return -1;
}

// Is a_szModel used now? Of a costume's models that is the one without it or
// the one with it.
TBOOL ACostumeManager::IsModelUsed(const TCHAR *a_szModel)
{
    Entry *pEntry = &m_aEntries[0];
    for (TINT i = 0; i < NUM_COSTUMES; i++, pEntry++) {
        if (TStringManager::String8CompareNoCase(a_szModel, pEntry->m_szModel, -1) == 0)
            return IsWorn(i) == TFALSE;
        if (TStringManager::String8CompareNoCase(a_szModel, pEntry->m_szSuitModel, -1) == 0) {
            pEntry->m_bSuit = 1;
            return IsWorn(i) == TFALSE;
        }
        if (TStringManager::String8CompareNoCase(a_szModel, pEntry->m_szCostume, -1) == 0)
            return IsWorn(i) == TTRUE;
        if (TStringManager::String8CompareNoCase(a_szModel, pEntry->m_szTurretModel, -1) == 0)
            return IsWorn(i) == TFALSE;
        if (TStringManager::String8CompareNoCase(a_szModel, pEntry->m_szTurretCostume, -1) == 0)
            return IsWorn(i) == TTRUE;
    }
    return TTRUE;
}

const TCHAR *ACostumeManager::GetBaseModel(const TCHAR *a_szPath)
{
    const TCHAR *szName = GetFileName(a_szPath);
    Entry *pEntry = &m_aEntries[0];
    for (TINT i = 0; i < NUM_COSTUMES; i++, pEntry++) {
        if (TStringManager::String8CompareNoCase(szName, pEntry->m_szCostume, -1) == 0)
            return pEntry->m_bSuit != 0 ? pEntry->m_szSuitModel : pEntry->m_szModel;
        if (TStringManager::String8CompareNoCase(szName, pEntry->m_szTurretCostume, -1) == 0)
            return pEntry->m_szTurretModel;
    }
    return szName;
}

const TCHAR *ACostumeManager::GetFileName(const TCHAR *a_szPath)
{
    TINT i = TStringManager::String8Length(a_szPath);
    i--;
    TBOOL bFound = TFALSE;
    while (i >= 0) {
        if (a_szPath[i] == '/' || a_szPath[i] == '\\') {
            bFound = TTRUE;
            break;
        }
        i--;
    }
    if (bFound)
        return a_szPath + (i + 1);
    return a_szPath;
}

void ACostumeManager::Save()
{
    g_oTheApp.m_pSaveFile->m_pData->GetSlot(g_oTheApp.m_iIndex).m_oGame.m_uiCostumes = g_oTheApp.m_pCurrentGame->m_uiCostumes;
}
