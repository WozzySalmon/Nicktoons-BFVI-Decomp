// A button prompt.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TString16.h"
#include "toshi/TStringManager.h"
#include "game/GUICommon.h"
#include "game/AButtonPrompt.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"

AButtonPrompt::AButtonPrompt()
{
}

AButtonPrompt::AButtonPrompt(TINT a_iMode, TINT a_iAction, const TWCHAR *a_wszText)
{
    Init(a_iMode, a_iAction, a_wszText);
}

AButtonPrompt::~AButtonPrompt()
{
    // DEADCODE: nothing uses this reference. The original works out the button's
    // address before the call below, so something here mentioned the button; what
    // it was is unknown, and the reference is a guess. The function matches only
    // with it (an empty `if (&m_oButton)` gives the same code).
    T2GUIElement &rButton = m_oButton;
    m_oText.RemoveSelf();
}

void AButtonPrompt::Init(TINT a_iMode, TINT a_iAction, const TWCHAR *a_wszText)
{
    AInputMap &rActions = AInputManager2::ms_pSingleton->m_oActions;
    TINT iText = rActions.GetText(rActions.GetActions(a_iMode), a_iAction);
    TString16 strButton(T2Locale::ms_pSingleton->GetString(iText));
    TStringManager::String16Copy(m_awButton, strButton.GetBuffer(), 0x20);
    TStringManager::String16Copy(m_awText, a_wszText, 0x20);
    m_oButton.ShowText(m_awButton, TTRUE);
    m_oButton.SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLELEFT);
    m_oButton.SetStyle(&AGUIManager::ms_pSingleton->m_pData->m_oPromptButtonText);
    m_oButton.ResetColour();
    m_oText.ShowText(m_awText, TTRUE);
    m_oText.SetAnchors(T2GUIATTACHMENT_MIDDLERIGHT, T2GUIATTACHMENT_MIDDLERIGHT);
    m_oText.SetStyle(&AGUIManager::ms_pSingleton->m_pData->m_oDefaultText);
    m_oText.ResetColour();
    UpdateSize();
    AddChildTail(&m_oButton);
    AddChildTail(&m_oText);
}

void AButtonPrompt::UpdateSize()
{
    TFLOAT fButtonWidth, fButtonHeight;
    m_oButton.GetDimensions(fButtonWidth, fButtonHeight);
    TFLOAT fTextWidth, fTextHeight;
    m_oText.GetDimensions(fTextWidth, fTextHeight);
    SetDimensions(fTextWidth + fButtonWidth + 5.0f, TMath::Max(fTextHeight, fButtonHeight));
}
