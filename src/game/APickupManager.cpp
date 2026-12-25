// APickupManager, what the players have collected and the spin of the pickups.
#include <new>
#include "toshi/TEmptyName.h"
#include "game/AApplication.h"
#include "game/ASaveFile.h"
#include "game/APickupData.h"
#include "game/APickupManager.h"
#include "game/ACostumeManager.h"
#include "game/AMessageBox.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "toshi/TMathConstants.h"

APickupManager *APickupManager::ms_pSingleton = TNULL;


APickupManager::APickupManager()
{
    TFLOAT fStep = g_fTwoPi * 0.25f;
    TFLOAT fAngle = 0.0f;
    for (TINT i = 0; i < ROTATION_COUNT; i++) {
        m_aRotations[i] = TMatrix44::IDENTITY;
        m_aRotations[i].RotateY2(fAngle);
        m_aRotations2[i] = TMatrix44::IDENTITY;
        m_aRotations2[i].RotateY2(fAngle);
        fAngle += fStep;
    }
    ClearCounts();
    ClearDemolitionCounts();
}

APickupManager::~APickupManager()
{
}

void APickupManager::LoadCounts()
{
    ASavedGame *pOther = g_oTheApp.m_pCurrentGame;
    for (TINT i = 0; i < NUM_PICKUP_TYPES; i++) {
        for (TINT j = 0; j < NUM_PLAYERS; j++)
            m_aaiCounts[i][j] = pOther->m_aaiCounts[i][j];
    }
}

void APickupManager::SaveCounts(ASavedGame *a_pOther)
{
    if (a_pOther == TNULL)
        a_pOther = g_oTheApp.m_pCurrentGame;
    for (TINT i = 0; i < NUM_PICKUP_TYPES; i++) {
        for (TINT j = 0; j < NUM_PLAYERS; j++)
            a_pOther->m_aaiCounts[i][j] = m_aaiCounts[i][j];
    }
}

void APickupManager::ClearCounts()
{
    TUtil::MemClear(m_aaiCounts, sizeof(m_aaiCounts));
}

void APickupManager::ClearLevelCounts()
{
    TUtil::MemClear(m_aaiLevelCounts, sizeof(m_aaiLevelCounts));
}

void APickupManager::LoadDemolitionCounts()
{
    ASavedGame *pOther = g_oTheApp.m_pCurrentGame;
    for (TINT i = 0; i < 4; i++) {
        m_au16DemolitionCounts[i] = pOther->m_au16DemolitionCounts[i];
    }
}

void APickupManager::SaveDemolitionCounts(ASavedGame *a_pOther)
{
    if (a_pOther == TNULL) {
        a_pOther = g_oTheApp.m_pCurrentGame;
    }
    for (TINT i = 0; i < 4; i++) {
        a_pOther->m_au16DemolitionCounts[i] = m_au16DemolitionCounts[i];
    }
}

void APickupManager::ClearDemolitionCounts()
{
    TUtil::MemClear(m_au16DemolitionCounts, sizeof(m_au16DemolitionCounts));
}

void APickupManager::AddDemolition(TINT a_iIndex)
{
    m_au16DemolitionCounts[a_iIndex]++;
}

TINT APickupManager::GetDemolitionCount(TINT a_iIndex)
{
    return m_au16DemolitionCounts[a_iIndex];
}

void APickupManager::AddPickups(TINT a_iType, TINT a_iPlayer, TINT a_iCount)
{
    m_aaiCounts[a_iType][a_iPlayer] += a_iCount;
    m_aaiLevelCounts[a_iType][a_iPlayer] += a_iCount;
    CheckUnlock(a_iType);
}

void APickupManager::CheckUnlock(TINT a_iType)
{
    if (GetCount(a_iType) != APickupData::ms_pSingleton->m_pData->m_iUnlockCount)
        return;
    TINT iLeft = APickupData::ms_pSingleton->GetPrice(a_iType, 3) - GetCount(a_iType);
    if (iLeft > 0) {
        TINT iEntry = ACostumeManager::ms_pSingleton->FindByPickupType(a_iType);
        if (iEntry != -1 && !ACostumeManager::ms_pSingleton->CanBuy(iEntry))
            AMessageBox::ms_pSingleton->ShowCost(iLeft, a_iType, iEntry);
    }
}

TINT APickupManager::GetCount(TINT a_iType)
{
    TINT iCount = 0;
    for (TINT i = 0; i < NUM_PLAYERS; i++) {
        iCount += m_aaiCounts[a_iType][i];
        iCount += m_aaiCounts[a_iType + 1][i] * 5;
    }
    return TMath::Min(999, iCount);
}

TINT APickupManager::GetLevelCount(TINT a_iType, TINT a_iPlayer)
{
    return TMath::Min(999, m_aaiLevelCounts[a_iType][a_iPlayer] + m_aaiLevelCounts[a_iType + 1][a_iPlayer] * 5);
}

void APickupManager::Update(TFLOAT a_fDeltaTime)
{
    UpdateRotations(a_fDeltaTime);
}

void APickupManager::UpdateRotations(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < ROTATION_COUNT; i++) {
        m_aRotations[i].RotateY2(a_fDeltaTime);
        m_aRotations2[i].RotateY2(-a_fDeltaTime);
    }
}

// Left out by the linker; their constants are still there.
static TSTRIPPED const TWCHAR *APickupManager_Stripped() { return TS16_LITERAL("\000%\000d\000"); }
static TSTRIPPED TFLOAT APickupManager_Stripped2() { return 2.0f; }
