// A bar with a knob.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/AInputMap.h"
#include "game/GUICommon.h"
#include "game/SoundFunctions.h"
#include "toshi/T2GUITextureSectionManager.h"
#include "game/GUIHelpers.h"
#include "game/AGUISlider.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"

AGUISlider::AGUISlider()
    : m_bActive(TTRUE), m_pStyle(&AGUIManager::ms_pSingleton->m_pData->m_oDefaultSlider), m_fDelay(0.2f), m_fValue(0.0f), m_bSound(TTRUE)
{
    Create();
}

// A removed function; only its numbers are left (as another constructor's).
static TSTRIPPED TFLOAT AGUISlider_Stripped(TFLOAT a_fValue) { return a_fValue > 0.2f ? a_fValue : 0.0f; }

AGUISlider::~AGUISlider()
{
    m_oLeft.RemoveSelf();
    m_oRight.RemoveSelf();
    m_oKnob.RemoveSelf();
    m_oMiddle.RemoveSelf();
}

void AGUISlider::Tick(TFLOAT a_fDeltaTime)
{
    UpdateInput(a_fDeltaTime);
    T2GUIElement::Tick(a_fDeltaTime);
}

void AGUISlider::Create()
{
    SetPictureSection(&m_oLeft, T2GUITextureSectionManager::GetTextureSection(m_pStyle->m_szLeft));
    m_oLeft.SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLERIGHT);

    SetPictureSection(&m_oMiddle, T2GUITextureSectionManager::GetTextureSection(m_pStyle->m_szMiddle));
    m_oMiddle.SetAnchors(T2GUIATTACHMENT_MIDDLECENTER, T2GUIATTACHMENT_MIDDLECENTER);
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
    m_oRight.SetAnchors(T2GUIATTACHMENT_MIDDLERIGHT, T2GUIATTACHMENT_MIDDLELEFT);

    SetPictureSection(&m_oKnob, T2GUITextureSectionManager::GetTextureSection(m_pStyle->m_szKnob));
    m_oKnob.SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLECENTER);

    m_oLeft.RemoveSelf();
    m_oRight.RemoveSelf();
    m_oKnob.RemoveSelf();
    m_oMiddle.RemoveSelf();
    m_oMiddle.AddChildTail(&m_oLeft);
    m_oMiddle.AddChildTail(&m_oRight);
    m_oMiddle.AddChildTail(&m_oKnob);
    AddChildTail(&m_oMiddle);
}

void AGUISlider::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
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

void AGUISlider::UpdateInput(TFLOAT a_fDeltaTime)
{
    if (m_bActive) {
        if (m_fDelay > 0.0f) {
            m_fDelay -= a_fDeltaTime;
        } else {
            AInputManager2 *pInput = AInputManager2::ms_pSingleton;
            if (pInput->GetButtonDown(AInputMap::ACTION_Left) == TTRUE) {
                Step(STEP_Left);
                m_fDelay = 0.2f;
            } else if (pInput->GetButtonDown(AInputMap::ACTION_Right) == TTRUE) {
                Step(STEP_Right);
                m_fDelay = 0.2f;
            }
        }
    }
}

void AGUISlider::Step(TINT a_iDirection)
{
    if (m_bSound == TTRUE)
        PlaySound(6, -1);
    TFLOAT fStep = 0.1f;
    TFLOAT fX, fY;
    m_oKnob.GetTransform().GetTranslation(fX, fY);
    TFLOAT fWidth, fHeight;
    m_oMiddle.GetDimensions(fWidth, fHeight);
    TFLOAT fNewX;
    switch (a_iDirection) {
    case STEP_Left:
        fNewX = fX - fWidth * fStep;
        m_fValue -= fStep;
        break;
    case STEP_Right:
        fNewX = fX + fWidth * fStep;
        m_fValue += fStep;
        break;
    }
    TMath::Clip(fNewX, 0.0f, fWidth);
    TMath::Clip(m_fValue, 0.0f, 1.0f);
    m_oKnob.SetTransform(fNewX, fY, 0.0f);
}

void AGUISlider::MoveKnob(TFLOAT a_fValue)
{
    TFLOAT fX, fY;
    m_oKnob.GetTransform().GetTranslation(fX, fY);
    TFLOAT fWidth, fHeight;
    m_oMiddle.GetDimensions(fWidth, fHeight);
    m_oKnob.SetTransform(a_fValue * fWidth, fY, 0.0f);
}

void AGUISlider::SetValue(TFLOAT a_fValue)
{
    TMath::Clip(a_fValue, 0.0f, 1.0f);
    m_fValue = a_fValue;
    MoveKnob(a_fValue);
}

void AGUISlider::SetStyle(const AGUISliderStyle *a_pStyle)
{
    m_pStyle = a_pStyle;
    Create();
}
