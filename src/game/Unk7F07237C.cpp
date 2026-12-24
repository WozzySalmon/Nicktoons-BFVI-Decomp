// A menu with one text.
#include <new>
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "game/GUICommon.h"
#include "game/AFontManager.h"
#include "game/TUnk7F0665A4.h"
#include "game/TUnk7F07237C.h"
#include "game/AGUIManager.h"

TUnk7F07237C::TUnk7F07237C()
    : TUnk7F06B4D4(&AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk374, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk580)
{
    m_pText = AddText(TS16_LITERAL("\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk04);
}

TUnk7F07237C::~TUnk7F07237C()
{
}

void TUnk7F07237C::SetText(const TWCHAR *a_wszText)
{
    m_pText->ShowText(a_wszText, TTRUE);
    const TUnk7F071B74Style *pStyle = m_pText->m_pStyle;
    TFLOAT fWidth, fHeight;
    AGUIManager::ms_pSingleton->GetSafeArea()->GetDimensions(fWidth, fHeight);
    if (pStyle->m_fWidth == -1.0f) {
        TFLOAT fTextWidth = GetLongestLineWidth(a_wszText, AFontManager::GetFont(pStyle->m_iFont), fWidth * 0.85f, 1.0f);
        m_pText->SetWidth(fTextWidth);
    }
    Layout(0);
}

void TUnk7F07237C::SetTextStyle(const TUnk7F071B74Style *a_pStyle)
{
    m_pText->SetStyle(a_pStyle);
    Layout(0);
}
