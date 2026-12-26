// The bonus levels in the trophy viewer.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"
#include "game/AInputMap.h"
#include "game/ALocaleString.h"
#include "game/AConfirmLoadLevelState.h"
#include "game/GUICommon.h"
#include "game/PoolBlocks.h"
#include "game/SoundFunctions.h"
#include "toshi/T2GUITextureSectionManager.h"
#include "game/ATrophyBonusLevels.h"
#include "game/GUIHelpers.h"
#include "game/AGameEventManager.h"
#include "game/ABonusGame.h"
#include "game/AGUIManager.h"
#include "game/AGameStateController.h"


ABonusLevelBestTime::ABonusLevelBestTime()
{
}

ABonusLevelBestTime::~ABonusLevelBestTime()
{
    m_oText.RemoveSelf();
    m_oTime.RemoveSelf();
    m_oTimeArea.RemoveSelf();
}

void ABonusLevelBestTime::ShowLevel(TINT a_iLevel)
{
    m_oText.RemoveSelf();
    m_oTime.RemoveSelf();
    m_oTimeArea.RemoveSelf();
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    TINT iMinutes = -1;
    TINT iSeconds = -1;
    if (a_iLevel <= 5)
        ABonusGame::ms_pSingleton->GetBestTime(a_iLevel, iMinutes, iSeconds);
    if (iMinutes != -1 && iSeconds != -1) {
        m_oText.ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::SECRETPLACES_UnlockedBestTime), TTRUE);
        if (iSeconds <= 9)
            TStringManager::String16Format(m_awTime, 10, TS16_LITERAL("\000%\000d\000:\0000\000%\000d\000"), iMinutes, iSeconds);
        else
            TStringManager::String16Format(m_awTime, 10, TS16_LITERAL("\000%\000d\000:\000%\000d\000"), iMinutes, iSeconds);
        m_oTime.ShowText(m_awTime, TTRUE);
        SetElementScale(&m_oTime, pData->m_fTrophyTimeScale);
        TFLOAT fWidth, fHeight;
        m_oTime.GetDimensions(fWidth, fHeight);
        m_oTimeArea.SetDimensions(fWidth * pData->m_fTrophyTimeScale, fHeight * pData->m_fTrophyTimeScale);
        m_oTimeArea.AddChildTail(&m_oTime);
        SetDimensions(0.0f, 0.0f);
        AddRight(&m_oText);
        AddRight(&m_oTimeArea);
    } else {
        m_oText.ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::SECRETPLACES_Unlocked), TTRUE);
        SetDimensions(0.0f, 0.0f);
        AddRight(&m_oText);
    }
}

void ABonusLevelBestTime::AddRight(T2GUIElement *a_pElement)
{
    a_pElement->SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLELEFT);
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    TFLOAT fElementWidth, fElementHeight;
    a_pElement->GetDimensions(fElementWidth, fElementHeight);
    SetDimensions(fWidth + fElementWidth + pData->m_fTrophyTextGap, pData->m_fTrophyTextHeight);
    a_pElement->m_oTransform.SetTranslation(fWidth + pData->m_fTrophyTextGap, 0.0f);
    AddChildTail(a_pElement);
}

ABonusLevelPlaces::ABonusLevelPlaces()
{
    Init();
}

ABonusLevelPlaces::~ABonusLevelPlaces()
{
    m_oText1.RemoveSelf();
    for (TINT i = 0; i < NUM_PLACES; i++)
        m_aPlaces[i].RemoveSelf();
    m_oText2.RemoveSelf();
}

void ABonusLevelPlaces::Init()
{
    const TWCHAR *wszText1 = T2Locale::ms_pSingleton->GetString(ALocaleString::SECRETPLACES_Collect);
    const TWCHAR *wszText2 = T2Locale::ms_pSingleton->GetString(ALocaleString::SECRETPLACES_Unlock);
    m_oText1.ShowText(wszText1, TTRUE);
    m_oText2.ShowText(wszText2, TTRUE);
}

void ABonusLevelPlaces::ShowLevel(TINT a_iLevel)
{
    AGameEventManager *pGame = AGameEventManager::ms_pSingleton;
    SetDimensions(0.0f, 0.0f);
    AddRight(&m_oText1);
    T2GUITextureSection *pFound = TNULL;
    T2GUITextureSection *pNotFound = TNULL;
    TBOOL bFound = TFALSE;
    for (TINT i = 0; i < NUM_PLACES; i++) {
        const TCHAR *szPicture = pGame->GetBonusPicture(a_iLevel, i, &bFound);
        TString8 strNotFound(szPicture);
        strNotFound.Concat("1", -1);
        pFound = T2GUITextureSectionManager::GetTextureSection(szPicture);
        pNotFound = T2GUITextureSectionManager::GetTextureSection(strNotFound.GetBuffer());
        if (bFound == TTRUE)
            m_aPlaces[i].SetMaterial(pFound, TTRUE);
        else
            m_aPlaces[i].SetMaterial(pNotFound, TTRUE);
        AddRight(&m_aPlaces[i]);
    }
    AddRight(&m_oText2);
}

void ABonusLevelPlaces::AddRight(T2GUIElement *a_pElement)
{
    a_pElement->SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLELEFT);
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    TFLOAT fElementWidth, fElementHeight;
    a_pElement->GetDimensions(fElementWidth, fElementHeight);
    SetDimensions(fWidth + fElementWidth + pData->m_fTrophyTextGap, pData->m_fTrophyTextHeight);
    a_pElement->m_oTransform.SetTranslation(fWidth + pData->m_fTrophyTextGap, 0.0f);
    AddChildTail(a_pElement);
}

// The pictures of a bonus level that is closed, and what is behind it.
static const TCHAR *s_szLevelLocked = "QuestionMark";
static const TCHAR *s_szLevelBack = "SecretPlaces";
static const TCHAR *s_szLevelLockedBack = "SecretPlaces";

ATrophyBonusLevels::ATrophyBonusLevels(TFLOAT a_fWidth, TFLOAT a_fHeight, TBOOL *a_pbCanPlay)
    : m_iRow(0), m_iColumn(0), m_pbCanPlay(a_pbCanPlay)
{
    T2GUIElement::SetDimensions(a_fWidth, a_fHeight);
    Init();
}

ATrophyBonusLevels::~ATrophyBonusLevels()
{
    TINT i = 0;
    do {
        m_aTrophies[i].RemoveSelf();
    } while (i++ != 5);
    m_oTime.RemoveSelf();
    m_oPlaces.RemoveSelf();
}

void ATrophyBonusLevels::Tick(TFLOAT a_fDeltaTime)
{
    if (IsVisible()) {
        UpdateInput(a_fDeltaTime);
        T2GUIElement::Tick(a_fDeltaTime);
    }
}

void ATrophyBonusLevels::Init()
{
    TINT i = 0;
    do {
        m_aTrophies[i].Init(s_szLevelLocked, s_szLevelBack, s_szLevelLockedBack, i, GetAngle(i));
        if (IsOpen(i) == TTRUE)
            m_aTrophies[i].SetState(ATrophyPicture::STATE_Shown);
        else
            m_aTrophies[i].SetState(ATrophyPicture::STATE_Locked);
        TFLOAT fX, fY;
        GetPosition(i, fX, fY);
        m_aTrophies[i].m_oTransform.SetTranslation(fX, fY);
        m_aTrophies[i].SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
        AddChildTail(&m_aTrophies[i]);
    } while (i++ != NUM_TROPHIES - 1);
    SelectTrophy(0, TTRUE);
    m_oInput.AddMapping(AInputMap::ACTION_Up, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_Down, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_Left, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_Right, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_Confirm, TFALSE, -1.0f);
    m_oTime.SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_TOPCENTER);
    m_oPlaces.SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_TOPCENTER);
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    m_oTime.m_oTransform.SetTranslation(pData->m_vTrophyText.x, pData->m_vTrophyText.y);
    m_oPlaces.m_oTransform.SetTranslation(pData->m_vTrophyText.x, pData->m_vTrophyText.y);
    SetElementScale(&m_oTime, pData->m_fTrophyTextScale);
    SetElementScale(&m_oPlaces, pData->m_fTrophyTextScale);
}

TBOOL ATrophyBonusLevels::IsOpen(TINT a_iTrophy)
{
    AGameEventManager *pGame = AGameEventManager::ms_pSingleton;
    TINT iLevel = pGame->GetBonusLevel(a_iTrophy);
    return pGame->IsBonusLevelOpen(iLevel);
}

void ATrophyBonusLevels::SelectCurrent(TBOOL a_bSelected)
{
    SelectTrophy(m_iRow * NUM_COLUMNS + m_iColumn, a_bSelected);
}

void ATrophyBonusLevels::SelectTrophy(TINT a_iTrophy, TBOOL a_bSelected)
{
    TBOOL bOpen = IsOpen(a_iTrophy);
    *m_pbCanPlay = TFALSE;
    if (bOpen == TTRUE) {
        if (a_bSelected == TTRUE) {
            m_aTrophies[a_iTrophy].SetState(ATrophyPicture::STATE_SelectedShown);
            *m_pbCanPlay = a_iTrophy < NUM_LEVELS;
        } else {
            m_aTrophies[a_iTrophy].SetState(ATrophyPicture::STATE_Shown);
        }
    } else {
        if (a_bSelected == TTRUE)
            m_aTrophies[a_iTrophy].SetState(ATrophyPicture::STATE_SelectedLocked);
        else
            m_aTrophies[a_iTrophy].SetState(ATrophyPicture::STATE_Locked);
    }
    if (bOpen == TTRUE) {
        m_oPlaces.RemoveSelf();
        AddChildTail(&m_oTime);
        m_oTime.ShowLevel(a_iTrophy);
    } else {
        m_oTime.RemoveSelf();
        AddChildTail(&m_oPlaces);
        m_oPlaces.ShowLevel(a_iTrophy);
    }
}

void ATrophyBonusLevels::UpdateInput(TFLOAT a_fDeltaTime)
{
    m_oInput.Update(a_fDeltaTime);
    if (m_oInput.IsJustDown(2) == TTRUE) {
        SelectCurrent(TFALSE);
        m_iRow--;
        TMath::Wrap(m_iRow, 0, NUM_ROWS - 1);
        PlayMoveSound();
        SelectCurrent(TTRUE);
    } else if (m_oInput.IsJustDown(3) == TTRUE) {
        SelectCurrent(TFALSE);
        m_iRow++;
        TMath::Wrap(m_iRow, 0, NUM_ROWS - 1);
        PlayMoveSound();
        SelectCurrent(TTRUE);
    } else if (m_oInput.IsJustDown(4) == TTRUE) {
        SelectCurrent(TFALSE);
        m_iColumn--;
        TMath::Wrap(m_iColumn, 0, NUM_COLUMNS - 1);
        PlayMoveSound();
        SelectCurrent(TTRUE);
    } else if (m_oInput.IsJustDown(5) == TTRUE) {
        SelectCurrent(TFALSE);
        m_iColumn++;
        TMath::Wrap(m_iColumn, 0, NUM_COLUMNS - 1);
        PlayMoveSound();
        SelectCurrent(TTRUE);
    }
    if (m_oInput.IsJustDown(1) == TTRUE) {
        TINT iTrophy = m_iRow * NUM_COLUMNS + m_iColumn;
        if (iTrophy < NUM_LEVELS) {
            if (IsOpen(iTrophy) == TTRUE) {
                TINT iLevel = AGameEventManager::ms_pSingleton->GetBonusLevel(iTrophy);
                TString8 strLevel;
                strLevel.Format("BON%d", iLevel + 1);
                AGameStateController::ms_pSingleton->PushState(new (g_apPoolBlocks[0]) AConfirmLoadLevelState(strLevel.GetBuffer()));
                PlaySound(3, -1);
            } else {
                PlaySound(1, -1);
            }
        } else {
            PlaySound(1, -1);
        }
    }
}

void ATrophyBonusLevels::PlayMoveSound()
{
    PlaySound(2, -1);
}

TFLOAT ATrophyBonusLevels::GetAngle(TINT a_iTrophy)
{
    const AGUIManagerData::ATrophyPlace *pPlaces = AGUIManager::ms_pSingleton->m_pData->m_aBonusTrophies;
    return pPlaces[a_iTrophy].m_fAngle;
}

void ATrophyBonusLevels::GetPosition(TINT a_iTrophy, TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    const AGUIManagerData::ATrophyPlace *pPlaces = AGUIManager::ms_pSingleton->m_pData->m_aBonusTrophies;
    a_rfX = pPlaces[a_iTrophy].m_vPosition.x;
    a_rfY = pPlaces[a_iTrophy].m_vPosition.y;
}

void ATrophyBonusLevels::SetVisible(TBOOL a_bVisible)
{
    if (a_bVisible == TTRUE) {
        for (TINT i = 0; i < NUM_TROPHIES; i++)
            SelectTrophy(i, TFALSE);
        SelectTrophy(0, TTRUE);
        m_iColumn = 0;
        m_iRow = 0;
    }
    T2GUIElement::SetVisible(a_bVisible);
}
