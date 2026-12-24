// The times of a bonus level.
#include <new>
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ABonusLevelRounds.h"
#include "game/TUnk7F0665A4.h"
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
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pUnk58;
    for (TINT i = 0; i < NUM_TIMES; i++) {
        TFLOAT fX, fY;
        GetPosition(i, fX, fY);
        m_aTimes[i].m_oTransform.SetTranslation(fX, fY);
        m_aTimes[i].SetAnchors(1, 4);
    }
    SetElementScale(&m_aTimes[TIME_Now], pData->m_fUnk9A8);
    SetElementScale(&m_aTimes[TIME_ToBeat], pData->m_fUnk9AC);
    m_aTimes[TIME_Now].SetStyle(&AGUIManager::ms_pSingleton->m_pUnk58->m_oUnkDC);
    m_aTimes[TIME_ToBeat].SetStyle(&AGUIManager::ms_pSingleton->m_pUnk58->m_oUnkF4);
    m_oPicture.SetMaterial(T2GUITextureSectionManager::GetTextureSection(pData->m_szUnk9A4), TTRUE);
    AddChildTail(&m_oPicture);
    TFLOAT fWidth, fHeight;
    m_oPicture.GetDimensions(fWidth, fHeight);
    SetDimensions(fWidth, fHeight);
    m_oPicture.SetColour(PackColour(pData->m_afUnk9B8[0], pData->m_afUnk9B8[1], pData->m_afUnk9B8[2], 1.0f));
}

void ABonusLevelTimes::ShowTimes()
{
    for (TINT i = 0; i < NUM_TIMES; i++)
        m_aTimes[i].RemoveSelf();
    if (lbl_8013558C->m_oUnk04.Size() > 1 && ABonusGame::ms_pSingleton->m_iPlayer == 1) {
        m_aTimes[TIME_ToBeat].SetTime(ABonusGame::ms_pSingleton->GetTime(0, ABonusGame::ms_pSingleton->m_iRound));
        AddChildTail(&m_aTimes[TIME_ToBeat]);
    }
    AddChildTail(&m_aTimes[TIME_Now]);
}

void ABonusLevelTimes::GetPosition(TINT a_iTime, TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    const TVector2 *pPositions = AGUIManager::ms_pSingleton->m_pUnk58->m_avUnk994;
    a_rfX = pPositions[a_iTime].x;
    a_rfY = pPositions[a_iTime].y;
}

void ABonusLevelTimes::Tick(TFLOAT a_fDeltaTime)
{
    m_aTimes[TIME_Now].SetTime(ABonusGame::ms_pSingleton->m_fTime);
    T2GUIElement::Tick(a_fDeltaTime);
}
