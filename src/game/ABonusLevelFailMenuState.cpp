// Unit 0x7F059390-0x7F059958: ABonusLevelFailMenuState, shown when a player loses a
// bonus level's round.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString16.h"
#include "game/ABonusLevelFailMenuState.h"
#include "game/ABonusGame.h"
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

TDEFINE_CLASS_NORUNTIME(ABonusLevelFailMenuState, ABaseMenuState, 0x10000, 1);

ABonusLevelFailMenuState::ABonusLevelFailMenuState(TINT a_iRound, TINT a_iPlayer)
{
    m_oController = lbl_8013558C->GetPlayerAt(a_iPlayer)->m_oController;
    m_iNoBack = 1;
    lbl_80135098->SetContext(0);
    m_oButtons.AddMapping(1, 0, -1.0f);
    m_oButtons.Update(0.0f);
    TString16 strLevel(T2Locale::ms_pSingleton->GetString(lbl_801352C8->m_iLevel + 187));
    m_strTitle.Format(T2Locale::ms_pSingleton->GetString(140), strLevel.GetString(), a_iRound + 1);
    m_strText.Format(T2Locale::ms_pSingleton->GetString(142), a_iPlayer + 1);
}

ABonusLevelFailMenuState::~ABonusLevelFailMenuState()
{
    m_oText.RemoveSelf();
}

void ABonusLevelFailMenuState::OnInsertion()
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
    ABaseMenuState::OnInsertion();
}

void ABonusLevelFailMenuState::OnRemoval()
{
    m_oText.RemoveSelf();
    ABaseMenuState::OnRemoval();
    ABonusGame::ms_pSingleton->Next();
}

TBOOL ABonusLevelFailMenuState::OnUpdate(TFLOAT a_fDeltaTime)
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

void ABonusLevelFailMenuState::OnActivate()
{
    m_oMenu.m_pContent->AddChildTail(&m_oText);
    ABaseMenuState::OnActivate();
    PlaceButtonPrompts(0, 7, 0.0f, 0.0f);
}

void ABonusLevelFailMenuState::OnDeactivate()
{
    m_oText.RemoveSelf();
    ABaseMenuState::OnDeactivate();
}
