// Moving texture coordinates (OpenToshi's AUVAnimation).
#include <new>
#include "game/AUVAnimation.h"
#include "game/ARandom.h"
#include "toshi/TMaterialLibrary.h"
#include "toshi/TMathConstants.h"

extern "C" TFLOAT sinf(TFLOAT a_fValue);

AUVAnimation::AUVAnimation()
{
    m_eType = TYPE_UNSET;
    m_uiLastFrame = 0;
}

void AUVAnimation::SetupOffset()
{
    m_fUOffset = 0.0f;
    m_fVOffset = 0.0f;
    m_eType = TYPE_UVOFFSET;
}

void AUVAnimation::Update(const TMaterialTableEntry &a_rcEntry, TFLOAT &a_rfU, TFLOAT &a_rfV, TUINT a_uiFrame, TFLOAT a_fDeltaTime)
{
    switch (m_eType) {
    case TYPE_UVOFFSET:
        UpdateUVOffset(a_rcEntry, a_rfU, a_rfV, a_uiFrame, a_fDeltaTime);
        break;
    case TYPE_SPRITE:
        UpdateSprite(a_rcEntry, a_rfU, a_rfV, a_uiFrame, a_fDeltaTime);
        break;
    }
}

void AUVAnimation::UpdateUVOffset(const TMaterialTableEntry &a_rcEntry, TFLOAT &a_rfU, TFLOAT &a_rfV, TUINT a_uiFrame, TFLOAT a_fDeltaTime)
{
    if (m_uiLastFrame == a_uiFrame) {
        a_rfU = m_fUOffset;
        a_rfV = m_fVOffset;
        return;
    }

    m_uiLastFrame = a_uiFrame;

    switch (a_rcEntry.m_iUFunction) {
    case TMaterialTableEntry::UVFunction_Sawtooth:
        a_rfU = Sawtooth(m_fUOffset, a_rcEntry.m_fUParam1 * a_fDeltaTime);
        break;
    case TMaterialTableEntry::UVFunction_Sine:
        a_rfU = Sine(m_fUOffset, a_rcEntry.m_fUParam1, a_rcEntry.m_fUParam2, a_fDeltaTime);
        break;
    case TMaterialTableEntry::UVFunction_Triangle:
        a_rfU = Triangle(m_fUOffset, a_rcEntry.m_fUParam1, a_rcEntry.m_fUParam2, a_fDeltaTime);
        break;
    case TMaterialTableEntry::UVFunction_Square:
        a_rfU = Square(m_fUOffset, a_rcEntry.m_fUParam1, a_rcEntry.m_fUParam2, a_fDeltaTime);
        break;
    }

    switch (a_rcEntry.m_iVFunction) {
    case TMaterialTableEntry::UVFunction_Sawtooth:
        a_rfV = Sawtooth(m_fVOffset, a_rcEntry.m_fVParam1 * a_fDeltaTime);
        break;
    case TMaterialTableEntry::UVFunction_Sine:
        a_rfV = Sine(m_fVOffset, a_rcEntry.m_fVParam1, a_rcEntry.m_fVParam2, a_fDeltaTime);
        break;
    case TMaterialTableEntry::UVFunction_Triangle:
        a_rfV = Triangle(m_fVOffset, a_rcEntry.m_fVParam1, a_rcEntry.m_fVParam2, a_fDeltaTime);
        break;
    case TMaterialTableEntry::UVFunction_Square:
        a_rfV = Square(m_fVOffset, a_rcEntry.m_fVParam1, a_rcEntry.m_fVParam2, a_fDeltaTime);
        break;
    }
}

TFLOAT AUVAnimation::Sawtooth(TFLOAT &a_rfTime, TFLOAT a_fDeltaTime)
{
    a_rfTime += a_fDeltaTime;
    while (a_rfTime < 0.0f)
        a_rfTime += 1.0f;
    while (a_rfTime > 1.0f)
        a_rfTime -= 1.0f;
    return a_rfTime;
}

TFLOAT AUVAnimation::Sine(TFLOAT &a_rfTime, TFLOAT a_fPeriod, TFLOAT a_fAmplitude, TFLOAT a_fDeltaTime)
{
    a_rfTime += a_fDeltaTime * g_fTwoPi / a_fPeriod;
    while (g_fTwoPi <= a_rfTime)
        a_rfTime -= g_fTwoPi;
    return a_fAmplitude * sinf(a_rfTime);
}

TFLOAT AUVAnimation::Triangle(TFLOAT &a_rfTime, TFLOAT a_fPeriod, TFLOAT a_fAmplitude, TFLOAT a_fDeltaTime)
{
    a_rfTime += a_fDeltaTime / a_fPeriod;
    while (a_rfTime >= 1.0f)
        a_rfTime -= 1.0f;

    if (a_rfTime < 0.25f) {
        TFLOAT fSlope = a_fAmplitude * 4.0f;
        return a_rfTime * fSlope;
    }
    if (a_rfTime < 0.5f)
        return a_fAmplitude * (2.0f - a_rfTime * 4.0f);
    if (a_rfTime < 0.75f)
        return -a_fAmplitude * (a_rfTime * 4.0f - 2.0f);
    return -a_fAmplitude * (4.0f - a_rfTime * 4.0f);
}

TFLOAT AUVAnimation::Square(TFLOAT &a_rfTime, TFLOAT a_fPeriod, TFLOAT a_fAmplitude, TFLOAT a_fDeltaTime)
{
    a_rfTime += a_fDeltaTime / a_fPeriod;
    while (a_rfTime >= 1.0f)
        a_rfTime -= 1.0f;
    if (a_rfTime >= 0.5f)
        return -a_fAmplitude;
    return a_fAmplitude;
}

void AUVAnimation::SetupSprite(TBOOL a_bRandom)
{
    m_bRandom = a_bRandom;
    m_fSpriteTime = 0.0f;
    m_iSpriteFrame = 0;
    m_eType = TYPE_SPRITE;
}

void AUVAnimation::SetupNone()
{
    m_eType = TYPE_NONE;
}

void AUVAnimation::UpdateSprite(const TMaterialTableEntry &a_rcEntry, TFLOAT &a_rfU, TFLOAT &a_rfV, TUINT a_uiFrame, TFLOAT a_fDeltaTime)
{
    TINT iColumns = a_rcEntry.m_iUFunction;
    TINT iRows = a_rcEntry.m_iVFunction;

    if (m_uiLastFrame < a_uiFrame) {
        m_fSpriteTime += a_fDeltaTime;
        TINT iFrames = iColumns * iRows;
        TFLOAT fFrameTime = 1.0f / a_rcEntry.m_fUParam1;
        while (fFrameTime <= m_fSpriteTime) {
            m_fSpriteTime -= fFrameTime;
            if (m_bRandom) {
                TINT iFrame;
                do {
                    iFrame = ARandom::GetSingleton()->m_oRandom.GetInt(iFrames);
                } while (iFrame == m_iSpriteFrame);
                m_iSpriteFrame = iFrame;
            } else {
                m_iSpriteFrame = (m_iSpriteFrame + 1) % iFrames;
            }
        }
    }

    a_rfU = (TFLOAT)(m_iSpriteFrame % iColumns) * (1.0f / (TFLOAT)iColumns);
    a_rfV = (TFLOAT)(m_iSpriteFrame / iColumns) * (1.0f / (TFLOAT)iRows);
    m_uiLastFrame = a_uiFrame;
}
