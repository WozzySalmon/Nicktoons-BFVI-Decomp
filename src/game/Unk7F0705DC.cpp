// An animation that turns GUI elements round.
#include <new>
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/TUnk7F0705DC.h"
#include "game/TUnk7F18BD34.h"
#include "game/TUnk80135224.h"

extern const TFLOAT g_fPi __asm__("lbl_80136CAC");

TUnk7F0705DC::TUnk7F0705DC()
    : TUnk7F069FD0(TNULL), m_bForwards(TTRUE), m_bRemoveScale(TFALSE), m_fUnk80(1.0f), m_fUnk84(0.0f)
{
    Init();
}

TUnk7F0705DC::~TUnk7F0705DC()
{
}

void TUnk7F0705DC::Init()
{
    TUnk7F0676F4 oSettings;
    TBOOL bForwards;
    TFLOAT fUnk80;
    GetDefaults(oSettings, bForwards, fUnk80);
    Start(oSettings, TNULL, bForwards, fUnk80);
}

void TUnk7F0705DC::Start(const TUnk7F0676F4 &a_rcSettings, TUnk7F18BD34 *a_pElement, TBOOL a_bForwards, TFLOAT a_fUnk80)
{
    m_oValue.SetSettings(a_rcSettings);
    AddElement(a_pElement);
    m_bForwards = a_bForwards;
    m_fUnk80 = a_fUnk80;
    m_oValue.SetPlaying(TTRUE, TFALSE);
}

void TUnk7F0705DC::Update(TFLOAT a_fDeltaTime)
{
    if (m_bPlaying) {
        m_oValue.Update(a_fDeltaTime);
        TINT iNumElements = m_oElements.Size();
        TFLOAT fDirection = 1.0f;
        if (!m_bForwards)
            fDirection = -1.0f;
        for (TINT i = 0; i < iNumElements; i++) {
            TUnk7F18BD34 *pElement = GetElement(i);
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

void TUnk7F0705DC::GetDefaults(TUnk7F0676F4 &a_rSettings, TBOOL &a_rbForwards, TFLOAT &a_rfUnk80)
{
    a_rSettings.m_iUnk0C = 1;
    a_rSettings.m_iUnk18 = 0;
    a_rSettings.m_fUnk00 = 1.0f;
    a_rSettings.m_fUnk14 = TUnk80135224::ms_pSingleton->m_pUnk58->m_fUnk754;
    a_rSettings.m_fUnk04 = 0.0f;
    a_rSettings.m_fUnk10 = 0.0f;
    a_rSettings.m_fUnk08 = 1.0f;
    a_rbForwards = TUnk80135224::ms_pSingleton->m_pUnk58->m_bUnk75C == TFALSE;
    a_rfUnk80 = TUnk80135224::ms_pSingleton->m_pUnk58->m_fUnk758;
}

void TUnk7F0705DC::Reset()
{
    m_fUnk84 = 0.0f;
    m_oValue.Reset();
}

// A removed function; only its number is left.
static TSTRIPPED TFLOAT TUnk7F0705DC_Stripped() { return 0.0f; }

void TUnk7F0705DC::SetPlaying(TBOOL a_bPlaying)
{
    m_oValue.SetPlaying(a_bPlaying, TFALSE);
    m_bPlaying = a_bPlaying;
}
