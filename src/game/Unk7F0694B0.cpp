// The button prompts of a screen.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/TUnk7F0694B0.h"
#include "game/TUnk7F0697A0.h"

// A removed function; only its number is left.
static TSTRIPPED TFLOAT TUnk7F0694B0_Stripped() { return 0.0f; }

TUnk7F0694B0::TUnk7F0694B0()
    : m_iSet(TUnk7F0697A0::SET_None), m_iUnk1304(0), m_iNumPrompts(0)
{
}

TUnk7F0694B0::~TUnk7F0694B0()
{
    RemovePrompts();
}

void TUnk7F0694B0::ShowPrompts(TINT a_iSet)
{
    m_iSet = a_iSet;
    RemovePrompts();
    if (a_iSet != TUnk7F0697A0::SET_None) {
        const TUnk7F0697A0::Set *pSet = Unk7F069920(m_iSet);
        TINT iNumPrompts = pSet->m_iNumPrompts;
        TFLOAT fTotalWidth = 0.0f;
        TFLOAT fMaxHeight = 0.0f;
        for (TINT i = 0; i < iNumPrompts; i++) {
            m_aPrompts[i].Init(pSet->m_pPrompts[i].m_iMode, pSet->m_pPrompts[i].m_iAction, T2Locale::ms_pSingleton->GetString(pSet->m_pPrompts[i].m_iText));
            m_aPrompts[i].SetAnchors(3, 3);
            m_aPrompts[i].m_oTransform.SetTranslation(fTotalWidth, 0.0f);
            TFLOAT fWidth, fHeight;
            m_aPrompts[i].GetDimensions(fWidth, fHeight);
            fTotalWidth += fWidth + 10.0f;
            fMaxHeight = TMath::Max(fMaxHeight, fHeight);
            AddChildTail(&m_aPrompts[i]);
        }
        m_iNumPrompts = iNumPrompts;
        SetDimensions(fTotalWidth - 10.0f, fMaxHeight);
    }
}

// Another removed function.
static TSTRIPPED TFLOAT TUnk7F0694B0_Stripped2(TFLOAT a_fValue) { return a_fValue > 0.0f ? a_fValue : 10.0f; }

void TUnk7F0694B0::RemovePrompts()
{
    for (TINT i = 0; i < MAX_PROMPTS; i++)
        m_aPrompts[i].RemoveSelf();
}

void TUnk7F0694B0::Dismiss()
{
    RemovePrompts();
    RemoveSelf();
}
