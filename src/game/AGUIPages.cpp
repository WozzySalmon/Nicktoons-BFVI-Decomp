// Pages one of which is on the screen.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/AInputMap.h"
#include "game/GUICommon.h"
#include "game/AGUIPages.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"
#include "toshi/T2GUI.h"

AGUIPages::AGUIPages()
    : m_iNumPages(0), m_iPage(0), m_iState(STATE_Still), m_fUnused300(0.0f), m_bClosed(TFALSE)
{
    Init();
}

AGUIPages::~AGUIPages()
{
    for (TINT i = 0; i < MAX_PAGES; i++) {
        m_aPages[i].m_oContent.RemoveSelf();
        m_aPages[i].m_oFrame.RemoveSelf();
    }
}

void AGUIPages::Init()
{
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_Pages);
    m_oInput.AddMapping(AInputMap::ACTION_PagesLeft, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_PagesRight, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_Back, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_Confirm, TFALSE, -1.0f);

    TFLOAT fWidth, fHeight;
    g_pGUI->GetRootElement()->GetDimensions(fWidth, fHeight);
    TFLOAT fContentWidth, fContentHeight;
    AGUIManager::ms_pSingleton->GetSafeArea()->GetDimensions(fContentWidth, fContentHeight);
    for (TINT i = 0; i < MAX_PAGES; i++) {
        m_aPages[i].m_oFrame.SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLELEFT);
        m_aPages[i].m_oContent.SetAnchors(T2GUIATTACHMENT_MIDDLECENTER, T2GUIATTACHMENT_MIDDLECENTER);
        m_aPages[i].m_oFrame.AddChildTail(&m_aPages[i].m_oContent);
        m_aPages[i].m_oFrame.SetDimensions(fWidth, fHeight);
        m_aPages[i].m_oContent.SetDimensions(fContentWidth, fContentHeight);
    }
    AddChildTail(&m_aPages[0].m_oFrame);
    SetDimensions(fWidth, fHeight);
    InitAnimation();
}

void AGUIPages::InitAnimation()
{
    TFLOAT fWidth, fHeight;
    g_pGUI->GetRootElement()->GetDimensions(fWidth, fHeight);
    AAnimatedValueSettings oSettings;
    oSettings.m_iHasStopValue = 1;
    oSettings.m_iMode = 0;
    oSettings.m_fMax = fWidth + 20.0f;
    oSettings.m_fPeriod = 2.0f;
    oSettings.m_fStopValue = fWidth;
    oSettings.m_iCount = 2;
    oSettings.m_fMin = 0.0f;
    oSettings.m_fStartValue = 0.0f;
    m_oSlide.SetSettings(oSettings);
}

void AGUIPages::SetNumPages(TINT a_iNumPages)
{
    m_iNumPages = a_iNumPages;
}

T2GUIElement *AGUIPages::GetPage(TINT a_iPage)
{
    return &m_aPages[a_iPage].m_oContent;
}

void AGUIPages::Tick(TFLOAT a_fDeltaTime)
{
    switch (m_iState) {
    case STATE_Still:
        UpdateInput(a_fDeltaTime);
        break;
    case STATE_ToNext:
        UpdateSlide(a_fDeltaTime);
        break;
    case STATE_ToPrevious:
        UpdateSlide(a_fDeltaTime);
        break;
    }
    T2GUIElement::Tick(a_fDeltaTime);
}

void AGUIPages::UpdateInput(TFLOAT a_fDeltaTime)
{
    m_oInput.Update(a_fDeltaTime);
    if (m_oInput.IsJustDown(0x29) == TTRUE)
        ShowNext();
    else if (m_oInput.IsJustDown(0x2A) == TTRUE)
        ShowPrevious();
    else if (m_oInput.IsJustDown(0) == TTRUE)
        m_bClosed = TTRUE;
    else if (m_oInput.IsJustDown(1) == TTRUE)
        m_bClosed = TTRUE;
}

void AGUIPages::ShowNext()
{
    m_oSlide.SetPlaying(TTRUE, TFALSE);
    m_iState = STATE_ToNext;
    RemoveOthers(m_iPage, m_iPage + 1);
    m_iPage++;
    TMath::Wrap(m_iPage, 0, m_iNumPages - 1);
    AddChildTail(&m_aPages[m_iPage].m_oFrame);
}

void AGUIPages::ShowPrevious()
{
    m_oSlide.SetPlaying(TTRUE, TFALSE);
    m_iState = STATE_ToPrevious;
    RemoveOthers(m_iPage, m_iPage - 1);
    m_iPage--;
    TMath::Wrap(m_iPage, 0, m_iNumPages - 1);
    AddChildTail(&m_aPages[m_iPage].m_oFrame);
}

void AGUIPages::UpdateSlide(TFLOAT a_fDeltaTime)
{
    m_oSlide.Update(a_fDeltaTime);
    TFLOAT fWidth, fHeight;
    g_pGUI->GetRootElement()->GetDimensions(fWidth, fHeight);
    if (m_iState == STATE_ToNext) {
        TFLOAT fX = fWidth - m_oSlide.GetValue();
        TINT iOldPage = m_iPage - 1;
        TMath::Wrap(iOldPage, 0, m_iNumPages - 1);
        m_aPages[iOldPage].m_oFrame.SetTransform(fX - fWidth, 0.0f, 0.0f);
        m_aPages[m_iPage].m_oFrame.SetTransform(fX, 0.0f, 0.0f);
    } else if (m_iState == STATE_ToPrevious) {
        TFLOAT fX = m_oSlide.GetValue() - fWidth;
        TINT iOldPage = m_iPage + 1;
        TMath::Wrap(iOldPage, 0, m_iNumPages - 1);
        m_aPages[iOldPage].m_oFrame.SetTransform(fX + fWidth, 0.0f, 0.0f);
        m_aPages[m_iPage].m_oFrame.SetTransform(fX, 0.0f, 0.0f);
    }
    if (m_oSlide.IsFinished() == TTRUE) {
        m_oSlide.SetPlaying(TFALSE, TTRUE);
        m_iState = STATE_Still;
    }
}

void AGUIPages::RemoveOthers(TINT a_iPage1, TINT a_iPage2)
{
    for (TINT i = 0; i < m_iNumPages; i++) {
        if (a_iPage1 != i && a_iPage2 != i)
            m_aPages[i].m_oFrame.RemoveSelf();
    }
}
