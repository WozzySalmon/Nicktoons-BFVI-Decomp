// A value of a menu's entry that has two texts.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/AGUIDoubleText.h"
#include "game/AGUIManager.h"

AGUIDoubleText::AGUIDoubleText()
{
    Init();
}

AGUIDoubleText::~AGUIDoubleText()
{
}

void AGUIDoubleText::Init()
{
    m_oText1.SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
    m_oText2.SetAnchors(T2GUIATTACHMENT_BOTTOMLEFT, T2GUIATTACHMENT_BOTTOMLEFT);
    AddChildTail(&m_oText1);
    AddChildTail(&m_oText2);
}

void AGUIDoubleText::SetTexts(const TWCHAR *a_wszText1, const TWCHAR *a_wszText2)
{
    m_oText1.ShowText(a_wszText1, TTRUE);
    m_oText2.ShowText(a_wszText2, TTRUE);
    UpdateSize();
}

void AGUIDoubleText::UpdateSize()
{
    TFLOAT fWidth1, fHeight1;
    m_oText1.GetDimensions(fWidth1, fHeight1);
    TFLOAT fWidth2, fHeight2;
    m_oText2.GetDimensions(fWidth2, fHeight2);
    TFLOAT fWidth = TMath::Max(fWidth1, fWidth2);
    TFLOAT fHeight = AGUIManager::ms_pSingleton->m_pData->m_fDoubleTextHeight + 10.0f;
    SetDimensions(fWidth, fHeight);
}

void AGUIDoubleText::SetColour(TUINT32 a_uiColour)
{
    m_oText1.SetColour(a_uiColour);
    m_oText2.SetColour(a_uiColour);
}
