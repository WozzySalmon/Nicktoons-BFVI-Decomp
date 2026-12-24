// A value that swings between two others.
#include <new>
#include "toshi/TEmptyName.h"
#include "toshi/TMemory.h"
#include "game/AAnimatedValue.h"

extern const TFLOAT g_fPi __asm__("lbl_80136CAC");
extern "C" TFLOAT fn_7F1E77A8(TFLOAT a_fValue); // acosf
extern "C" TFLOAT fn_7F1E8C84(TFLOAT a_fValue); // cosf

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
        case 0:
            m_oSettings.m_fStopValue = a_rcSettings.m_fMax;
            m_oSettings.m_iHasStopValue = 1;
            break;
        case 1:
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
    case 0:
    case 2:
        fTime = fn_7F1E77A8((a_fValue - 0.5f) * -2.0f) / m_fFrequency;
        break;
    case 1:
    case 3:
        fTime = fn_7F1E77A8((a_fValue - 0.5f) * 2.0f) / m_fFrequency;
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
    case 0:
    case 2:
        m_fValue = 0.5f - fn_7F1E8C84(m_fFrequency * m_fTime + m_fStartTime) * 0.5f;
        break;
    case 1:
    case 3:
        m_fValue = fn_7F1E8C84(m_fFrequency * (m_fTime + m_fStartTime)) * 0.5f + 0.5f;
        break;
    }
    if ((m_oSettings.m_iMode == 0 || m_oSettings.m_iMode == 1) && m_fTime >= m_fEndTime) {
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
