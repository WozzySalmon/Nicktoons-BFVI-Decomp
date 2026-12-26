// A value that swings between two others.
#include <new>
#include "toshi/TEmptyName.h"
#include "toshi/TMemory.h"
#include "game/AAnimatedValue.h"
#include "toshi/TMathConstants.h"

extern "C" TFLOAT __ieee754_acosf(TFLOAT a_fValue); // acosf
extern "C" TFLOAT cosf(TFLOAT a_fValue);

AAnimatedValueSettings::AAnimatedValueSettings()
    : m_fMax(1.0f), m_fMin(0.0f), m_fStopValue(0.0f), m_iHasStopValue(0), m_fStartValue(1.0f), m_fPeriod(1.0f), m_iMode(1), m_iCount(1)
{
}

AAnimatedValueSettings AAnimatedValueSettings::operator=(const AAnimatedValueSettings &a_rcOther)
{
    m_fMax = a_rcOther.m_fMax;
    m_fMin = a_rcOther.m_fMin;
    m_fStopValue = a_rcOther.m_fStopValue;
    m_iHasStopValue = a_rcOther.m_iHasStopValue;
    m_fStartValue = a_rcOther.m_fStartValue;
    m_fPeriod = a_rcOther.m_fPeriod;
    m_iMode = a_rcOther.m_iMode;
    m_iCount = a_rcOther.m_iCount;
    return *this;
}

AAnimatedValue::AAnimatedValue()
    : m_fValue(0.0f), m_fRange(0.0f), m_fFrequency(0.0f), m_fStartTime(0.0f), m_fTime(0.0f), m_fEndTime(0.0f), m_bPlaying(TFALSE)
{
    Init(m_oSettings);
}

AAnimatedValue::~AAnimatedValue()
{
}

void AAnimatedValue::Init(const AAnimatedValueSettings &a_rcSettings)
{
    m_fRange = a_rcSettings.m_fMax - a_rcSettings.m_fMin;
    m_fValue = (a_rcSettings.m_fStartValue - a_rcSettings.m_fMin) / m_fRange;
    m_fFrequency = g_fPi / a_rcSettings.m_fPeriod;
    m_fStartTime = GetTime(m_fValue);
    if (m_oSettings.m_iHasStopValue == 0) {
        switch (m_oSettings.m_iMode) {
        case AAnimatedValueSettings::MODE_Up:
            m_oSettings.m_fStopValue = a_rcSettings.m_fMax;
            m_oSettings.m_iHasStopValue = 1;
            break;
        case AAnimatedValueSettings::MODE_Down:
            m_oSettings.m_fStopValue = a_rcSettings.m_fMin;
            m_oSettings.m_iHasStopValue = 1;
            break;
        }
    }
    if (m_oSettings.m_iHasStopValue == 1) {
        TFLOAT fTime = GetTime((m_oSettings.m_fStopValue - a_rcSettings.m_fMin) / m_fRange);
        TFLOAT fUp = 2.0f * fTime;
        TFLOAT fDown = 2.0f * a_rcSettings.m_fPeriod - fUp;
        if (fTime < m_fStartTime) {
            m_fEndTime = 2.0f * a_rcSettings.m_fPeriod - fTime - m_fStartTime;
            if (a_rcSettings.m_iCount > 1) {
                m_fEndTime += fUp * (a_rcSettings.m_iCount - 1);
                m_fEndTime += fDown * (a_rcSettings.m_iCount - 2);
            }
        } else {
            m_fEndTime = fTime - m_fStartTime;
            if (a_rcSettings.m_iCount > 1) {
                m_fEndTime += fDown * (a_rcSettings.m_iCount - 1);
                m_fEndTime += fUp * (a_rcSettings.m_iCount - 2);
            }
        }
    }
}

TFLOAT AAnimatedValue::GetTime(TFLOAT a_fValue)
{
    TFLOAT fTime = 0.0f;
    switch (m_oSettings.m_iMode) {
    case AAnimatedValueSettings::MODE_Up:
    case AAnimatedValueSettings::MODE_LoopFromMin:
        fTime = __ieee754_acosf((a_fValue - 0.5f) * -2.0f) / m_fFrequency;
        break;
    case AAnimatedValueSettings::MODE_Down:
    case AAnimatedValueSettings::MODE_LoopFromMax:
        fTime = __ieee754_acosf((a_fValue - 0.5f) * 2.0f) / m_fFrequency;
        break;
    }
    return fTime;
}

void AAnimatedValue::SetPlaying(TBOOL a_bPlaying, TBOOL a_bReset)
{
    if (a_bReset == TTRUE)
        Reset();
    m_bPlaying = a_bPlaying;
    m_bFinished = TFALSE;
}

void AAnimatedValue::Reset()
{
    m_fTime = 0.0f;
    m_fValue = (m_oSettings.m_fStartValue - m_oSettings.m_fMin) / m_fRange;
    m_fStartTime = GetTime(m_fValue);
}

void AAnimatedValue::Update(TFLOAT a_fDeltaTime)
{
    if (!m_bPlaying) {
        m_bFinished = TTRUE;
        return;
    }

    m_fTime += a_fDeltaTime;
    switch (m_oSettings.m_iMode) {
    case AAnimatedValueSettings::MODE_Up:
    case AAnimatedValueSettings::MODE_LoopFromMin:
        m_fValue = 0.5f - cosf(m_fFrequency * m_fTime + m_fStartTime) * 0.5f;
        break;
    case AAnimatedValueSettings::MODE_Down:
    case AAnimatedValueSettings::MODE_LoopFromMax:
        m_fValue = cosf(m_fFrequency * (m_fTime + m_fStartTime)) * 0.5f + 0.5f;
        break;
    }
    if ((m_oSettings.m_iMode == AAnimatedValueSettings::MODE_Up || m_oSettings.m_iMode == AAnimatedValueSettings::MODE_Down) && m_fTime >= m_fEndTime) {
        m_bPlaying = TFALSE;
        m_bFinished = TTRUE;
        m_fValue = (m_oSettings.m_fStopValue - m_oSettings.m_fMin) / m_fRange;
    } else {
        m_bFinished = TFALSE;
    }
}

TFLOAT AAnimatedValue::GetValue()
{
    return m_fValue * m_fRange + m_oSettings.m_fMin;
}

void AAnimatedValue::SetSettings(const AAnimatedValueSettings &a_rcSettings)
{
    m_oSettings = a_rcSettings;
    Init(m_oSettings);
}
