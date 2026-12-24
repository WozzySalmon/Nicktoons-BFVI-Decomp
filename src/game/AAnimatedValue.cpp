// A value that swings between two others.
#include <new>
#include "toshi/TEmptyName.h"
#include "toshi/TMemory.h"
#include "game/AAnimatedValue.h"

extern const TFLOAT g_fPi __asm__("lbl_80136CAC");
extern "C" TFLOAT fn_7F1E77A8(TFLOAT a_fValue); // acosf
extern "C" TFLOAT fn_7F1E8C84(TFLOAT a_fValue); // cosf

AAnimatedValueSettings::AAnimatedValueSettings()
    : m_fUnk00(1.0f), m_fUnk04(0.0f), m_fUnk08(0.0f), m_iUnk0C(0), m_fUnk10(1.0f), m_fUnk14(1.0f), m_iUnk18(1), m_iUnk1C(1)
{
}

AAnimatedValueSettings AAnimatedValueSettings::operator=(const AAnimatedValueSettings &a_rcOther)
{
    m_fUnk00 = a_rcOther.m_fUnk00;
    m_fUnk04 = a_rcOther.m_fUnk04;
    m_fUnk08 = a_rcOther.m_fUnk08;
    m_iUnk0C = a_rcOther.m_iUnk0C;
    m_fUnk10 = a_rcOther.m_fUnk10;
    m_fUnk14 = a_rcOther.m_fUnk14;
    m_iUnk18 = a_rcOther.m_iUnk18;
    m_iUnk1C = a_rcOther.m_iUnk1C;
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
    m_fRange = a_rcSettings.m_fUnk00 - a_rcSettings.m_fUnk04;
    m_fValue = (a_rcSettings.m_fUnk10 - a_rcSettings.m_fUnk04) / m_fRange;
    m_fFrequency = g_fPi / a_rcSettings.m_fUnk14;
    m_fStartTime = GetTime(m_fValue);
    if (m_oSettings.m_iUnk0C == 0) {
        switch (m_oSettings.m_iUnk18) {
        case 0:
            m_oSettings.m_fUnk08 = a_rcSettings.m_fUnk00;
            m_oSettings.m_iUnk0C = 1;
            break;
        case 1:
            m_oSettings.m_fUnk08 = a_rcSettings.m_fUnk04;
            m_oSettings.m_iUnk0C = 1;
            break;
        }
    }
    if (m_oSettings.m_iUnk0C == 1) {
        TFLOAT fTime = GetTime((m_oSettings.m_fUnk08 - a_rcSettings.m_fUnk04) / m_fRange);
        TFLOAT fUp = 2.0f * fTime;
        TFLOAT fDown = 2.0f * a_rcSettings.m_fUnk14 - fUp;
        if (fTime < m_fStartTime) {
            m_fEndTime = 2.0f * a_rcSettings.m_fUnk14 - fTime - m_fStartTime;
            if (a_rcSettings.m_iUnk1C > 1) {
                m_fEndTime += fUp * (a_rcSettings.m_iUnk1C - 1);
                m_fEndTime += fDown * (a_rcSettings.m_iUnk1C - 2);
            }
        } else {
            m_fEndTime = fTime - m_fStartTime;
            if (a_rcSettings.m_iUnk1C > 1) {
                m_fEndTime += fDown * (a_rcSettings.m_iUnk1C - 1);
                m_fEndTime += fUp * (a_rcSettings.m_iUnk1C - 2);
            }
        }
    }
}

TFLOAT AAnimatedValue::GetTime(TFLOAT a_fValue)
{
    TFLOAT fTime = 0.0f;
    switch (m_oSettings.m_iUnk18) {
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
    m_fValue = (m_oSettings.m_fUnk10 - m_oSettings.m_fUnk04) / m_fRange;
    m_fStartTime = GetTime(m_fValue);
}

void AAnimatedValue::Update(TFLOAT a_fDeltaTime)
{
    if (!m_bPlaying) {
        m_bFinished = TTRUE;
        return;
    }

    m_fTime += a_fDeltaTime;
    switch (m_oSettings.m_iUnk18) {
    case 0:
    case 2:
        m_fValue = 0.5f - fn_7F1E8C84(m_fFrequency * m_fTime + m_fStartTime) * 0.5f;
        break;
    case 1:
    case 3:
        m_fValue = fn_7F1E8C84(m_fFrequency * (m_fTime + m_fStartTime)) * 0.5f + 0.5f;
        break;
    }
    if ((m_oSettings.m_iUnk18 == 0 || m_oSettings.m_iUnk18 == 1) && m_fTime >= m_fEndTime) {
        m_bPlaying = TFALSE;
        m_bFinished = TTRUE;
        m_fValue = (m_oSettings.m_fUnk08 - m_oSettings.m_fUnk04) / m_fRange;
    } else {
        m_bFinished = TFALSE;
    }
}

TFLOAT AAnimatedValue::GetValue()
{
    return m_fValue * m_fRange + m_oSettings.m_fUnk04;
}

void AAnimatedValue::SetSettings(const AAnimatedValueSettings &a_rcSettings)
{
    m_oSettings = a_rcSettings;
    Init(m_oSettings);
}
