// A menu with one text.
#include <new>
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "game/GUICommon.h"
#include "game/AFontManager.h"
#include "game/GUIHelpers.h"
#include "game/AGUIMessageMenu.h"
#include "game/AGUIManager.h"

AGUIMessageMenu::AGUIMessageMenu()
    : AGUIMenu(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle)
{
    m_pText = AddText(TS16_LITERAL("\000"), &AGUIManager::ms_pSingleton->m_pData->m_oDefaultText);
}

AGUIMessageMenu::~AGUIMessageMenu()
{
}

void AGUIMessageMenu::SetText(const TWCHAR *a_wszText)
{
    m_pText->ShowText(a_wszText, TTRUE);
    const AGUITextStyle *pStyle = m_pText->m_pStyle;
    TFLOAT fWidth, fHeight;
    AGUIManager::ms_pSingleton->GetSafeArea()->GetDimensions(fWidth, fHeight);
    if (pStyle->m_fWidth == -1.0f) {
        TFLOAT fTextWidth = GetLongestLineWidth(a_wszText, AFontManager::GetFont(pStyle->m_iFont), fWidth * 0.85f, 1.0f);
        m_pText->SetWidth(fTextWidth);
    }
    Layout(0);
}

void AGUIMessageMenu::SetTextStyle(const AGUITextStyle *a_pStyle)
{
    m_pText->SetStyle(a_pStyle);
    Layout(0);
}
