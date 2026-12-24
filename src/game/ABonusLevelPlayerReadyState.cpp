// Unit 0x7F059C64-0x7F05A2B0: ABonusLevelPlayerReadyState, which asks the next player
// of a bonus level to get ready.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString16.h"
#include "game/ABonusLevelPlayerReadyState.h"
#include "game/AInputHelper.h"
#include "game/AGUIText.h"
#include "game/AGameEventManager.h"
#include "toshi/T2Locale.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"
#include "game/APlayerManager.h"

extern AInputManager2 *lbl_80135098 __asm__("lbl_80135098");
extern AGameEventManager *lbl_801352C8 __asm__("lbl_801352C8");
extern APlayerManager *lbl_8013558C __asm__("lbl_8013558C");

TDEFINE_CLASS_NORUNTIME(ABonusLevelPlayerReadyState, ABaseMenuState, 0x10000, 1);

ABonusLevelPlayerReadyState::ABonusLevelPlayerReadyState(TINT a_iRound, TINT a_iPlayer)
    : m_oPrompt(&AGUIManager::ms_pSingleton->m_pData->m_oUnkAC)
{
    m_iNoBack = 1;
    lbl_80135098->SetContext(0);
    m_oButtons.AddMapping(1, 0, -1.0f);
    m_oButtons.Update(0.0f);
    TString16 strLevel(T2Locale::ms_pSingleton->GetString(lbl_801352C8->m_iLevel + 187));
    m_strTitle.Format(T2Locale::ms_pSingleton->GetString(140), strLevel.GetString(), a_iRound + 1);
    m_strText.Format(T2Locale::ms_pSingleton->GetString(141), a_iPlayer + 1);
    m_oController = lbl_8013558C->GetPlayerAt(a_iPlayer)->m_oController;
}

ABonusLevelPlayerReadyState::~ABonusLevelPlayerReadyState()
{
    m_oText.RemoveSelf();
}

void ABonusLevelPlayerReadyState::OnInsertion()
{
    m_oMenu.AddText(m_strTitle.GetString(), &AGUIManager::ms_pSingleton->m_pData->m_oUnk34);
    AGUIMenuStyle *pBox = &AGUIManager::ms_pSingleton->m_pData->m_oUnk5B0;
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, pBox);
    m_oMenu.Layout(0);
    TFLOAT fHalfHeight = pBox->m_fBottom * 0.5f;
    m_oText.SetAnchors(7, 4);
    m_oText.ShowText(m_strText.GetString(), TTRUE);
    m_oText.m_oTransform.SetTranslation(0.0f, 23.0f - fHalfHeight);
    TFLOAT fWidth;
    TFLOAT fHeight;
    m_oMenu.GetDimensions(fWidth, fHeight);
    TFLOAT fTextWidth;
    TFLOAT fTextHeight;
    m_oText.GetDimensions(fTextWidth, fTextHeight);
    TFLOAT fNewWidth = fWidth;
    if (fTextWidth > fWidth - pBox->m_fMargin)
        fNewWidth = fTextWidth + pBox->m_fMargin;
    m_oMenu.SetDimensions(fNewWidth, fHeight);
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    m_oPrompt.ShowText(T2Locale::ms_pSingleton->GetString(127), TTRUE);
    m_oPrompt.SetAnchors(1, 7);
    m_oPrompt.m_oTransform.SetTranslation(0.0f, pData->m_fUnk8E4);
    ABaseMenuState::OnInsertion();
}

void ABonusLevelPlayerReadyState::OnRemoval()
{
    m_oText.RemoveSelf();
    ABaseMenuState::OnRemoval();
}

TBOOL ABonusLevelPlayerReadyState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_oButtons.Update(a_fDeltaTime);
    if (m_oMenu.m_iState == AGUIMenu::STATE_Open) {
        AInputHelperResult oResult = m_oButtons.IsJustDownWithResult(1);
        TBOOL bSamePlayer = oResult.m_oController.m_pDevice == m_oController.m_pDevice;
        if (oResult.m_iPressed == 1 && bSamePlayer == TTRUE)
            SetChosenEntry(0);
    }
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}

void ABonusLevelPlayerReadyState::OnActivate()
{
    m_oMenu.m_pContent->AddChildTail(&m_oText);
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oPrompt);
    ABaseMenuState::OnActivate();
    PlaceButtonPrompts(0, 7, 0.0f, 0.0f);
}

void ABonusLevelPlayerReadyState::OnDeactivate()
{
    m_oText.RemoveSelf();
    m_oPrompt.RemoveSelf();
    ABaseMenuState::OnDeactivate();
}
