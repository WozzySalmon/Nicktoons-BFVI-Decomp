// An entry of a menu with values one below the other.
#include <new>
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/GUIHelpers.h"
#include "game/AGUIMenuEntry.h"

AGUIMenuList::AGUIMenuList(const TWCHAR *a_wszLabel, TINT a_iNumVisible, const AGUIValueListStyle *a_pValueStyle, const AGUIMenuEntryStyle *a_pStyle)
    : AGUIMenuEntry(a_wszLabel, a_pStyle), m_pValueStyle(a_pValueStyle), m_oValues(a_iNumVisible, a_pValueStyle)
{
    Init(a_wszLabel, a_iNumVisible);
}

AGUIMenuList::~AGUIMenuList()
{
    m_oValues.RemoveSelf();
}

void AGUIMenuList::Init(const TWCHAR *a_wszLabel, TINT a_iNumVisible)
{
    m_oValues.SetAnchors(T2GUIATTACHMENT_MIDDLECENTER, T2GUIATTACHMENT_MIDDLECENTER);
    m_oValues.SetActive(TFALSE);
    m_oValues.RemoveSelf();
    UpdateSize();
    m_oContent.AddChildTail(&m_oValues);
}

void AGUIMenuList::SetEnabled(TBOOL a_bEnabled)
{
    m_oValues.SetActive(a_bEnabled);
    AGUIMenuEntry::SetEnabled(a_bEnabled);
}

void AGUIMenuList::Select()
{
    m_oValues.SetActive(TTRUE);
    AGUIMenuEntry::Select();
}

void AGUIMenuList::Deselect()
{
    m_oValues.SetActive(TFALSE);
    AGUIMenuEntry::Deselect();
}

void AGUIMenuList::AddValue(const TWCHAR *a_wszText, TBOOL a_bEnabled)
{
    m_oValues.AddValue(a_wszText, a_bEnabled);
}

void AGUIMenuList::UpdateLayout()
{
    m_oValues.Layout();
    UpdateSize();
}

void AGUIMenuList::UpdateScale(TFLOAT a_fDeltaTime)
{
    AGUIMenuEntry::UpdateScale(a_fDeltaTime);
    SetElementScale(m_oValues.GetChosenElement(), 1.0f, m_oScale.GetValue());
}
