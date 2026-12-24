// A line of the credits.
#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F0720E8.h"

TUnk7F0720E8::TUnk7F0720E8()
    : m_fScreenHeight(0.0f), m_fY(0.0f)
{
}

TUnk7F0720E8::~TUnk7F0720E8()
{
    RemoveSelf();
}

void TUnk7F0720E8::Init(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_fScreenHeight = a_fHeight;
    SetFont(TNULL, a_fWidth);
    SetAnchors(7, 1);
    SetVisible(TFALSE);
}

void TUnk7F0720E8::Show(const TWCHAR *a_wszText, T2GUIFont *a_pFont, TFLOAT a_fGap)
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

void TUnk7F0720E8::Tick(TFLOAT a_fDeltaTime)
{
    if (IsVisible() == TTRUE) {
        m_fY -= a_fDeltaTime * 100.0f;
        if (-(m_fY + GetLineHeight()) > m_fScreenHeight)
            SetVisible(TFALSE);
        SetTransform(0.0f, m_fY, 0.0f);
        T2GUITextBox::Tick(a_fDeltaTime);
    }
}

TBOOL TUnk7F0720E8::IsOnScreen()
{
    return m_fY <= 0.0f;
}
