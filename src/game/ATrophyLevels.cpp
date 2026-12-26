// The levels in the trophy viewer.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"
#include "game/AInputMap.h"
#include "game/ALocaleString.h"
#include "game/AApplication.h"
#include "game/AConfirmLoadLevelState.h"
#include "game/ARandom.h"
#include "game/GUICommon.h"
#include "game/PoolBlocks.h"
#include "game/SoundFunctions.h"
#include "toshi/T2GUITextureSectionManager.h"
#include "game/ATrophyLevels.h"
#include "game/AFindPicture.h"
#include "game/AFontManager.h"
#include "game/GUIHelpers.h"
#include "game/AGameEventManager.h"
#include "game/ASaveFile.h"
#include "game/AGUIManager.h"
#include "game/AGameStateController.h"


TFLOAT sinf(TFLOAT a_fValue) __asm__("sinf"); // the sine

// The levels: a picture, the level and the number of its name.
struct LevelInfo {
    const TCHAR *m_szPicture;
    const TCHAR *m_szLevel;
    TINT m_iName;
};

static const LevelInfo s_aAct1Levels[] = {
    { "A1L1_Picture", "A1L1", ALocaleString::LevelName_A1L1 },
    { "A1L2_Picture", "A1L2", ALocaleString::LevelName_A1L2 },
    { "A1L3_Picture", "A1L3", ALocaleString::LevelName_A1L3 },
};

static const LevelInfo s_aAct2Levels[] = {
    { "A1L4_Picture", "A1L4", ALocaleString::LevelName_A1L4 },
    { "A1L5_Picture", "A1L5", ALocaleString::LevelName_A1L5 },
    { "A2L1_Picture", "A2L1", ALocaleString::LevelName_A2L1 },
    { "A2L2_Picture", "A2L2", ALocaleString::LevelName_A2L2 },
};

static const LevelInfo s_aAct3Levels[] = {
    { "A2L4_Picture", "A2L4", ALocaleString::LevelName_A2L4 },
    { "A3L2_Picture", "A3L2", ALocaleString::LevelName_A3L2 },
    { "A3L3_Picture", "A3L3", ALocaleString::LevelName_A3L3 },
};

struct ActInfo {
    const LevelInfo *m_pLevels;
    TINT m_iNumLevels;
};

static const ActInfo s_aActs[ATrophyLevels::NUM_ROWS] = {
    { s_aAct1Levels, 3 },
    { s_aAct2Levels, 4 },
    { s_aAct3Levels, 3 },
};

ATrophyLevels::ATrophyLevels(TFLOAT a_fWidth, TFLOAT a_fHeight, TBOOL *a_pbCanPlay)
    : m_pRows(TNULL), m_iColumn(0), m_iRow(0), m_fTime(0.0f), m_pbCanPlay(a_pbCanPlay)
{
    T2GUIElement::SetDimensions(a_fWidth, a_fHeight);
    Create();
}

ATrophyLevels::~ATrophyLevels()
{
    RemoveAll();
}

void ATrophyLevels::Tick(TFLOAT a_fDeltaTime)
{
    if (IsVisible()) {
        m_fTime += a_fDeltaTime * 4.0f;
        TMath::NormaliseAngle(m_fTime);
        SelectLevel(m_iColumn, m_iRow);
        UpdateInput(a_fDeltaTime);
        T2GUIElement::Tick(a_fDeltaTime);
    }
}

void ATrophyLevels::Create()
{
    TFLOAT fScreenWidth, fScreenHeight;
    GetDimensions(fScreenWidth, fScreenHeight);
    TFLOAT fMaxWidth = 0.0f;
    TFLOAT fMaxHeight = 0.0f;
    TFLOAT fAlpha = AGUIManager::ms_pSingleton->m_pData->m_fTrophyAlpha;
    AGameEventManager *pGame = AGameEventManager::ms_pSingleton;
    m_pRows = new Row[NUM_ROWS];
    for (TINT iRow = 0; iRow < NUM_ROWS; iRow++) {
        const ActInfo &rAct = s_aActs[iRow];
        Row &rRow = m_pRows[iRow];
        rRow.m_pLevels = new Level[rAct.m_iNumLevels];
        rRow.m_iNumLevels = rAct.m_iNumLevels;
        for (TINT i = 0; i < rRow.m_iNumLevels; i++) {
            rRow.m_pLevels[i].m_szLevel = rAct.m_pLevels[i].m_szLevel;
            rRow.m_pLevels[i].m_iName = rAct.m_pLevels[i].m_iName;
            rRow.m_pLevels[i].m_oPicture.SetMaterial(T2GUITextureSectionManager::GetTextureSection(rAct.m_pLevels[i].m_szPicture), TTRUE);
            TBOOL bClosed = pGame->IsLevelDone(TString8(rAct.m_pLevels[i].m_szLevel)) ^ TTRUE;
            if (bClosed)
                rRow.m_pLevels[i].m_oPicture.SetMaterial(T2GUITextureSectionManager::GetTextureSection("QuestionMark"), TFALSE);
            rRow.m_pLevels[i].m_oPicture.SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_MIDDLECENTER);
            TFLOAT fWidth, fHeight;
            rRow.m_pLevels[i].m_oPicture.GetDimensions(fWidth, fHeight);
            rRow.m_pLevels[i].m_oPicture.SetAlpha(fAlpha);
            rRow.m_pLevels[i].m_oFrame.SetMaterial(T2GUITextureSectionManager::GetTextureSection("PlacesDiscovered"), TTRUE);
            rRow.m_pLevels[i].m_oFrame.SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_MIDDLECENTER);
            rRow.m_pLevels[i].m_oFrame.SetAlpha(fAlpha);
            rRow.m_pLevels[i].m_fWidth = fWidth;
            rRow.m_pLevels[i].m_fHeight = fHeight;
            fMaxWidth = TMath::Max(fWidth, fMaxWidth);
            fMaxHeight = TMath::Max(fHeight, fMaxHeight);
            fWidth *= 1.5f;
            fHeight *= 1.5f;
            rRow.m_pLevels[i].m_oFrame.SetDimensions(fWidth, fHeight);
            rRow.m_pLevels[i].m_fFrameWidth = fWidth;
            rRow.m_pLevels[i].m_fFrameHeight = fHeight;
            AddChildTail(&rRow.m_pLevels[i].m_oFrame);
            AddChildTail(&rRow.m_pLevels[i].m_oPicture);
        }
    }

    TFLOAT fY = fMaxHeight * 0.5f;
    fMaxWidth += 32.0f;
    for (TINT iRow = 0; iRow < NUM_ROWS; iRow++) {
        Row &rRow = m_pRows[iRow];
        TFLOAT fX = -TMath::FloorToInt(rRow.m_iNumLevels * 0.5f) * fMaxWidth;
        if ((rRow.m_iNumLevels & 1) == 0)
            fX += fMaxWidth * 0.5f;
        for (TINT i = 0; i < rRow.m_iNumLevels; i++) {
            rRow.m_pLevels[i].m_oPicture.SetTransform(fX, fY, 0.0f);
            rRow.m_pLevels[i].m_oFrame.SetTransform(fX, fY, 0.0f);
            if (ARandom::ms_pSingleton->m_oRandom.GetInt(100) > 50)
                rRow.m_pLevels[i].m_oFrame.FlipU();
            if (ARandom::ms_pSingleton->m_oRandom.GetInt(100) > 50)
                rRow.m_pLevels[i].m_oFrame.FlipV();
            fX += fMaxWidth;
            rRow.m_pLevels[i].m_oPicture.SetDimensions(rRow.m_pLevels[i].m_fWidth * 0.75f, rRow.m_pLevels[i].m_fHeight * 0.75f);
            rRow.m_pLevels[i].m_oFrame.SetDimensions(rRow.m_pLevels[i].m_fFrameWidth * 0.75f, rRow.m_pLevels[i].m_fFrameHeight * 0.75f);
        }
        fY += fMaxHeight + 10.0f;
    }

    m_oName.SetFont(g_pRekordFont, fScreenWidth);
    m_oName.SetAlign(1);
    m_oName.SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_MIDDLECENTER);
    m_oName.SetTransform(0.0f, fY, 0.0f);
    m_oName.SetColour(0xF2EC42FF);
    AddChildTail(&m_oName);
    m_oText.ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Rating), TTRUE);
    m_oText.SetColour(0xF2EC42FF);
    m_oText.SetAnchors(T2GUIATTACHMENT_BOTTOMRIGHT, T2GUIATTACHMENT_BOTTOMRIGHT);
    AddChildTail(&m_oText);
    SelectLevel(0, 0);
    m_oInput.AddMapping(AInputMap::ACTION_Up, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_Down, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_Right, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_Left, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_Confirm, TFALSE, -1.0f);
    for (TINT i = 0; i < NUM_FINDS; i++) {
        AddChildTail(&m_aFinds[i]);
        m_aFinds[i].SetVisible(TFALSE);
    }
}

void ATrophyLevels::RemoveAll()
{
    for (TINT iRow = 0; iRow < NUM_ROWS; iRow++) {
        Row &rRow = m_pRows[iRow];
        for (TINT i = 0; i < rRow.m_iNumLevels; i++)
            rRow.m_pLevels[i].m_oPicture.RemoveSelf();
        delete[] rRow.m_pLevels;
    }
    delete[] m_pRows;
    m_pRows = TNULL;
    m_oName.RemoveSelf();
    m_oText.RemoveSelf();
    for (TINT i = 0; i < NUM_FINDS; i++)
        m_aFinds[i].RemoveSelf();
}

void ATrophyLevels::UpdateInput(TFLOAT a_fDeltaTime)
{
    m_oInput.Update(a_fDeltaTime);
    if (m_oInput.IsJustDown(2)) {
        SelectLevel(m_iColumn, m_iRow - 1);
        PlayMoveSound();
    } else if (m_oInput.IsJustDown(3)) {
        SelectLevel(m_iColumn, m_iRow + 1);
        PlayMoveSound();
    } else if (m_oInput.IsJustDown(4)) {
        SelectLevel(m_iColumn - 1, m_iRow);
        PlayMoveSound();
    } else if (m_oInput.IsJustDown(5)) {
        SelectLevel(m_iColumn + 1, m_iRow);
        PlayMoveSound();
    } else if (m_oInput.IsJustDown(1) && *m_pbCanPlay) {
        Level *pLevel = GetSelected();
        AGameStateController::ms_pSingleton->PushState(new (g_apPoolBlocks[0]) AConfirmLoadLevelState(pLevel->m_szLevel));
        PlaySound(3, -1);
    }
}

void ATrophyLevels::PlayMoveSound()
{
    PlaySound(2, -1);
}

ATrophyLevels::Level *ATrophyLevels::GetSelected()
{
    return &m_pRows[m_iRow].m_pLevels[m_iColumn];
}

void ATrophyLevels::SelectLevel(TINT a_iColumn, TINT a_iRow)
{
    TFLOAT fAlpha = AGUIManager::ms_pSingleton->m_pData->m_fTrophyAlpha;
    AGameEventManager *pGame = AGameEventManager::ms_pSingleton;
    Level *pLevel = &m_pRows[m_iRow].m_pLevels[m_iColumn];
    m_oName.SetText(T2Locale::ms_pSingleton->GetString(pLevel->m_iName));
    pLevel->m_oPicture.SetAlpha(fAlpha);
    pLevel->m_oPicture.SetDimensions(pLevel->m_fWidth * 0.75f, pLevel->m_fHeight * 0.75f);
    pLevel->m_oFrame.SetAlpha(fAlpha);
    pLevel->m_oFrame.SetDimensions(pLevel->m_fFrameWidth * 0.75f, pLevel->m_fFrameHeight * 0.75f);

    if (a_iRow > NUM_ROWS - 1)
        a_iRow = 0;
    else if (a_iRow < 0)
        a_iRow = NUM_ROWS - 1;
    Row *pRow = &m_pRows[a_iRow];
    TINT iNumLevels = pRow->m_iNumLevels;
    if (a_iColumn >= iNumLevels)
        a_iColumn = 0;
    else if (a_iColumn < 0)
        a_iColumn = iNumLevels - 1;
    m_iColumn = a_iColumn;
    m_iRow = a_iRow;

    TFLOAT fScale = 0.05f * (sinf(m_fTime) + 1.0f) + 1.0f;
    pLevel = &m_pRows[m_iRow].m_pLevels[m_iColumn];
    TBOOL bDone = pGame->IsLevelDone(TString8(pLevel->m_szLevel));
    if (bDone) {
        *m_pbCanPlay = TTRUE;
        m_oName.SetText(T2Locale::ms_pSingleton->GetString(pLevel->m_iName));
    } else {
        *m_pbCanPlay = TFALSE;
        m_oName.SetText(TS16_LITERAL("\000?\000?\000?\000"));
    }
    pLevel->m_oPicture.SetAlpha(1.0f);
    pLevel->m_oPicture.SetDimensions(pLevel->m_fWidth * fScale, pLevel->m_fHeight * fScale);
    pLevel->m_oFrame.SetAlpha(1.0f);
    pLevel->m_oFrame.SetDimensions(pLevel->m_fFrameWidth * fScale, pLevel->m_fFrameHeight * fScale);

    // What is left of the costumes, from the right.
    AGameEventManager::Finds oFinds;
    TFLOAT fX = 0.0f;
    TINT iPicture = 0;
    TFLOAT fWidth, fHeight;
    pGame->GetFinds(TString8(pLevel->m_szLevel), oFinds);
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    if (pGame->IsLevelDone(TString8(pLevel->m_szLevel))) {
        ASavedGame &rGame = g_oTheApp.m_pSaveFile->m_pData->GetSlot(g_oTheApp.m_iIndex).m_oGame;
        TINT iLeft = (TINT8)rGame.m_auiLosses[pGame->GetLevelIndex(TString8(pLevel->m_szLevel))];
        TINT iNumLeft = TMath::Max(5 - iLeft, 1);
        TFLOAT fPictureScale = pData->m_fLevelPictureScale;
        for (; iPicture < iNumLeft; iPicture++) {
            m_aFinds[iPicture].SetAnchors(T2GUIATTACHMENT_BOTTOMRIGHT, T2GUIATTACHMENT_BOTTOMRIGHT);
            m_aFinds[iPicture].m_oTransform.SetIdentity();
            m_aFinds[iPicture].SetTransform(fX, -pData->m_fLevelPictureBottom, 0.0f);
            m_aFinds[iPicture].m_oTransform.Scale(fPictureScale, fPictureScale);
            m_aFinds[iPicture].SetMaterial(T2GUITextureSectionManager::GetTextureSection("SecretCostumes"), TFALSE);
            m_aFinds[iPicture].SetDimensions(40.0f, 40.0f);
            m_aFinds[iPicture].GetDimensions(fWidth, fHeight);
            fX -= fWidth * fPictureScale;
            m_aFinds[iPicture].SetVisible(bDone);
            m_aFinds[iPicture].SetAlpha(1.0f);
        }
        TFLOAT fLastWidth, fLastHeight;
        m_aFinds[0].GetDimensions(fLastWidth, fLastHeight);
        const T2GUITransform &rTransform = m_aFinds[0].GetTransform();
        m_oText.GetTransform().SetTranslation(rTransform.m_aVectors[2].x - 5.0f, rTransform.m_aVectors[2].y - fLastHeight * fPictureScale);
        m_oText.SetVisible(bDone);
        SetElementScale(&m_oText, 0.75f);
    }

    // The things found, from the left.
    TINT iFind = 0;
    fX = 0.0f;
    for (; iPicture < NUM_FINDS; iPicture++, iFind++) {
        if (iFind < oFinds.Size()) {
            TINT iThing = oFinds.At(iFind);
            TBOOL bFound = pGame->IsFound(iThing);
            m_aFinds[iPicture].SetAnchors(T2GUIATTACHMENT_BOTTOMLEFT, T2GUIATTACHMENT_BOTTOMLEFT);
            m_aFinds[iPicture].m_oTransform.SetIdentity();
            m_aFinds[iPicture].SetTransform(fX, -pData->m_fLevelPictureBottom, 0.0f);
            const TCHAR *szPicture = GetFindPicture(iThing);
            if (bFound) {
                m_aFinds[iPicture].SetMaterial(T2GUITextureSectionManager::GetTextureSection(szPicture), TTRUE);
            } else {
                TString8 strPicture(szPicture);
                strPicture.Concat("1", -1);
                m_aFinds[iPicture].SetMaterial(T2GUITextureSectionManager::GetTextureSection(strPicture.GetBuffer()), TTRUE);
            }
            m_aFinds[iPicture].GetDimensions(fWidth, fHeight);
            fX += fWidth;
            m_aFinds[iPicture].SetVisible(bDone);
            m_aFinds[iPicture].SetAlpha(bFound ? 1.0f : 0.5f);
        } else {
            m_aFinds[iPicture].SetVisible(TFALSE);
        }
    }
}
