// A line of the credits.
#include <new>
#include "toshi/TMemory.h"
#include "game/ACreditsLine.h"

ACreditsLine::ACreditsLine()
    : m_fScreenHeight(0.0f), m_fY(0.0f)
{
}

ACreditsLine::~ACreditsLine()
{
    RemoveSelf();
}

void ACreditsLine::Init(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_fScreenHeight = a_fHeight;
    SetFont(TNULL, a_fWidth);
    SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_TOPCENTER);
    SetVisible(TFALSE);
}

void ACreditsLine::Show(const TWCHAR *a_wszText, T2GUIFont *a_pFont, TFLOAT a_fGap)
{
    SetText(a_wszText);
    m_pFont = a_pFont;
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    SetDimensions(fWidth, a_pFont->GetLineHeight());
    m_fY = a_pFont->GetLineHeight() + a_fGap;
    SetTransform(0.0f, m_fY, 0.0f);
    SetVisible(TTRUE);
}

void ACreditsLine::Tick(TFLOAT a_fDeltaTime)
{
    if (IsVisible() == TTRUE) {
        m_fY -= a_fDeltaTime * 100.0f;
        if (-(m_fY + GetLineHeight()) > m_fScreenHeight)
            SetVisible(TFALSE);
        SetTransform(0.0f, m_fY, 0.0f);
        T2GUITextBox::Tick(a_fDeltaTime);
    }
}

TBOOL ACreditsLine::IsOnScreen()
{
    return m_fY <= 0.0f;
}
