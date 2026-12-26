// Unit 0x7F059390-0x7F059958: ABonusLevelFailMenuState, shown when a player loses a
// bonus level's round.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString16.h"
#include "game/AInputMap.h"
#include "game/ALocaleString.h"
#include "game/ABonusLevelFailMenuState.h"
#include "game/ABonusGame.h"
#include "game/AInputHelper.h"
#include "game/AGUIText.h"
#include "game/AGameEventManager.h"
#include "toshi/T2Locale.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"
#include "game/APlayerManager.h"


TDEFINE_CLASS_NORUNTIME(ABonusLevelFailMenuState, ABaseMenuState, 0x10000, 1);

ABonusLevelFailMenuState::ABonusLevelFailMenuState(TINT a_iRound, TINT a_iPlayer)
{
    m_oController = APlayerManager::ms_pSingleton->GetPlayerAt(a_iPlayer)->m_oController;
    m_iNoBack = 1;
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_Menu);
    m_oButtons.AddMapping(AInputMap::ACTION_Confirm, 0, -1.0f);
    m_oButtons.Update(0.0f);
    TString16 strLevel(T2Locale::ms_pSingleton->GetString(AGameEventManager::ms_pSingleton->m_iLevel + 187));
    m_strTitle.Format(T2Locale::ms_pSingleton->GetString(ALocaleString::BONUS_LevelAndStageMessage), strLevel.GetString(), a_iRound + 1);
    m_strText.Format(T2Locale::ms_pSingleton->GetString(ALocaleString::BONUS_Failed), a_iPlayer + 1);
}

ABonusLevelFailMenuState::~ABonusLevelFailMenuState()
{
    m_oText.RemoveSelf();
}

void ABonusLevelFailMenuState::OnInsertion()
{
    m_oMenu.AddText(m_strTitle.GetString(), &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    AGUIMenuStyle *pBox = &AGUIManager::ms_pSingleton->m_pData->m_oBonusLevelMenu;
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, pBox);
    m_oMenu.Layout(0);
    TFLOAT fHalfHeight = pBox->m_fBottom * 0.5f;
    m_oText.SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_MIDDLECENTER);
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
