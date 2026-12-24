// An entry of a menu with a choice of two.
#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F0665A4.h"
#include "game/AGUIMenuEntry.h"

AGUIMenuToggle::~AGUIMenuToggle()
{
    m_oChoice.RemoveSelf();
}

void AGUIMenuToggle::SetEnabled(TBOOL a_bEnabled)
{
    m_oChoice.SetActive(a_bEnabled);
    AGUIMenuEntry::SetEnabled(a_bEnabled);
}

void AGUIMenuToggle::Select()
{
    m_oChoice.SetActive(TTRUE);
    AGUIMenuEntry::Select();
}

void AGUIMenuToggle::Deselect()
{
    m_oChoice.SetActive(TFALSE);
    AGUIMenuEntry::Deselect();
}

T2GUIElement *AGUIMenuToggle::GetValueElement()
{
    return &m_oChoice;
}
