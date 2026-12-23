// The sign of a pad's button.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "game/TUnk7F0664BC.h"
#include "game/TUnk7F068F84.h"
#include "game/TUnk80135098.h"

// A removed function; only its number is left.
static TSTRIPPED TFLOAT TUnk7F068F84_Stripped() { return 0.0f; }

TUnk7F068F84::TUnk7F068F84(TINT a_iAction, TFLOAT a_fScale)
{
    if (a_iAction != ACTION_None)
        Init(a_iAction, a_fScale, MODE_Current);
}

TUnk7F068F84::~TUnk7F068F84()
{
    m_oText.RemoveSelf();
}

void TUnk7F068F84::Init(TINT a_iAction, TFLOAT a_fScale, TINT a_iMode)
{
    m_oTransform.Scale(a_fScale, a_fScale);
    if (a_iMode == MODE_Current)
        a_iMode = TUnk80135098::ms_pSingleton->m_iUnk134;
    TUnk7F00AB2C &rActions = TUnk80135098::ms_pSingleton->m_oActions;
    TINT iText = rActions.GetText(rActions.GetActions(a_iMode), a_iAction);
    TStringManager::String16Copy(m_awText, T2Locale::ms_pSingleton->GetString(iText), 0x20);
    T2GUIFont *pFont = lbl_80135214;
    m_oText.SetFont(pFont, pFont->GetTextWidth(m_awText, 1.0f));
    m_oText.ShowText(m_awText, TTRUE);
    m_oText.SetAnchors(4, 4);
    TFLOAT fWidth, fHeight;
    m_oText.GetDimensions(fWidth, fHeight);
    SetDimensions(fWidth, fHeight);
    AddChildTail(&m_oText);
}
