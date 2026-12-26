// The button prompts of a screen.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/AButtonPromptBar.h"
#include "game/AButtonPromptManager.h"

AButtonPromptBar::AButtonPromptBar()
    : m_iSet(AButtonPromptManager::SET_None), m_iUnused1304(0), m_iNumPrompts(0)
{
}

AButtonPromptBar::~AButtonPromptBar()
{
    RemovePrompts();
}

void AButtonPromptBar::ShowPrompts(TINT a_iSet)
{
    m_iSet = a_iSet;
    RemovePrompts();
    if (a_iSet != AButtonPromptManager::SET_None) {
        const AButtonPromptManager::Set *pSet = GetButtonPromptSet(m_iSet);
        TINT iNumPrompts = pSet->m_iNumPrompts;
        TFLOAT fTotalWidth = 0.0f;
        TFLOAT fMaxHeight = 0.0f;
        for (TINT i = 0; i < iNumPrompts; i++) {
            m_aPrompts[i].Init(pSet->m_pPrompts[i].m_iMode, pSet->m_pPrompts[i].m_iAction, T2Locale::ms_pSingleton->GetString(pSet->m_pPrompts[i].m_iText));
            m_aPrompts[i].SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLELEFT);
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

// A removed function; only its numbers are left.
static TSTRIPPED TFLOAT AButtonPromptBar_Stripped2(TFLOAT a_fValue) { return a_fValue > 0.0f ? a_fValue : 10.0f; }

void AButtonPromptBar::RemovePrompts()
{
    for (TINT i = 0; i < MAX_PROMPTS; i++)
        m_aPrompts[i].RemoveSelf();
}

void AButtonPromptBar::Dismiss()
{
    RemovePrompts();
    RemoveSelf();
}
