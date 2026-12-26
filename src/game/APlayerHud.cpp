// The players' display.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"
#include "game/ALocaleString.h"
#include "game/GUICommon.h"
#include "game/GUIHelpers.h"
#include "game/APlayerHud.h"
#include "game/AGameEventManager.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"
#include "game/AMessageBox.h"
#include "game/APlayerManager.h"

APlayerHud *APlayerHud::ms_pSingleton = TNULL;


APlayerHud::APlayerHud()
    : m_pTRB(TNULL), m_pData(TNULL), m_iNumPlayers(-1), m_fJoinTime(0.0f)
{
    SetGroups(1);
    LoadTRB();
    Unk7F0782AC();
    InitFlashes();
}

APlayerHud::~APlayerHud()
{
    UnloadTRB();
}

void APlayerHud::LoadTRB()
{
    TString8 strPath("data/gui/playerhuddata.trb");
    m_pTRB = new TTRB();
    if (m_pTRB->Load(strPath.GetBuffer(), 0) != TTRB::ERROR_OK)
        return;
    m_pData = (APlayerHudData *)m_pTRB->GetSymbolAddress("Main");
}

void APlayerHud::UnloadTRB()
{
    delete m_pTRB;
    m_pTRB = TNULL;
    m_pData = TNULL;
}

TUINT32 APlayerHud::GetColour(TINT a_iState)
{
    TINT iColour = a_iState * 3;
    const TFLOAT *pfColours = m_pData->m_afColours;
    return PackColour(pfColours[iColour], pfColours[iColour + 1], pfColours[iColour + 2], 1.0f);
}

const TCHAR *APlayerHud::GetFacePicture(TINT a_iCharacter, TINT a_iState)
{
    const TCHAR *const *pszFaces = m_pData->m_aszFaces;
    return pszFaces[a_iCharacter * 4 + a_iState];
}

const TCHAR *APlayerHud::GetDeadPicture(TINT a_iIndex)
{
    switch (a_iIndex) {
    case 1:
        return m_pData->m_aszDead[0];
    case 2:
        return m_pData->m_aszDead[1];
    case 3:
        return m_pData->m_aszDead[2];
    }
    return "";
}

TFLOAT APlayerHud::GetDeadDelay()
{
    return m_pData->m_fDeadDelay;
}

void APlayerHud::Show()
{
    T2GUIElement *pRoot = AGUIManager::ms_pSingleton->GetSafeArea();
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);
    SetDimensions(fWidth - m_pData->m_fMargin * 2.0f, fHeight - m_pData->m_fMargin * 2.0f);
    m_aPanels[0].SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
    m_aPanels[1].SetAnchors(T2GUIATTACHMENT_TOPRIGHT, T2GUIATTACHMENT_TOPRIGHT);
    for (TINT i = 0; i < NUM_PANELS; i++) {
        m_aPanels[i].Init();
        m_aPanels[i].SetVisible(TFALSE);
        AddChildTail(&m_aPanels[i]);
    }

    m_oPrompts.ShowPrompts(11);
    m_oPrompts.SetAnchors(T2GUIATTACHMENT_BOTTOMLEFT, T2GUIATTACHMENT_BOTTOMLEFT);
    m_oPrompts.SetVisible(AGameEventManager::ms_pSingleton->IsInBaseCamp());
    m_oPrompts.SetGroups(1);
    pRoot->AddChildTail(&m_oPrompts);

    m_oJoin.ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_PlayerJoin), TTRUE);
    m_oJoin.SetTransform(0.0f, 20.0f, 0.0f);
    m_oJoin.Hide();
    AddChildTail(&m_oJoin);
    m_fJoinTime = 0.0f;
}

void APlayerHud::UpdatePlayers()
{
    for (TINT i = 0; i < NUM_PANELS; i++)
        m_aPanels[i].m_pPlayer = TNULL;
    APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
    for (TINT i = 0; i < m_iNumPlayers; i++) {
        APlayer *pPlayer = pPlayers->GetPlayerAt(i);
        m_aPanels[GetPanel(pPlayer)].m_pPlayer = pPlayer;
    }
}

TINT APlayerHud::GetPanel(APlayer *a_pPlayer)
{
    return AInputManager2::GetDevicePort((TInputDevice *)a_pPlayer->m_oController.m_pDevice);
}

void APlayerHud::Update(TFLOAT a_fDeltaTime)
{
    TINT iNumPlayers = APlayerManager::ms_pSingleton->m_oPlayers.Size();
    if (m_iNumPlayers != iNumPlayers) {
        m_iNumPlayers = iNumPlayers;
        UpdatePlayers();
        UpdatePanels();
    }
    if (iNumPlayers != 0) {
        if (m_aFlashes[FLASH_Hurt].IsPlaying() == TTRUE)
            m_aFlashes[FLASH_Hurt].Update(a_fDeltaTime);
        else
            m_aFlashes[FLASH_HealthLow].Update(a_fDeltaTime);
    }

    TBOOL bPrompts = TFALSE;
    if (AGameEventManager::ms_pSingleton->IsInBaseCamp() && !AMessageBox::ms_pSingleton->IsShown())
        bPrompts = TTRUE;
    m_oPrompts.SetVisible(bPrompts);

    m_oJoin.Hide();
    if (!AGameEventManager::ms_pSingleton->IsInBonusLevel()) {
        for (TINT i = 0; i < NUM_PANELS; i++) {
            if (!m_aPanels[i].m_pPlayer && m_iNumPlayers < AInputManager2::ms_pSingleton->GetConnectedDeviceCount()) {
                m_oJoin.SetAnchors(GetPanelAnchor(i), GetPanelAnchor(i));
                m_oJoin.Show();
            }
        }
        if (m_oJoin.IsVisible() == TTRUE) {
            m_fJoinTime += a_fDeltaTime;
            TFLOAT fAlpha;
            if (m_fJoinTime < m_pData->m_fJoinFadeIn)
                fAlpha = m_fJoinTime / m_pData->m_fJoinFadeIn;
            else if (m_fJoinTime < m_pData->m_fJoinFadeIn + m_pData->m_fJoinShown)
                fAlpha = 1.0f;
            else if (m_fJoinTime < m_pData->m_fJoinFadeIn + m_pData->m_fJoinShown + m_pData->m_fJoinFadeOut)
                fAlpha = 1.0f - (m_fJoinTime - m_pData->m_fJoinFadeIn - m_pData->m_fJoinShown) / m_pData->m_fJoinFadeOut;
            else
                fAlpha = 0.0f;
            m_oJoin.SetAlpha(fAlpha);
        } else {
            m_fJoinTime = 0.0f;
        }
    }
}

void APlayerHud::UpdatePanels()
{
    for (TINT i = 0; i < NUM_PANELS; i++) {
        if (!m_aPanels[i].m_pPlayer) {
            m_aPanels[i].SetVisible(TFALSE);
            if (m_iNumPlayers < AInputManager2::ms_pSingleton->GetConnectedDeviceCount()) {
                m_oJoin.SetAnchors(GetPanelAnchor(i), GetPanelAnchor(i));
                m_oJoin.Show();
            }
        } else {
            m_aPanels[i].SetVisible(TTRUE);
        }
    }
}

TINT APlayerHud::GetContentAnchor(TINT a_iPanel)
{
    return a_iPanel == 0 ? 0 : 2;
}

TINT APlayerHud::GetPanelAnchor(TINT a_iPanel)
{
    return a_iPanel == 0 ? 0 : 2;
}

AAnimatedValueSettings APlayerHud::GetFaceScaling()
{
    const APlayerHudData *pData = APlayerHud::ms_pSingleton->m_pData;
    AAnimatedValueSettings oSettings;
    oSettings.m_iHasStopValue = 1;
    oSettings.m_iMode = 0;
    oSettings.m_fMax = pData->m_oFaceScaling.m_fMax;
    oSettings.m_fPeriod = pData->m_oFaceScaling.m_fTime;
    oSettings.m_fMin = pData->m_oFaceScaling.m_fMin;
    oSettings.m_fStartValue = pData->m_oFaceScaling.m_fMin;
    oSettings.m_fStopValue = pData->m_oFaceScaling.m_fScale;
    oSettings.m_iCount = 2;
    return oSettings;
}

void APlayerHud::Unk7F0782AC() {}

const TCHAR *APlayerHud::GetBackPicture()
{
    return APlayerHud::ms_pSingleton->m_pData->m_szBack;
}

const TCHAR *APlayerHud::GetHighlightedPicture()
{
    return APlayerHud::ms_pSingleton->m_pData->m_szHighlighted;
}

void APlayerHud::SetHighlighted(TBOOL a_bHighlighted)
{
    for (TINT i = 0; i < NUM_PANELS; i++)
        m_aPanels[i].SetHighlighted(a_bHighlighted);
}

void APlayerHud::InitFlashes()
{
    // The green and the blue are the wrong way round, as in the original.
    const APlayerHudData *pData = m_pData;
    m_aFlashes[0].Start(TNULL, PackColour(pData->m_aFlashes[0].m_oFrom.r, pData->m_aFlashes[0].m_oFrom.b, pData->m_aFlashes[0].m_oFrom.g, 1.0f), PackColour(pData->m_aFlashes[0].m_oTo.r, pData->m_aFlashes[0].m_oTo.b, pData->m_aFlashes[0].m_oTo.g, 1.0f), pData->m_aFlashes[0].m_fTime);
    m_aFlashes[1].Start(TNULL, PackColour(pData->m_aFlashes[1].m_oFrom.r, pData->m_aFlashes[1].m_oFrom.b, pData->m_aFlashes[1].m_oFrom.g, 1.0f), PackColour(pData->m_aFlashes[1].m_oTo.r, pData->m_aFlashes[1].m_oTo.b, pData->m_aFlashes[1].m_oTo.g, 1.0f), pData->m_aFlashes[1].m_fTime);
}

void APlayerHud::AddFlash(T2GUIElement *a_pElement, TINT a_iFlash)
{
    AGUIColourAnimation &rFlash = m_aFlashes[a_iFlash];
    if (rFlash.m_oElements.Size() == 0)
        rFlash.Reset();
    rFlash.SetPlaying(TTRUE);
    rFlash.AddElement(a_pElement);
}

void APlayerHud::RemoveFlash(T2GUIElement *a_pElement, TINT a_iFlash)
{
    AGUIColourAnimation &rFlash = m_aFlashes[a_iFlash];
    rFlash.RemoveElement(a_pElement);
    if (rFlash.m_oElements.Size() == 0)
        rFlash.SetPlaying(TFALSE);
}
