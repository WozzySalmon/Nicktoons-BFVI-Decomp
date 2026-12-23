// An entry of a menu with a choice of two.
#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F0665A4.h"
#include "game/TUnk7F06E174.h"

TUnk7F06CD00::~TUnk7F06CD00()
{
    m_oChoice.RemoveSelf();
}

void TUnk7F06CD00::SetEnabled(TBOOL a_bEnabled)
{
    m_oChoice.SetActive(a_bEnabled);
    TUnk7F06E174::SetEnabled(a_bEnabled);
}

void TUnk7F06CD00::Select()
{
    m_oChoice.SetActive(TTRUE);
    TUnk7F06E174::Select();
}

void TUnk7F06CD00::Deselect()
{
    m_oChoice.SetActive(TFALSE);
    TUnk7F06E174::Deselect();
}

TUnk7F18BD34 *TUnk7F06CD00::GetValueElement()
{
    return &m_oChoice;
}
