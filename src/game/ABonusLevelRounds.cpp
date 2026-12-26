// The rounds that a player has won.
#include <new>
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "toshi/T2GUITextureSectionManager.h"
#include "game/ABonusLevelRounds.h"
#include "game/GUIHelpers.h"
#include "game/AGUIManager.h"

ABonusLevelRounds::Round::Round()
    : m_fScale(1.0f), m_fGap(0.0f), m_bWon(TFALSE)
{
}

ABonusLevelRounds::ABonusLevelRounds()
{
}

ABonusLevelRounds::~ABonusLevelRounds()
{
    for (TINT i = 0; i < NUM_ROUNDS; i++) {
        m_aRounds[i].m_oPicture.RemoveSelf();
        m_aRounds[i].m_oArea.RemoveSelf();
    }
}

void ABonusLevelRounds::SetWon(TBOOL a_bWon1, TBOOL a_bWon2, TBOOL a_bWon3)
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    m_aRounds[0].m_bWon = a_bWon1;
    m_aRounds[1].m_bWon = a_bWon2;
    m_aRounds[2].m_bWon = a_bWon3;
    T2GUITextureSection *pWon = T2GUITextureSectionManager::GetTextureSection(pData->m_szRoundWonPicture);
    T2GUITextureSection *pNotWon = T2GUITextureSectionManager::GetTextureSection(pData->m_szRoundLostPicture);
    const AAnimatedValueSettings &rAnimation = GetAnimation();
    TFLOAT fWidth = 0.0f;
    TFLOAT fHeight = 0.0f;
    for (TINT i = 0; i < NUM_ROUNDS; i++) {
        T2GUITextureSection *pSection;
        if (m_aRounds[i].m_bWon == TTRUE) {
            pSection = pWon;
            SetElementScale(&m_aRounds[i].m_oPicture, 0.0f);
            m_aRounds[i].m_oPicture.StartScaling(rAnimation, &m_aRounds[i].m_oPicture);
            m_aRounds[i].m_oPicture.SetAnimFlag(AGUIText::ANIMFLAG_Scales, TTRUE);
            m_aRounds[i].m_oPicture.m_uiAnimFlags |= AGUIText::ANIMFLAG_Animated;
        } else {
            pSection = pNotWon;
        }
        m_aRounds[i].m_oPicture.SetMaterial(pSection, TTRUE);
        m_aRounds[i].m_oPicture.GetDimensions(fWidth, fHeight);
        m_aRounds[i].m_oArea.SetDimensions(fWidth, fHeight);
        m_aRounds[i].m_oArea.AddChildTail(&m_aRounds[i].m_oPicture);
        AddChildRight(this, &m_aRounds[i].m_oArea, m_aRounds[i].m_fGap, m_aRounds[i].m_fScale);
    }
}

AAnimatedValueSettings ABonusLevelRounds::GetAnimation()
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    AAnimatedValueSettings oSettings;
    oSettings.m_iHasStopValue = 1;
    oSettings.m_iMode = 0;
    oSettings.m_fMax = pData->m_fRoundWonAnimation;
    oSettings.m_fPeriod = pData->m_fRoundWonPeriod;
    oSettings.m_fMin = 0.0f;
    oSettings.m_fStartValue = 0.0f;
    oSettings.m_fStopValue = pData->m_fRoundWonEndScale;
    oSettings.m_iCount = 2;
    return oSettings;
}

void ABonusLevelRounds::Play()
{
    for (TINT i = 0; i < NUM_ROUNDS; i++) {
        if (m_aRounds[i].m_bWon == TTRUE)
            m_aRounds[i].m_oPicture.PlayScaling(TTRUE);
    }
}
