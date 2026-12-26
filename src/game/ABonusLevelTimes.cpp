// The times of a bonus level.
#include <new>
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "toshi/T2GUITextureSectionManager.h"
#include "game/ABonusLevelRounds.h"
#include "game/GUIHelpers.h"
#include "game/ABonusGame.h"
#include "game/APlayerManager.h"
#include "game/AGUIManager.h"

ABonusLevelTimes::ABonusLevelTimes()
{
}

ABonusLevelTimes::~ABonusLevelTimes()
{
    m_oPicture.RemoveSelf();
    for (TINT i = 0; i < NUM_TIMES; i++)
        m_aTimes[i].RemoveSelf();
}

void ABonusLevelTimes::Init()
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    for (TINT i = 0; i < NUM_TIMES; i++) {
        TFLOAT fX, fY;
        GetPosition(i, fX, fY);
        m_aTimes[i].m_oTransform.SetTranslation(fX, fY);
        m_aTimes[i].SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_MIDDLECENTER);
    }
    SetElementScale(&m_aTimes[TIME_Now], pData->m_fBonusTimesScale);
    SetElementScale(&m_aTimes[TIME_ToBeat], pData->m_fTimeToBeatScale);
    m_aTimes[TIME_Now].SetStyle(&AGUIManager::ms_pSingleton->m_pData->m_oBonusTimeText);
    m_aTimes[TIME_ToBeat].SetStyle(&AGUIManager::ms_pSingleton->m_pData->m_oTimeToBeatText);
    m_oPicture.SetMaterial(T2GUITextureSectionManager::GetTextureSection(pData->m_szBonusTimesPicture), TTRUE);
    AddChildTail(&m_oPicture);
    TFLOAT fWidth, fHeight;
    m_oPicture.GetDimensions(fWidth, fHeight);
    SetDimensions(fWidth, fHeight);
    m_oPicture.SetColour(PackColour(pData->m_afBonusTimesColour[0], pData->m_afBonusTimesColour[1], pData->m_afBonusTimesColour[2], 1.0f));
}

void ABonusLevelTimes::ShowTimes()
{
    for (TINT i = 0; i < NUM_TIMES; i++)
        m_aTimes[i].RemoveSelf();
    if (APlayerManager::ms_pSingleton->m_oPlayers.Size() > 1 && ABonusGame::ms_pSingleton->m_iPlayer == 1) {
        m_aTimes[TIME_ToBeat].SetTime(ABonusGame::ms_pSingleton->GetTime(0, ABonusGame::ms_pSingleton->m_iRound));
        AddChildTail(&m_aTimes[TIME_ToBeat]);
    }
    AddChildTail(&m_aTimes[TIME_Now]);
}

void ABonusLevelTimes::GetPosition(TINT a_iTime, TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    const TVector2 *pPositions = AGUIManager::ms_pSingleton->m_pData->m_avBonusTimes;
    a_rfX = pPositions[a_iTime].x;
    a_rfY = pPositions[a_iTime].y;
}

void ABonusLevelTimes::Tick(TFLOAT a_fDeltaTime)
{
    m_aTimes[TIME_Now].SetTime(ABonusGame::ms_pSingleton->m_fTime);
    T2GUIElement::Tick(a_fDeltaTime);
}
