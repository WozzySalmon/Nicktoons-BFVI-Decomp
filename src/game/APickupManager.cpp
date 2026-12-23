// APickupManager, what the players have collected and the spin of the pickups.
#include <new>
#include "game/APickupData.h"
#include "game/APickupManager.h"
#include "game/TUnk7F0B070C.h"
#include "game/TUnk80135248.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"

// The game that is saved.
class TUnk800AD588 {
public:
    TUINT8 m_aUnk[0x1c];
    TINT m_aaiCounts[APickupManager::NUM_PICKUP_TYPES][APickupManager::NUM_PLAYERS]; // 0x1C
    TUINT16 m_au16UnkCC[4];
};

extern TUnk800AD588 *lbl_800AD588[] __asm__("lbl_800AD588");
extern const TFLOAT g_fTwoPi __asm__("lbl_80136CB4");

// Left out by the linker; its string is still there.
static TSTRIPPED const TCHAR *APickupManager_Stripped0() { return ""; }

APickupManager::APickupManager()
{
    TFLOAT fStep = g_fTwoPi * 0.25f;
    TFLOAT fAngle = 0.0f;
    for (TINT i = 0; i < ROTATION_COUNT; i++) {
        m_aRotations[i] = TMatrix44::IDENTITY;
        m_aRotations[i].Unk7F2932B8(fAngle);
        m_aRotations2[i] = TMatrix44::IDENTITY;
        m_aRotations2[i].Unk7F2932B8(fAngle);
        fAngle += fStep;
    }
    ClearCounts();
    Unk7F13BA24();
}

APickupManager::~APickupManager()
{
}

void APickupManager::LoadCounts()
{
    TUnk800AD588 *pOther = lbl_800AD588[0];
    for (TINT i = 0; i < NUM_PICKUP_TYPES; i++) {
        for (TINT j = 0; j < NUM_PLAYERS; j++)
            m_aaiCounts[i][j] = pOther->m_aaiCounts[i][j];
    }
}

void APickupManager::SaveCounts(TUnk800AD588 *a_pOther)
{
    if (a_pOther == TNULL)
        a_pOther = lbl_800AD588[0];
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

void APickupManager::Unk7F13B9BC()
{
    TUnk800AD588 *pOther = lbl_800AD588[0];
    for (TINT i = 0; i < 4; i++) {
        m_au16Unk370[i] = pOther->m_au16UnkCC[i];
    }
}

void APickupManager::Unk7F13B9EC(TUnk800AD588 *a_pOther)
{
    if (a_pOther == TNULL) {
        a_pOther = lbl_800AD588[0];
    }
    for (TINT i = 0; i < 4; i++) {
        a_pOther->m_au16UnkCC[i] = m_au16Unk370[i];
    }
}

void APickupManager::Unk7F13BA24()
{
    TUtil::MemClear(m_au16Unk370, sizeof(m_au16Unk370));
}

void APickupManager::Unk7F13BA4C(TINT a_iIndex)
{
    m_au16Unk370[a_iIndex]++;
}

TUINT16 APickupManager::Unk7F13BA64(TINT a_iIndex)
{
    return m_au16Unk370[a_iIndex];
}

void APickupManager::AddPickups(TINT a_iType, TINT a_iPlayer, TINT a_iCount)
{
    m_aaiCounts[a_iType][a_iPlayer] += a_iCount;
    m_aaiLevelCounts[a_iType][a_iPlayer] += a_iCount;
    CheckUnlock(a_iType);
}

void APickupManager::CheckUnlock(TINT a_iType)
{
    if (GetCount(a_iType) != lbl_801355B4->m_pData->m_iUnkA0)
        return;
    TINT iLeft = lbl_801355B4->GetPrice(a_iType, 3) - GetCount(a_iType);
    if (iLeft > 0) {
        TINT iEntry = lbl_80135504->Unk7F0B09D0(a_iType);
        if (iEntry != -1 && !lbl_80135504->Unk7F0B08FC(iEntry))
            lbl_80135248->Unk7F076604(iLeft, a_iType, iEntry);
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
        m_aRotations[i].Unk7F2932B8(a_fDeltaTime);
        m_aRotations2[i].Unk7F2932B8(-a_fDeltaTime);
    }
}

// Left out by the linker; their constants are still there.
static TSTRIPPED const TWCHAR *APickupManager_Stripped() { return TS16_LITERAL("\000%\000d\000"); }
static TSTRIPPED TFLOAT APickupManager_Stripped2() { return 2.0f; }
