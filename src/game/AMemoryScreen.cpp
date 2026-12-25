// Shows how much of a memory pool is used.
#include <new>
#include "toshi/TMemory.h"
#include "game/PoolBlocks.h"
#include "game/AMemoryScreen.h"
#include "game/AFontManager.h"

AMemoryScreen *AMemoryScreen::ms_pSingleton = TNULL;

// Removed by the linker: only its numbers are left.
AMemoryScreen::AMemoryScreen()
    : m_fTime(0.1f), m_bEnabled(TTRUE), m_iPool(0)
{
    SetTransform(0.0f, 0.0f, 0.0f);
}

// A removed function; only its numbers are left.
static TSTRIPPED TFLOAT AMemoryScreen_Stripped(TFLOAT a_fValue) { return a_fValue > 0.0f ? 0.8f : a_fValue; }

AMemoryScreen::~AMemoryScreen()
{
    for (TINT i = 0; i < NUM_LINES; i++)
        m_aLines[i].m_oElement.RemoveSelf();
}

void AMemoryScreen::Tick(TFLOAT a_fDeltaTime)
{
    m_fTime -= a_fDeltaTime;
    if (m_fTime < 0.0f) {
        m_fTime += 0.1f;
        if (m_bEnabled == TTRUE)
            UpdatePools();
    }
}

void AMemoryScreen::UpdatePools()
{
    TMemory::MemInfo oInfo;
    TMemory::GetMemInfo(oInfo, g_apPoolBlocks[m_iPool]);
    m_aLines[0].m_strText.Format(TS16_LITERAL("\000T\000o\000t\000a\000l\000 \000S\000i\000z\000e\000=\000%\000d\000"), oInfo.m_uiTotalSize);
    m_aLines[1].m_strText.Format(TS16_LITERAL("\000T\000o\000t\000a\000l\000 \000S\000i\000z\000e\000=\000%\000d\000 \000-\000 \000L\000o\000g\000i\000c\000"), oInfo.m_uiLogicTotalSize);
    m_aLines[2].m_strText.Format(TS16_LITERAL("\000T\000o\000t\000a\000l\000 \000F\000r\000e\000e\000=\000%\000d\000"), oInfo.m_uiTotalFree);
    m_aLines[3].m_strText.Format(TS16_LITERAL("\000T\000o\000t\000a\000l\000 \000F\000r\000e\000e\000=\000%\000d\000 \000-\000 \000L\000o\000g\000i\000c\000"), oInfo.m_uiLogicTotalFree);
    m_aLines[4].m_strText.Format(TS16_LITERAL("\000T\000o\000t\000a\000l\000 \000U\000s\000e\000d\000=\000%\000d\000"), oInfo.m_uiTotalUsed);
    m_aLines[5].m_strText.Format(TS16_LITERAL("\000T\000o\000t\000a\000l\000 \000U\000s\000e\000d\000=\000%\000d\000 \000-\000 \000L\000o\000g\000i\000c\000"), oInfo.m_uiLogicTotalUsed);
    m_aLines[6].m_strText.Format(TS16_LITERAL("\000T\000o\000t\000a\000l\000 \000H\000o\000l\000e\000s\000=\000%\000d\000"), oInfo.m_iNumHoles);
    m_aLines[7].m_strText.Format(TS16_LITERAL("\000T\000o\000t\000a\000l\000 \000P\000r\000o\000c\000e\000s\000s\000e\000s\000=\000%\000d\000"), oInfo.m_iNumProcesses);
    m_aLines[8].m_strText.Format(TS16_LITERAL("\000L\000a\000r\000g\000e\000s\000t\000 \000H\000o\000l\000e\000=\000%\000d\000"), oInfo.m_uiLargestHole);
    m_aLines[9].m_strText.Format(TS16_LITERAL("\000L\000a\000r\000g\000e\000s\000t\000 \000P\000r\000o\000c\000e\000s\000s\000=\000%\000d\000"), oInfo.m_uiLargestProcess);
    m_aLines[10].m_strText.Format(TS16_LITERAL("\000S\000m\000a\000l\000l\000e\000s\000t\000 \000H\000o\000l\000e\000=\000%\000d\000"), oInfo.m_uiSmallestHole);
    m_aLines[11].m_strText.Format(TS16_LITERAL("\000S\000m\000a\000l\000l\000e\000s\000t\000 \000P\000r\000o\000c\000e\000s\000s\000=\000%\000d\000"), oInfo.m_uiSmallestProcess);
    UpdateTextWidths();
}

void AMemoryScreen::UpdateTextWidths()
{
    for (TINT i = 0; i < NUM_LINES; i++) {
        const TWCHAR *wszText = m_aLines[i].m_strText.GetString(0);
        m_aLines[i].m_oElement.SetText(wszText);
        m_aLines[i].m_oElement.SetWidth(g_pRekordFont->GetTextWidth(wszText, 1.0f));
    }
}

// A removed function; only its numbers are left.
static TSTRIPPED TFLOAT AMemoryScreen_Stripped2(TFLOAT a_fValue) { return a_fValue > 0.0f ? 15.0f : a_fValue; }
