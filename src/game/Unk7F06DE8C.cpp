// An entry of a menu with values side by side.
#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F0665A4.h"
#include "game/TUnk7F06E174.h"

TUnk7F06DE8C::TUnk7F06DE8C(const TWCHAR *a_wszLabel, TINT a_iNumVisible, const TUnk7F06A4D8Style *a_pValueStyle, const TUnk7F06E174Style *a_pStyle)
    : TUnk7F06E174(a_wszLabel, a_pStyle), m_pValueStyle(a_pValueStyle), m_oValues(a_iNumVisible, a_pValueStyle)
{
    Init(a_wszLabel, a_iNumVisible);
}

TUnk7F06DE8C::~TUnk7F06DE8C()
{
    m_oValues.RemoveSelf();
}

void TUnk7F06DE8C::Init(const TWCHAR *a_wszLabel, TINT a_iNumVisible)
{
    m_oValues.SetAnchors(5, 5);
    m_oValues.SetActive(TFALSE);
    m_oValues.RemoveSelf();
    UpdateSize();
    m_oContent.AddChildTail(&m_oValues);
}

void TUnk7F06DE8C::SetEnabled(TBOOL a_bEnabled)
{
    m_oValues.SetActive(a_bEnabled);
    TUnk7F06E174::SetEnabled(a_bEnabled);
}

void TUnk7F06DE8C::Select()
{
    m_oValues.SetActive(TTRUE);
    TUnk7F06E174::Select();
}

void TUnk7F06DE8C::Deselect()
{
    m_oValues.SetActive(TFALSE);
    TUnk7F06E174::Deselect();
}

void TUnk7F06DE8C::AddValue(const TWCHAR *a_wszText, TBOOL a_bEnabled)
{
    m_oValues.AddValue(a_wszText, a_bEnabled);
    m_oValues.Layout();
    UpdateSize();
}

void TUnk7F06DE8C::AddValue(const TWCHAR *a_wszText1, const TWCHAR *a_wszText2, TBOOL a_bEnabled)
{
    m_oValues.AddValue(a_wszText1, a_wszText2, a_bEnabled);
    m_oValues.Layout();
    UpdateSize();
}

void TUnk7F06DE8C::UpdateScale(TFLOAT a_fDeltaTime)
{
    TUnk7F06E174::UpdateScale(a_fDeltaTime);
}
