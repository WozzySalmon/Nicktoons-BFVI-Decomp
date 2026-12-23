// The "loading" text.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TString16.h"
#include "toshi/TStringManager.h"
#include "game/TUnk7F06FFA8.h"

// A removed function; only its number is left.
static TSTRIPPED TFLOAT TUnk7F06FFA8_Stripped() { return 0.0f; }

TUnk7F06FFA8::TUnk7F06FFA8()
    : m_iNumDots(0), m_fTime(0.0f)
{
    ShowText(T2Locale::ms_pSingleton->GetString(0x5E), TTRUE);
}

TUnk7F06FFA8::~TUnk7F06FFA8()
{
}

void TUnk7F06FFA8::Tick(TFLOAT a_fDeltaTime)
{
    m_fTime += a_fDeltaTime;
    if (m_fTime > 0.5f) {
        m_fTime -= 0.5f;
        m_iNumDots++;
        TMath::Wrap(m_iNumDots, 0, 3);
        TWCHAR wszDot[0x100];
        TStringManager::StringCharToUnicode(wszDot, ".", -1);
        TString16 strText(T2Locale::ms_pSingleton->GetString(0x5E));
        for (TINT i = 0; i < m_iNumDots; i++)
            strText.Concat(wszDot, -1);
        TStringManager::String16Copy(m_awText, strText.GetString(), 0x100);
        ShowText(m_awText, TTRUE);
    }
    TUnk7F071B74::Tick(a_fDeltaTime);
}
