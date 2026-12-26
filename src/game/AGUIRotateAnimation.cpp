// An animation that turns GUI elements round.
#include <new>
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/AGUIRotateAnimation.h"
#include "toshi/T2GUIElement.h"
#include "game/AGUIManager.h"
#include "toshi/TMathConstants.h"


AGUIRotateAnimation::AGUIRotateAnimation()
    : AGUIAnimation(TNULL), m_bForwards(TTRUE), m_bRemoveScale(TFALSE), m_fUnused80(1.0f), m_fUnused84(0.0f)
{
    Init();
}

AGUIRotateAnimation::~AGUIRotateAnimation()
{
}

void AGUIRotateAnimation::Init()
{
    AAnimatedValueSettings oSettings;
    TBOOL bForwards;
    TFLOAT fUnused;
    GetDefaults(oSettings, bForwards, fUnused);
    Start(oSettings, TNULL, bForwards, fUnused);
}

void AGUIRotateAnimation::Start(const AAnimatedValueSettings &a_rcSettings, T2GUIElement *a_pElement, TBOOL a_bForwards, TFLOAT a_fUnused80)
{
    m_oValue.SetSettings(a_rcSettings);
    AddElement(a_pElement);
    m_bForwards = a_bForwards;
    m_fUnused80 = a_fUnused80;
    m_oValue.SetPlaying(TTRUE, TFALSE);
}

void AGUIRotateAnimation::Update(TFLOAT a_fDeltaTime)
{
    if (m_bPlaying) {
        m_oValue.Update(a_fDeltaTime);
        TINT iNumElements = m_oElements.Size();
        TFLOAT fDirection = 1.0f;
        if (!m_bForwards)
            fDirection = -1.0f;
        for (TINT i = 0; i < iNumElements; i++) {
            T2GUIElement *pElement = GetElement(i);
            if (m_bRemoveScale == TTRUE) {
                pElement->m_oTransform.m_aVectors[0].Set(1.0f, 0.0f);
                pElement->m_oTransform.m_aVectors[1].Set(0.0f, 1.0f);
            }
            pElement->m_oTransform.Rotate(m_oValue.GetValue() * fDirection * 2.0f * g_fPi);
        }
        if (m_oValue.IsFinished() == TTRUE)
            SetPlaying(TFALSE);
    }
}

void AGUIRotateAnimation::GetDefaults(AAnimatedValueSettings &a_rSettings, TBOOL &a_rbForwards, TFLOAT &a_rfUnused)
{
    a_rSettings.m_iHasStopValue = 1;
    a_rSettings.m_iMode = AAnimatedValueSettings::MODE_Up;
    a_rSettings.m_fMax = 1.0f;
    a_rSettings.m_fPeriod = AGUIManager::ms_pSingleton->m_pData->m_fRotateSpeed;
    a_rSettings.m_fMin = 0.0f;
    a_rSettings.m_fStartValue = 0.0f;
    a_rSettings.m_fStopValue = 1.0f;
    a_rbForwards = AGUIManager::ms_pSingleton->m_pData->m_bRotateBackwards == TFALSE;
    a_rfUnused = AGUIManager::ms_pSingleton->m_pData->m_fRotateUnused758;
}

void AGUIRotateAnimation::Reset()
{
    m_fUnused84 = 0.0f;
    m_oValue.Reset();
}

// A removed function; only its number is left.
static TSTRIPPED TFLOAT AGUIRotateAnimation_Stripped() { return 0.0f; }

void AGUIRotateAnimation::SetPlaying(TBOOL a_bPlaying)
{
    m_oValue.SetPlaying(a_bPlaying, TFALSE);
    m_bPlaying = a_bPlaying;
}
