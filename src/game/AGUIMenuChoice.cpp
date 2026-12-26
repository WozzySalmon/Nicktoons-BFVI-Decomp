// An entry of a menu with values side by side.
#include <new>
#include "toshi/TMemory.h"
#include "game/GUIHelpers.h"
#include "game/AGUIMenuEntry.h"

AGUIMenuChoice::AGUIMenuChoice(const TWCHAR *a_wszLabel, TINT a_iNumVisible, const AGUIValueListStyle *a_pValueStyle, const AGUIMenuEntryStyle *a_pStyle)
    : AGUIMenuEntry(a_wszLabel, a_pStyle), m_pValueStyle(a_pValueStyle), m_oValues(a_iNumVisible, a_pValueStyle)
{
    Init(a_wszLabel, a_iNumVisible);
}

AGUIMenuChoice::~AGUIMenuChoice()
{
    m_oValues.RemoveSelf();
}

void AGUIMenuChoice::Init(const TWCHAR *a_wszLabel, TINT a_iNumVisible)
{
    m_oValues.SetAnchors(T2GUIATTACHMENT_MIDDLERIGHT, T2GUIATTACHMENT_MIDDLERIGHT);
    m_oValues.SetActive(TFALSE);
    m_oValues.RemoveSelf();
    UpdateSize();
    m_oContent.AddChildTail(&m_oValues);
}

void AGUIMenuChoice::SetEnabled(TBOOL a_bEnabled)
{
    m_oValues.SetActive(a_bEnabled);
    AGUIMenuEntry::SetEnabled(a_bEnabled);
}

void AGUIMenuChoice::Select()
{
    m_oValues.SetActive(TTRUE);
    AGUIMenuEntry::Select();
}

void AGUIMenuChoice::Deselect()
{
    m_oValues.SetActive(TFALSE);
    AGUIMenuEntry::Deselect();
}

void AGUIMenuChoice::AddValue(const TWCHAR *a_wszText, TBOOL a_bEnabled)
{
    m_oValues.AddValue(a_wszText, a_bEnabled);
    m_oValues.Layout();
    UpdateSize();
}

void AGUIMenuChoice::AddValue(const TWCHAR *a_wszText1, const TWCHAR *a_wszText2, TBOOL a_bEnabled)
{
    m_oValues.AddValue(a_wszText1, a_wszText2, a_bEnabled);
    m_oValues.Layout();
    UpdateSize();
}

void AGUIMenuChoice::UpdateScale(TFLOAT a_fDeltaTime)
{
    AGUIMenuEntry::UpdateScale(a_fDeltaTime);
}
