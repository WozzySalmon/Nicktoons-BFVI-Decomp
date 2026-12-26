// Two texts one of which is chosen.
#include <new>
#include "toshi/TMemory.h"
#include "game/AInputMap.h"
#include "game/GUIHelpers.h"
#include "game/AGUIToggle.h"
#include "game/AInputManager2.h"

// Removed functions; only their numbers are left.
static TSTRIPPED TFLOAT AGUIToggle_Stripped1() { return 0.0f; }
static TSTRIPPED TFLOAT AGUIToggle_Stripped2() { return 0.0f; }
static TSTRIPPED TFLOAT AGUIToggle_Stripped3() { return 0.0f; }
static TSTRIPPED TFLOAT AGUIToggle_Stripped4(TFLOAT a_fValue) { return a_fValue > 0.0f ? a_fValue : 1.0f; }

AGUIToggle::~AGUIToggle()
{
    m_oText1.RemoveSelf();
    m_oText2.RemoveSelf();
}

void AGUIToggle::SetActive(TBOOL a_bActive)
{
    m_bActive = a_bActive;
    Choose(m_iChoice);
}

void AGUIToggle::Tick(TFLOAT a_fDeltaTime)
{
    if (m_bActive) {
        if (m_fDelay > 0.0f) {
            m_fDelay -= a_fDeltaTime;
        } else {
            UpdateInput(a_fDeltaTime);
            T2GUIElement::Tick(a_fDeltaTime);
        }
    }
}

void AGUIToggle::UpdateInput(TFLOAT a_fDeltaTime)
{
    AInputManager2 *pInput = AInputManager2::ms_pSingleton;
    if (pInput->GetButtonDown(AInputMap::ACTION_Left) == TTRUE) {
        if (m_iChoice == 0)
            Choose(1);
        else if (m_iChoice == 1)
            Choose(0);
        m_fDelay = 0.2f;
    } else if (pInput->GetButtonDown(AInputMap::ACTION_Right) == TTRUE) {
        if (m_iChoice == 1)
            Choose(0);
        else if (m_iChoice == 0)
            Choose(1);
        m_fDelay = 0.2f;
    }
}

void AGUIToggle::Choose(TINT a_iChoice)
{
    m_iChoice = a_iChoice;
    if (m_bActive) {
        TUINT32 uiChosen = PackColour(m_pStyle->m_afSelectedColour[0], m_pStyle->m_afSelectedColour[1], m_pStyle->m_afSelectedColour[2], 1.0f);
        TUINT32 uiOther = PackColour(m_pStyle->m_afHighlightedColour[0], m_pStyle->m_afHighlightedColour[1], m_pStyle->m_afHighlightedColour[2], 1.0f);
        if (a_iChoice == 0) {
            m_oText1.SetColour(uiChosen);
            m_oText2.SetColour(uiOther);
        } else if (a_iChoice == 1) {
            m_oText1.SetColour(uiOther);
            m_oText2.SetColour(uiChosen);
        }
    } else {
        TUINT32 uiOther = PackColour(m_pStyle->m_afPressedColour[0], m_pStyle->m_afPressedColour[1], m_pStyle->m_afPressedColour[2], 1.0f);
        TUINT32 uiChosen = PackColour(m_pStyle->m_afColour[0], m_pStyle->m_afColour[1], m_pStyle->m_afColour[2], 1.0f);
        if (a_iChoice == 0) {
            m_oText1.SetColour(uiChosen);
            m_oText2.SetColour(uiOther);
        } else if (a_iChoice == 1) {
            m_oText1.SetColour(uiOther);
            m_oText2.SetColour(uiChosen);
        }
    }
}
