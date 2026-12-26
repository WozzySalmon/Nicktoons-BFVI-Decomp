// Unit 0x7F0A7938-0x7F0A7C28: ASavedGame, one game's progress in a save file.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "toshi/TVector2.h"
#include "toshi/TVector4.h"
#include "game/AVibrationManager.h"
#include "game/SaveLoad.h"
#include "toshi/TVector4.h"
#include "game/ASaveFile.h"

ABonusLevelRecord::ABonusLevelRecord()
{
    Reset();
}

void ABonusLevelRecord::Reset()
{
    m_fBestTime = -1.0f;
    m_iUnused4 = 0;
    m_iUnused6 = 0;
    m_iFound = 0;
}

TBOOL ABonusLevelRecord::IsValid()
{
    if (m_fBestTime < 0.0f && m_fBestTime != -1.0f)
        return TFALSE;
    if (m_iUnused4 < 0)
        return TFALSE;
    return m_iUnused6 >= 0;
}

AGameProgress::AGameProgress()
{
    Clear();
}

void AGameProgress::Clear()
{
    m_iEvent = -1;
    m_iLevel = -1;
    m_iLevelsDone = 0;
    m_iEventsDone1 = 0;
    m_iEventsDone2 = 0;
    m_iSubQuestEvents1 = 0;
    m_iSubQuestEvents2 = 0;
}

TBOOL AGameProgress::IsSet()
{
    if (m_iEvent < 0)
        return TFALSE;
    return m_iLevel >= 0;
}

ASavedGame::ASavedGame()
{
    Reset();
}

void ASavedGame::Reset()
{
    Clear();
    for (TINT i = 0; i < 9; i++)
        m_aoBonusRecords[i].Reset();
    for (TINT i = 0; i < 13; i++)
        m_auiLosses[i] = 0;
    m_uiCostumes = 0;
    TUtil::MemClear(m_aaiCounts, sizeof(m_aaiCounts));
    TUtil::MemClear(m_au16DemolitionCounts, sizeof(m_au16DemolitionCounts));
    m_iTerrainGroup = 0;
}

TBOOL ASavedGame::IsValid()
{
    if (!IsSet())
        return TFALSE;

    for (TINT i = 0; i < 22; i++) {
        for (TINT j = 0; j < 2; j++) {
            if (m_aaiCounts[0][i * 2 + j] < 0)
                return TFALSE;
        }
    }

    if (m_iTerrainGroup < 0)
        return TFALSE;

    for (TINT i = 0; i < 13; i++) {
        if (m_auiLosses[i] > 4)
            return TFALSE;
    }

    for (TINT i = 0; i < 9; i++) {
        if (!m_aoBonusRecords[i].IsValid())
            return TFALSE;
    }

    return m_uiCostumes <= 0x3F;
}
