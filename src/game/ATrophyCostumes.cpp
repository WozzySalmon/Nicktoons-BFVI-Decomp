// The costumes in the trophy viewer.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"
#include "game/AInputMap.h"
#include "game/ALocaleString.h"
#include "game/GUICommon.h"
#include "game/SoundFunctions.h"
#include "toshi/T2GUITextureSectionManager.h"
#include "game/ATrophyBonusLevels.h"
#include "game/APickupCount.h"
#include "game/GUIHelpers.h"
#include "game/AGameEventManager.h"
#include "game/ACostumeManager.h"
#include "game/AGUIManager.h"


ACostumePrice::ACostumePrice()
{
    Init();
}

ACostumePrice::~ACostumePrice()
{
    m_oCount.RemoveSelf();
    m_oPicture.RemoveSelf();
    m_oText1.RemoveSelf();
    m_oCount.RemoveSelf();
    m_oText2.RemoveSelf();
    m_oText3.RemoveSelf();
}

void ACostumePrice::Init()
{
    const TWCHAR *wszText1 = T2Locale::ms_pSingleton->GetString(ALocaleString::SECRETCOSTUMES_Collect);
    const TWCHAR *wszText2 = T2Locale::ms_pSingleton->GetString(ALocaleString::SECRETCOSTUMES_More);
    const TWCHAR *wszText3 = T2Locale::ms_pSingleton->GetString(ALocaleString::SECRETCUSTOMES_Unlock);
    m_oText1.ShowText(wszText1, TTRUE);
    m_oText2.ShowText(wszText2, TTRUE);
    m_oText3.ShowText(wszText3, TTRUE);
}

void ACostumePrice::ShowPrice(TINT a_iCount, const TCHAR *a_szPicture)
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    TStringManager::String16Format(m_awCount, 5, TS16_LITERAL("\000%\000d\000"), a_iCount);
    m_oCount.ShowText(m_awCount, TTRUE);
    SetElementScale(&m_oCount, pData->m_fTrophyNumberScale);
    TFLOAT fWidth, fHeight;
    m_oCount.GetDimensions(fWidth, fHeight);
    m_oCountArea.SetDimensions(fWidth * pData->m_fTrophyNumberScale, fHeight * pData->m_fTrophyNumberScale);
    m_oCountArea.AddChildTail(&m_oCount);
    m_oPicture.SetMaterial(T2GUITextureSectionManager::GetTextureSection(a_szPicture), TTRUE);
    m_oPicture.SetDimensions(m_oPicture.GetWidth() * pData->m_fTrophyTextPictureScale, m_oPicture.GetHeight() * pData->m_fTrophyTextPictureScale);
    SetDimensions(0.0f, 0.0f);
    AddRight(&m_oText1);
    AddRight(&m_oCountArea);
    AddRight(&m_oText2);
    AddRight(&m_oPicture);
    AddRight(&m_oText3);
}

void ACostumePrice::AddRight(T2GUIElement *a_pElement)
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

// The pictures of a costume that is locked, and what is behind it.
static const TCHAR *s_szCostumeLocked = "QuestionMark";
static const TCHAR *s_szCostumeBack = "SecretCostumes2";
static const TCHAR *s_szCostumeLockedBack = "SecretCostumes";

ATrophyCostumes::ATrophyCostumes(TFLOAT a_fWidth, TFLOAT a_fHeight)
    : m_iRow(0), m_iColumn(0)
{
    T2GUIElement::SetDimensions(a_fWidth, a_fHeight);
    Init();
}

ATrophyCostumes::~ATrophyCostumes()
{
}

void ATrophyCostumes::Tick(TFLOAT a_fDeltaTime)
{
    if (IsVisible()) {
        UpdateInput(a_fDeltaTime);
        T2GUIElement::Tick(a_fDeltaTime);
    }
}

void ATrophyCostumes::Init()
{
    ACostumeManager *pCostumes = ACostumeManager::ms_pSingleton;
    TINT i = 0;
    do {
        m_aTrophies[i].Init(s_szCostumeLocked, s_szCostumeBack, s_szCostumeLockedBack, i, GetAngle(i));
        if (IsUnlocked(i) == TTRUE) {
            if (pCostumes->IsWorn(i) == TTRUE)
                m_aTrophies[i].SetState(ATrophyPicture::STATE_Shown);
            else
                m_aTrophies[i].SetState(ATrophyPicture::STATE_Unlocked);
        } else {
            m_aTrophies[i].SetState(ATrophyPicture::STATE_Locked);
        }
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
    m_oText.SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_TOPCENTER);
    m_oPrice.SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_TOPCENTER);
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    m_oText.m_oTransform.SetTranslation(pData->m_vTrophyText.x, pData->m_vTrophyText.y);
    m_oPrice.m_oTransform.SetTranslation(pData->m_vTrophyText.x, pData->m_vTrophyText.y);
    SetElementScale(&m_oText, pData->m_fTrophyTextScale);
    SetElementScale(&m_oPrice, pData->m_fTrophyTextScale);
}

TBOOL ATrophyCostumes::IsUnlocked(TINT a_iTrophy)
{
    // The level that must be done for each.
    T2Array<TINT, NUM_TROPHIES> aiLevels;
    aiLevels[0] = -1;
    aiLevels[1] = -1;
    aiLevels[2] = 0;
    aiLevels[4] = 2;
    aiLevels[5] = 3;
    aiLevels[3] = 5;
    AGameEventManager *pGame = AGameEventManager::ms_pSingleton;
    TINT iLevel = aiLevels[a_iTrophy];
    if (iLevel == -1)
        return TTRUE;
    return pGame->IsLevelDone(TString8(pGame->GetLevelFile(iLevel)));
}

TBOOL ATrophyCostumes::IsCurrentUnlocked()
{
    return IsUnlocked(m_iRow * NUM_COLUMNS + m_iColumn);
}

void ATrophyCostumes::SelectCurrent(TBOOL a_bSelected)
{
    SelectTrophy(m_iRow * NUM_COLUMNS + m_iColumn, a_bSelected);
}

void ATrophyCostumes::SelectTrophy(TINT a_iTrophy, TBOOL a_bSelected)
{
    if (IsUnlocked(a_iTrophy)) {
        ACostumeManager *pCostumes = ACostumeManager::ms_pSingleton;
        TBOOL bOn = pCostumes->IsWorn(a_iTrophy);
        if (bOn == TTRUE) {
            if (a_bSelected == TTRUE)
                m_aTrophies[a_iTrophy].SetState(ATrophyPicture::STATE_SelectedShown);
            else
                m_aTrophies[a_iTrophy].SetState(ATrophyPicture::STATE_Shown);
        } else {
            if (a_bSelected == TTRUE)
                m_aTrophies[a_iTrophy].SetState(ATrophyPicture::STATE_SelectedUnlocked);
            else
                m_aTrophies[a_iTrophy].SetState(ATrophyPicture::STATE_Unlocked);
        }
        if (pCostumes->CanBuy(a_iTrophy) == TTRUE) {
            if (bOn == TTRUE) {
                m_oPrice.RemoveSelf();
                AddChildTail(&m_oText);
                m_oText.ShowText(T2Locale::ms_pSingleton->GetString(a_iTrophy * 2 + 0x355), TTRUE);
            } else {
                m_oPrice.RemoveSelf();
                AddChildTail(&m_oText);
                m_oText.ShowText(T2Locale::ms_pSingleton->GetString(a_iTrophy * 2 + 0x356), TTRUE);
            }
        } else {
            m_oText.RemoveSelf();
            AddChildTail(&m_oPrice);
            TINT iPrice = pCostumes->GetPrice(a_iTrophy);
            TINT iPaid = pCostumes->GetCount(a_iTrophy);
            TINT iPickup = pCostumes->GetPickupType(a_iTrophy);
            m_oPrice.ShowPrice(iPrice - iPaid, GetPickupPicture(iPickup, 0));
        }
    }
}

void ATrophyCostumes::UpdateInput(TFLOAT a_fDeltaTime)
{
    m_oInput.Update(a_fDeltaTime);
    if (m_oInput.IsJustDown(2) == TTRUE) {
        SelectCurrent(TFALSE);
        do {
            m_iRow--;
            TMath::Wrap(m_iRow, 0, NUM_ROWS - 1);
        } while (!IsCurrentUnlocked());
        PlayMoveSound();
        SelectCurrent(TTRUE);
    } else if (m_oInput.IsJustDown(3) == TTRUE) {
        SelectCurrent(TFALSE);
        do {
            m_iRow++;
            TMath::Wrap(m_iRow, 0, NUM_ROWS - 1);
        } while (!IsCurrentUnlocked());
        PlayMoveSound();
        SelectCurrent(TTRUE);
    } else if (m_oInput.IsJustDown(4) == TTRUE) {
        SelectCurrent(TFALSE);
        do {
            m_iColumn--;
            TMath::Wrap(m_iColumn, 0, NUM_COLUMNS - 1);
        } while (!IsCurrentUnlocked());
        PlayMoveSound();
        SelectCurrent(TTRUE);
    } else if (m_oInput.IsJustDown(5) == TTRUE) {
        SelectCurrent(TFALSE);
        do {
            m_iColumn++;
            TMath::Wrap(m_iColumn, 0, NUM_COLUMNS - 1);
        } while (!IsCurrentUnlocked());
        PlayMoveSound();
        SelectCurrent(TTRUE);
    }
    if (m_oInput.IsJustDown(1) == TTRUE) {
        ACostumeManager *pCostumes = ACostumeManager::ms_pSingleton;
        TINT iTrophy = m_iRow * NUM_COLUMNS + m_iColumn;
        if (pCostumes->CanBuy(iTrophy) == TTRUE) {
            pCostumes->SetWorn(iTrophy, pCostumes->IsWorn(iTrophy) ^ TTRUE);
            pCostumes->Save();
            PlaySound(3, -1);
            SelectCurrent(TTRUE);
        } else {
            PlaySound(1, -1);
        }
    }
}

void ATrophyCostumes::PlayMoveSound()
{
    PlaySound(2, -1);
}

TFLOAT ATrophyCostumes::GetAngle(TINT a_iTrophy)
{
    const AGUIManagerData::ATrophyPlace *pPlaces = AGUIManager::ms_pSingleton->m_pData->m_aCostumeTrophies;
    return pPlaces[a_iTrophy].m_fAngle;
}

void ATrophyCostumes::GetPosition(TINT a_iTrophy, TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    const AGUIManagerData::ATrophyPlace *pPlaces = AGUIManager::ms_pSingleton->m_pData->m_aCostumeTrophies;
    a_rfX = pPlaces[a_iTrophy].m_vPosition.x;
    a_rfY = pPlaces[a_iTrophy].m_vPosition.y;
}

void ATrophyCostumes::SetVisible(TBOOL a_bVisible)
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
