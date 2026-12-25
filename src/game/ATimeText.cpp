// A time in the GUI.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "game/GUICommon.h"
#include "game/ABonusLevelRounds.h"
#include "game/GUIHelpers.h"
#include "game/AGUIManager.h"

ATimeText::Part::Part()
    : m_oText(&AGUIManager::ms_pSingleton->m_pData->m_oTimeText), m_strText(TS16_LITERAL("\000")), m_fScale(1.0f), m_fGap(0.0f)
{
}

ATimeText::ATimeText()
{
}

ATimeText::~ATimeText()
{
}

void ATimeText::SetTime(TFLOAT a_fTime)
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    TINT iMinutes, iSeconds, iHundredths;
    SplitTime(a_fTime, iMinutes, iSeconds, iHundredths);
    if (a_fTime != -1.0f) {
        m_aParts[PART_Seconds].m_strText.Format(TS16_LITERAL("\000%\000d\000:\000%\0000\0002\000d\000."), iMinutes, iSeconds);
        m_aParts[PART_Hundredths].m_strText.Format(TS16_LITERAL("\000%\0000\0002\000d\000"), iHundredths);
    } else {
        m_aParts[PART_Seconds].m_strText = TS16_LITERAL("\000?\000?\000?\000?\000?\000?\000");
        m_aParts[PART_Hundredths].m_strText = TS16_LITERAL("\000");
    }
    m_aParts[PART_Hundredths].m_fScale = pData->m_fTimeLastPartScale;
    m_aParts[PART_Hundredths].m_fGap = pData->m_fTimeLastPartGap;
    SetDimensions(0.0f, 0.0f);
    for (TINT i = 0; i < NUM_PARTS; i++) {
        m_aParts[i].m_oText.ShowText(m_aParts[i].m_strText.GetBuffer(), TTRUE);
        AddChildRight(this, &m_aParts[i].m_oText, m_aParts[i].m_fGap, m_aParts[i].m_fScale);
    }
}

void ATimeText::SplitTime(TFLOAT a_fTime, TINT &a_riMinutes, TINT &a_riSeconds, TINT &a_riHundredths)
{
    a_riMinutes = TMath::FloorToInt(a_fTime / 60.0f);
    a_fTime -= a_riMinutes * 60.0f;
    a_riSeconds = TMath::FloorToInt(a_fTime);
    a_fTime -= a_riSeconds;
    a_riHundredths = TMath::FloorToInt(a_fTime * 100.0f);
}

void ATimeText::SetStyle(const AGUITextStyle *a_pStyle)
{
    for (TINT i = 0; i < NUM_PARTS; i++) {
        m_aParts[i].m_oText.SetStyle(a_pStyle);
        m_aParts[i].m_oText.ResetColour();
    }
}
