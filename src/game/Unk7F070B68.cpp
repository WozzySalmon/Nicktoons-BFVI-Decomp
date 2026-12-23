// Pages one of which is on the screen.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/TUnk7F070B68.h"
#include "game/TUnk80135098.h"
#include "game/TUnk80135224.h"
#include "game/TUnk80135760.h"

TUnk7F070B68::TUnk7F070B68()
    : m_iNumPages(0), m_iPage(0), m_iState(STATE_Still), m_fUnk300(0.0f), m_bClosed(TFALSE)
{
    Init();
}

TUnk7F070B68::~TUnk7F070B68()
{
    for (TINT i = 0; i < MAX_PAGES; i++) {
        m_aPages[i].m_oContent.RemoveSelf();
        m_aPages[i].m_oFrame.RemoveSelf();
    }
}

void TUnk7F070B68::Init()
{
    TUnk80135098::ms_pSingleton->Unk7F00A374(8);
    m_oInput.Unk7F00976C(0x29, TFALSE, -1.0f);
    m_oInput.Unk7F00976C(0x2A, TFALSE, -1.0f);
    m_oInput.Unk7F00976C(0, TFALSE, -1.0f);
    m_oInput.Unk7F00976C(1, TFALSE, -1.0f);

    TFLOAT fWidth, fHeight;
    lbl_80135760->GetRootElement()->GetDimensions(fWidth, fHeight);
    TFLOAT fContentWidth, fContentHeight;
    TUnk80135224::ms_pSingleton->GetRootElement()->GetDimensions(fContentWidth, fContentHeight);
    for (TINT i = 0; i < MAX_PAGES; i++) {
        m_aPages[i].m_oFrame.SetAnchors(3, 3);
        m_aPages[i].m_oContent.SetAnchors(4, 4);
        m_aPages[i].m_oFrame.AddChildTail(&m_aPages[i].m_oContent);
        m_aPages[i].m_oFrame.SetDimensions(fWidth, fHeight);
        m_aPages[i].m_oContent.SetDimensions(fContentWidth, fContentHeight);
    }
    AddChildTail(&m_aPages[0].m_oFrame);
    SetDimensions(fWidth, fHeight);
    InitAnimation();
}

void TUnk7F070B68::InitAnimation()
{
    TFLOAT fWidth, fHeight;
    lbl_80135760->GetRootElement()->GetDimensions(fWidth, fHeight);
    TUnk7F0676F4 oSettings;
    oSettings.m_iUnk0C = 1;
    oSettings.m_iUnk18 = 0;
    oSettings.m_fUnk00 = fWidth + 20.0f;
    oSettings.m_fUnk14 = 2.0f;
    oSettings.m_fUnk08 = fWidth;
    oSettings.m_iUnk1C = 2;
    oSettings.m_fUnk04 = 0.0f;
    oSettings.m_fUnk10 = 0.0f;
    m_oSlide.SetSettings(oSettings);
}

void TUnk7F070B68::SetNumPages(TINT a_iNumPages)
{
    m_iNumPages = a_iNumPages;
}

TUnk7F18BD34 *TUnk7F070B68::GetPage(TINT a_iPage)
{
    return &m_aPages[a_iPage].m_oContent;
}

void TUnk7F070B68::Tick(TFLOAT a_fDeltaTime)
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
    TUnk7F18BD34::Tick(a_fDeltaTime);
}

void TUnk7F070B68::UpdateInput(TFLOAT a_fDeltaTime)
{
    m_oInput.Unk7F008E50(a_fDeltaTime);
    if (m_oInput.Unk7F0097D0(0x29) == TTRUE)
        ShowNext();
    else if (m_oInput.Unk7F0097D0(0x2A) == TTRUE)
        ShowPrevious();
    else if (m_oInput.Unk7F0097D0(0) == TTRUE)
        m_bClosed = TTRUE;
    else if (m_oInput.Unk7F0097D0(1) == TTRUE)
        m_bClosed = TTRUE;
}

void TUnk7F070B68::ShowNext()
{
    m_oSlide.SetPlaying(TTRUE, TFALSE);
    m_iState = STATE_ToNext;
    RemoveOthers(m_iPage, m_iPage + 1);
    m_iPage++;
    TMath::Wrap(m_iPage, 0, m_iNumPages - 1);
    AddChildTail(&m_aPages[m_iPage].m_oFrame);
}

void TUnk7F070B68::ShowPrevious()
{
    m_oSlide.SetPlaying(TTRUE, TFALSE);
    m_iState = STATE_ToPrevious;
    RemoveOthers(m_iPage, m_iPage - 1);
    m_iPage--;
    TMath::Wrap(m_iPage, 0, m_iNumPages - 1);
    AddChildTail(&m_aPages[m_iPage].m_oFrame);
}

void TUnk7F070B68::UpdateSlide(TFLOAT a_fDeltaTime)
{
    m_oSlide.Update(a_fDeltaTime);
    TFLOAT fWidth, fHeight;
    lbl_80135760->GetRootElement()->GetDimensions(fWidth, fHeight);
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

void TUnk7F070B68::RemoveOthers(TINT a_iPage1, TINT a_iPage2)
{
    for (TINT i = 0; i < m_iNumPages; i++) {
        if (a_iPage1 != i && a_iPage2 != i)
            m_aPages[i].m_oFrame.RemoveSelf();
    }
}
