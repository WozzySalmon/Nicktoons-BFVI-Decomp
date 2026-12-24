// Unit 0x7F01C094-0x7F01C5A0: the sound list on the screen
// (include/game/TUnk7F01C094.h).
#include <new>
#include "game/TUnk7F01C094.h"
#include "toshi/TMath.h"
#include "toshi/TStringManager.h"
#include "toshi/T2GlobalAllocator.h"

extern T2GlobalAllocator lbl_80136388;

// FMOD's memory now and at most.
void GetSoundMemoryStats(TINT &a_riCurrent, TINT &a_riMax) __asm__("GetSoundMemoryStats__FRiT0");

// The linker left the constructor out; its two constants are left (the values
// they went to are a guess).
TSTRIPPED TUnk7F01C094::TUnk7F01C094()
    : m_oEntries(&lbl_80136388, 0, NUM_ROWS), m_fTextTimer(0.25f), m_fMemoryTimer(5.8f)
{
}

TUnk7F01C094::~TUnk7F01C094()
{
    RemoveTexts();
    m_oEntries.Clear();
}

void TUnk7F01C094::Tick(TFLOAT a_fDeltaTime)
{
    m_fMemoryTimer -= a_fDeltaTime;
    m_fTextTimer -= a_fDeltaTime;
    if (m_fTextTimer > 0.0f)
        return;
    TINT iNumEntries = m_oEntries.Size();
    TINT iRow = 0;
    for (TINT i = 0; i < NUM_ROWS; i++) {
        m_aNames[i].m_oText.SetText(TS16_LITERAL("\000"));
        m_aValues[i].m_oText.SetText(TS16_LITERAL("\000"));
    }
    for (TINT i = 0; i < iNumEntries; i++) {
        TStringManager::String16Copy(m_aNames[iRow].m_wszBuffer, m_oEntries[i].m_wszName, -1);
        m_aNames[iRow].m_oText.SetText(m_aNames[iRow].m_wszBuffer);
        TStringManager::String16Format(m_aValues[iRow].m_wszBuffer, 0x100, TS16_LITERAL("\000%\000.\0002\000f\000"), m_oEntries.At(i).m_fValue);
        m_aValues[iRow].m_oText.SetText(m_aValues[iRow].m_wszBuffer);
        iRow++;
        TMath::Wrap(iRow, 0, NUM_ROWS);
    }
    TStringManager::String16Format(m_oCount.m_wszBuffer, 0x100, TS16_LITERAL("\000S\000o\000u\000n\000d\000 \000C\000o\000u\000n\000t\000:\000 \000%\000d\000"), iNumEntries);
    m_oCount.m_oText.SetText(m_oCount.m_wszBuffer);
    TStringManager::String16Format(m_oChannels.m_wszBuffer, 0x100, TS16_LITERAL("\000S\000o\000f\000t\000 \000C\000:\000 \000%\000d\000 \000F\000M\000O\000D\000 \000C\000:\000 \000%\000d\000"), m_iSoftwareChannels, m_iHardwareChannels);
    m_oChannels.m_oText.SetText(m_oChannels.m_wszBuffer);
    TStringManager::String16Format(m_oSounds.m_wszBuffer, 0x100, TS16_LITERAL("\000S\000o\000f\000t\000 \000A\000:\000 \000%\000d\000 \000F\000M\000O\000D\000 \000A\000:\000 \000%\000d\000 \0002\000D\000:\000 \000%\000d\000 \0003\000D\000:\000 \000%\000d\000"), m_iSoftwareSounds, m_iHardwareSounds,
                                   m_iSounds2D, m_iSounds3D);
    m_oSounds.m_oText.SetText(m_oSounds.m_wszBuffer);
    if (m_fMemoryTimer < 0.0f) {
        TINT iCurrent;
        TINT iMax;
        GetSoundMemoryStats(iCurrent, iMax);
        TStringManager::String16Format(m_oMemory.m_wszBuffer, 0x100, TS16_LITERAL("\000M\000e\000m\000 \000C\000:\000 \000%\000d\000 \000F\000:\000 \000%\000d\000 \000T\000 \000:\000 \000%\000d\000"), iCurrent, iMax - iCurrent, iMax);
        m_oMemory.m_oText.SetText(m_oMemory.m_wszBuffer);
        m_fMemoryTimer += 5.8f;
    }
    m_fTextTimer += 0.25f;
    T2GUIElement::Tick(a_fDeltaTime);
}

// The linker left these functions out; only their constants are left of them.
static TSTRIPPED void TUnk7F01C094_Stripped1(TFLOAT *a_pOut)
{
    a_pOut[0] = 0.0f;
    a_pOut[1] = 176.0f;
}

static TSTRIPPED void TUnk7F01C094_Stripped2(TFLOAT *a_pOut)
{
    a_pOut[0] = -0.0f;
    a_pOut[1] = 13.0f;
    a_pOut[2] = 86.0f;
    a_pOut[3] = 0.0f;
    a_pOut[4] = 47.0f;
    a_pOut[5] = 130.0f;
    a_pOut[6] = 60.0f;
    a_pOut[7] = 73.0f;
    a_pOut[8] = 250.0f;
    a_pOut[9] = 0.8f;
    a_pOut[10] = 100.0f;
    a_pOut[11] = 200.0f;
    a_pOut[12] = 400.0f;
}

static TSTRIPPED void TUnk7F01C094_Stripped3(TFLOAT *a_pOut)
{
    a_pOut[0] = 0.8f;
    a_pOut[1] = 0.0f;
}

void TUnk7F01C094::RemoveTexts()
{
    for (TINT i = 0; i < NUM_ROWS; i++)
        m_aValues[i].m_oText.RemoveSelf();
    for (TINT i = 0; i < NUM_ROWS; i++)
        m_aNames[i].m_oText.RemoveSelf();
    m_oCount.m_oText.RemoveSelf();
    m_oChannels.m_oText.RemoveSelf();
    m_oSounds.m_oText.RemoveSelf();
    m_oMemory.m_oText.RemoveSelf();
}
