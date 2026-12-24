// The players' display.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"
#include "game/GUICommon.h"
#include "game/TUnk7F0665A4.h"
#include "game/TUnk7F077878.h"
#include "game/TUnk7F086C1C.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"
#include "game/TUnk80135248.h"
#include "game/TUnk8013558C.h"

extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");

TUnk7F077878::TUnk7F077878()
    : m_pTRB(TNULL), m_pData(TNULL), m_iNumPlayers(-1), m_fJoinTime(0.0f)
{
    SetUnk50(1);
    LoadTRB();
    Unk7F0782AC();
    InitFlashes();
}

TUnk7F077878::~TUnk7F077878()
{
    UnloadTRB();
}

void TUnk7F077878::LoadTRB()
{
    TString8 strPath("data/gui/playerhuddata.trb");
    m_pTRB = new TTRB();
    if (m_pTRB->Load(strPath.GetBuffer(), 0) != TTRB::ERROR_OK)
        return;
    m_pData = (TUnk7F077878Data *)m_pTRB->GetSymbolAddress("Main");
}

void TUnk7F077878::UnloadTRB()
{
    delete m_pTRB;
    m_pTRB = TNULL;
    m_pData = TNULL;
}

TUINT32 TUnk7F077878::GetColour(TINT a_iState)
{
    TINT iColour = a_iState * 3;
    const TFLOAT *pfColours = m_pData->m_afColours;
    return PackColour(pfColours[iColour], pfColours[iColour + 1], pfColours[iColour + 2], 1.0f);
}

const TCHAR *TUnk7F077878::GetFacePicture(TINT a_iCharacter, TINT a_iState)
{
    const TCHAR *const *pszFaces = m_pData->m_aszFaces;
    return pszFaces[a_iCharacter * 4 + a_iState];
}

const TCHAR *TUnk7F077878::GetDeadPicture(TINT a_iIndex)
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

TFLOAT TUnk7F077878::GetDeadDelay()
{
    return m_pData->m_fDeadDelay;
}

void TUnk7F077878::Show()
{
    T2GUIElement *pRoot = AGUIManager::ms_pSingleton->GetSafeArea();
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);
    SetDimensions(fWidth - m_pData->m_fMargin * 2.0f, fHeight - m_pData->m_fMargin * 2.0f);
    m_aPanels[0].SetAnchors(0, 0);
    m_aPanels[1].SetAnchors(2, 2);
    for (TINT i = 0; i < NUM_PANELS; i++) {
        m_aPanels[i].Init();
        m_aPanels[i].SetVisible(TFALSE);
        AddChildTail(&m_aPanels[i]);
    }

    m_oPrompts.ShowPrompts(11);
    m_oPrompts.SetAnchors(6, 6);
    m_oPrompts.SetVisible(lbl_801352C8->IsInBaseCamp());
    m_oPrompts.SetUnk50(1);
    pRoot->AddChildTail(&m_oPrompts);

    m_oJoin.ShowText(T2Locale::ms_pSingleton->GetString(0x1CA), TTRUE);
    m_oJoin.SetTransform(0.0f, 20.0f, 0.0f);
    m_oJoin.Hide();
    AddChildTail(&m_oJoin);
    m_fJoinTime = 0.0f;
}

void TUnk7F077878::UpdatePlayers()
{
    for (TINT i = 0; i < NUM_PANELS; i++)
        m_aPanels[i].m_pPlayer = TNULL;
    TUnk8013558C *pPlayers = TUnk8013558C::ms_pSingleton;
    for (TINT i = 0; i < m_iNumPlayers; i++) {
        TUnk7F10E30CEntry *pPlayer = pPlayers->GetPlayerAt(i);
        m_aPanels[GetPanel(pPlayer)].m_pPlayer = pPlayer;
    }
}

TINT TUnk7F077878::GetPanel(TUnk7F10E30CEntry *a_pPlayer)
{
    return AInputManager2::GetDevicePort((TInputDevice *)a_pPlayer->m_oController.m_pUnk0);
}

void TUnk7F077878::Update(TFLOAT a_fDeltaTime)
{
    TINT iNumPlayers = TUnk8013558C::ms_pSingleton->m_oUnk04.Size();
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
    if (lbl_801352C8->IsInBaseCamp() && !lbl_80135248->IsShown())
        bPrompts = TTRUE;
    m_oPrompts.SetVisible(bPrompts);

    m_oJoin.Hide();
    if (!lbl_801352C8->IsInBonusLevel()) {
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

void TUnk7F077878::UpdatePanels()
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

TINT TUnk7F077878::GetContentAnchor(TINT a_iPanel)
{
    return a_iPanel == 0 ? 0 : 2;
}

TINT TUnk7F077878::GetPanelAnchor(TINT a_iPanel)
{
    return a_iPanel == 0 ? 0 : 2;
}

TUnk7F0676F4 TUnk7F077878::GetFaceScaling()
{
    const TUnk7F077878Data *pData = lbl_8013524C->m_pData;
    TUnk7F0676F4 oSettings;
    oSettings.m_iUnk0C = 1;
    oSettings.m_iUnk18 = 0;
    oSettings.m_fUnk00 = pData->m_oFaceScaling.m_fUnk0C;
    oSettings.m_fUnk14 = pData->m_oFaceScaling.m_fTime;
    oSettings.m_fUnk04 = pData->m_oFaceScaling.m_fUnk08;
    oSettings.m_fUnk10 = pData->m_oFaceScaling.m_fUnk08;
    oSettings.m_fUnk08 = pData->m_oFaceScaling.m_fScale;
    oSettings.m_iUnk1C = 2;
    return oSettings;
}

void TUnk7F077878::Unk7F0782AC() {}

const TCHAR *TUnk7F077878::GetBackPicture()
{
    return lbl_8013524C->m_pData->m_szBack;
}

const TCHAR *TUnk7F077878::GetHighlightedPicture()
{
    return lbl_8013524C->m_pData->m_szHighlighted;
}

void TUnk7F077878::SetHighlighted(TBOOL a_bHighlighted)
{
    for (TINT i = 0; i < NUM_PANELS; i++)
        m_aPanels[i].SetHighlighted(a_bHighlighted);
}

void TUnk7F077878::InitFlashes()
{
    // The green and the blue are the wrong way round, as in the original.
    const TUnk7F077878Data *pData = m_pData;
    m_aFlashes[0].Start(TNULL, PackColour(pData->m_aFlashes[0].m_oFrom.r, pData->m_aFlashes[0].m_oFrom.b, pData->m_aFlashes[0].m_oFrom.g, 1.0f), PackColour(pData->m_aFlashes[0].m_oTo.r, pData->m_aFlashes[0].m_oTo.b, pData->m_aFlashes[0].m_oTo.g, 1.0f), pData->m_aFlashes[0].m_fTime);
    m_aFlashes[1].Start(TNULL, PackColour(pData->m_aFlashes[1].m_oFrom.r, pData->m_aFlashes[1].m_oFrom.b, pData->m_aFlashes[1].m_oFrom.g, 1.0f), PackColour(pData->m_aFlashes[1].m_oTo.r, pData->m_aFlashes[1].m_oTo.b, pData->m_aFlashes[1].m_oTo.g, 1.0f), pData->m_aFlashes[1].m_fTime);
}

void TUnk7F077878::AddFlash(T2GUIElement *a_pElement, TINT a_iFlash)
{
    TUnk7F069CF4 &rFlash = m_aFlashes[a_iFlash];
    if (rFlash.m_oElements.Size() == 0)
        rFlash.Reset();
    rFlash.SetPlaying(TTRUE);
    rFlash.AddElement(a_pElement);
}

void TUnk7F077878::RemoveFlash(T2GUIElement *a_pElement, TINT a_iFlash)
{
    TUnk7F069CF4 &rFlash = m_aFlashes[a_iFlash];
    rFlash.RemoveElement(a_pElement);
    if (rFlash.m_oElements.Size() == 0)
        rFlash.SetPlaying(TFALSE);
}
