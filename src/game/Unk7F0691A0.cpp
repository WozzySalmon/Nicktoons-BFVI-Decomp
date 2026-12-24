// A button prompt.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TString16.h"
#include "toshi/TStringManager.h"
#include "game/GUICommon.h"
#include "game/TUnk7F0691A0.h"
#include "game/TUnk80135098.h"
#include "game/TUnk80135224.h"

TUnk7F0691A0::TUnk7F0691A0()
{
}

TUnk7F0691A0::TUnk7F0691A0(TINT a_iMode, TINT a_iAction, const TWCHAR *a_wszText)
{
    Init(a_iMode, a_iAction, a_wszText);
}

TUnk7F0691A0::~TUnk7F0691A0()
{
    // DEADCODE: nothing uses this reference. The original works out the button's
    // address before the call below, so something here mentioned the button; what
    // it was is unknown, and the reference is a guess. The function matches only
    // with it (an empty `if (&m_oButton)` gives the same code).
    TUnk7F18BD34 &rButton = m_oButton;
    m_oText.RemoveSelf();
}

void TUnk7F0691A0::Init(TINT a_iMode, TINT a_iAction, const TWCHAR *a_wszText)
{
    TUnk7F00AB2C &rActions = TUnk80135098::ms_pSingleton->m_oActions;
    TINT iText = rActions.GetText(rActions.GetActions(a_iMode), a_iAction);
    TString16 strButton(T2Locale::ms_pSingleton->GetString(iText));
    TStringManager::String16Copy(m_awButton, strButton.GetBuffer(), 0x20);
    TStringManager::String16Copy(m_awText, a_wszText, 0x20);
    m_oButton.ShowText(m_awButton, TTRUE);
    m_oButton.SetAnchors(3, 3);
    m_oButton.SetStyle(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk1C);
    m_oButton.ResetColour();
    m_oText.ShowText(m_awText, TTRUE);
    m_oText.SetAnchors(5, 5);
    m_oText.SetStyle(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk04);
    m_oText.ResetColour();
    UpdateSize();
    AddChildTail(&m_oButton);
    AddChildTail(&m_oText);
}

void TUnk7F0691A0::UpdateSize()
{
    TFLOAT fButtonWidth, fButtonHeight;
    m_oButton.GetDimensions(fButtonWidth, fButtonHeight);
    TFLOAT fTextWidth, fTextHeight;
    m_oText.GetDimensions(fTextWidth, fTextHeight);
    SetDimensions(fTextWidth + fButtonWidth + 5.0f, TMath::Max(fTextHeight, fButtonHeight));
}
