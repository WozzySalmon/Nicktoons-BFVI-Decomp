// A bar with a knob.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/SoundFunctions.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk7F0665A4.h"
#include "game/TUnk7F071360.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"

TUnk7F071360::TUnk7F071360()
    : m_bActive(TTRUE), m_pStyle(&AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk558), m_fDelay(0.2f), m_fValue(0.0f), m_bSound(TTRUE)
{
    Create();
}

// A removed function; only its numbers are left (as another constructor's).
static TSTRIPPED TFLOAT TUnk7F071360_Stripped(TFLOAT a_fValue) { return a_fValue > 0.2f ? a_fValue : 0.0f; }

TUnk7F071360::~TUnk7F071360()
{
    m_oLeft.RemoveSelf();
    m_oRight.RemoveSelf();
    m_oKnob.RemoveSelf();
    m_oMiddle.RemoveSelf();
}

void TUnk7F071360::Tick(TFLOAT a_fDeltaTime)
{
    UpdateInput(a_fDeltaTime);
    T2GUIElement::Tick(a_fDeltaTime);
}

void TUnk7F071360::Create()
{
    SetPictureSection(&m_oLeft, T2GUITextureSectionManager::GetTextureSection(m_pStyle->m_szLeft));
    m_oLeft.SetAnchors(3, 5);

    SetPictureSection(&m_oMiddle, T2GUITextureSectionManager::GetTextureSection(m_pStyle->m_szMiddle));
    m_oMiddle.SetAnchors(4, 4);
    if (m_pStyle->m_fWidth != -1.0f) {
        TFLOAT fLeftWidth, fLeftHeight;
        m_oLeft.GetDimensions(fLeftWidth, fLeftHeight);
        TFLOAT fMiddleWidth, fMiddleHeight;
        m_oMiddle.GetDimensions(fMiddleWidth, fMiddleHeight);
        TFLOAT fRightWidth, fRightHeight;
        m_oRight.GetDimensions(fRightWidth, fRightHeight);
        fMiddleWidth = m_pStyle->m_fWidth - (fLeftWidth + fRightWidth);
        m_oMiddle.SetDimensions(fMiddleWidth, fMiddleHeight);
    }

    SetPictureSection(&m_oRight, T2GUITextureSectionManager::GetTextureSection(m_pStyle->m_szRight));
    m_oRight.SetAnchors(5, 3);

    SetPictureSection(&m_oKnob, T2GUITextureSectionManager::GetTextureSection(m_pStyle->m_szKnob));
    m_oKnob.SetAnchors(3, 4);

    m_oLeft.RemoveSelf();
    m_oRight.RemoveSelf();
    m_oKnob.RemoveSelf();
    m_oMiddle.RemoveSelf();
    m_oMiddle.AddChildTail(&m_oLeft);
    m_oMiddle.AddChildTail(&m_oRight);
    m_oMiddle.AddChildTail(&m_oKnob);
    AddChildTail(&m_oMiddle);
}

void TUnk7F071360::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    TFLOAT fLeftWidth, fLeftHeight;
    m_oLeft.GetDimensions(fLeftWidth, fLeftHeight);
    TFLOAT fMiddleWidth, fMiddleHeight;
    m_oMiddle.GetDimensions(fMiddleWidth, fMiddleHeight);
    TFLOAT fRightWidth, fRightHeight;
    m_oRight.GetDimensions(fRightWidth, fRightHeight);
    a_rfWidth = fLeftWidth + fMiddleWidth + fRightWidth;
    a_rfHeight = TMath::Max(fLeftHeight, fMiddleHeight, fRightHeight);
}

void TUnk7F071360::UpdateInput(TFLOAT a_fDeltaTime)
{
    if (m_bActive) {
        if (m_fDelay > 0.0f) {
            m_fDelay -= a_fDeltaTime;
        } else {
            AInputManager2 *pInput = AInputManager2::ms_pSingleton;
            if (pInput->GetButtonDown(4) == TTRUE) {
                Step(0);
                m_fDelay = 0.2f;
            } else if (pInput->GetButtonDown(5) == TTRUE) {
                Step(1);
                m_fDelay = 0.2f;
            }
        }
    }
}

void TUnk7F071360::Step(TINT a_iDirection)
{
    if (m_bSound == TTRUE)
        fn_7F015A34(6, -1);
    TFLOAT fStep = 0.1f;
    TFLOAT fX, fY;
    m_oKnob.GetTransform().GetTranslation(fX, fY);
    TFLOAT fWidth, fHeight;
    m_oMiddle.GetDimensions(fWidth, fHeight);
    TFLOAT fNewX;
    switch (a_iDirection) {
    case 0:
        fNewX = fX - fWidth * fStep;
        m_fValue -= fStep;
        break;
    case 1:
        fNewX = fX + fWidth * fStep;
        m_fValue += fStep;
        break;
    }
    TMath::Clip(fNewX, 0.0f, fWidth);
    TMath::Clip(m_fValue, 0.0f, 1.0f);
    m_oKnob.SetTransform(fNewX, fY, 0.0f);
}

void TUnk7F071360::MoveKnob(TFLOAT a_fValue)
{
    TFLOAT fX, fY;
    m_oKnob.GetTransform().GetTranslation(fX, fY);
    TFLOAT fWidth, fHeight;
    m_oMiddle.GetDimensions(fWidth, fHeight);
    m_oKnob.SetTransform(a_fValue * fWidth, fY, 0.0f);
}

void TUnk7F071360::SetValue(TFLOAT a_fValue)
{
    TMath::Clip(a_fValue, 0.0f, 1.0f);
    m_fValue = a_fValue;
    MoveKnob(a_fValue);
}

void TUnk7F071360::SetStyle(const TUnk7F071360Style *a_pStyle)
{
    m_pStyle = a_pStyle;
    Create();
}
