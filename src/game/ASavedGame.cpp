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
    m_fUnk0 = -1.0f;
    m_iUnk4 = 0;
    m_iUnk6 = 0;
    m_iUnk8 = 0;
}

TBOOL ABonusLevelRecord::IsValid()
{
    if (m_fUnk0 < 0.0f && m_fUnk0 != -1.0f)
        return TFALSE;
    if (m_iUnk4 < 0)
        return TFALSE;
    return m_iUnk6 >= 0;
}

AGameProgress::AGameProgress()
{
    Clear();
}

void AGameProgress::Clear()
{
    m_iEvent = -1;
    m_iLevel = -1;
    m_iUnk8 = 0;
    m_iUnkC = 0;
    m_iUnk10 = 0;
    m_iUnk14 = 0;
    m_iUnk18 = 0;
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
        m_auiUnkD8[i] = 0;
    m_uiUnk154 = 0;
    TUtil::MemClear(m_aaiCounts, sizeof(m_aaiCounts));
    TUtil::MemClear(m_au16DemolitionCounts, sizeof(m_au16DemolitionCounts));
    m_iUnkD4 = 0;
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

    if (m_iUnkD4 < 0)
        return TFALSE;

    for (TINT i = 0; i < 13; i++) {
        if (m_auiUnkD8[i] > 4)
            return TFALSE;
    }

    for (TINT i = 0; i < 9; i++) {
        if (!m_aoBonusRecords[i].IsValid())
            return TFALSE;
    }

    return m_uiUnk154 <= 0x3F;
}
