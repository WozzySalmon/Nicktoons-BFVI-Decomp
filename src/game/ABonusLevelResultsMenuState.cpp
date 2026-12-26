// ABonusLevelResultsMenuState, the results of a bonus level that two players
// played.
#include <new>
#include "toshi/TEmptyName.h"
#include "game/AInputMap.h"
#include "game/ALocaleString.h"
#include "game/AConfirmationState.h"
#include "game/ABonusLevelResultsMenuState.h"
#include "game/PoolBlocks.h"
#include "game/AInputHelper.h"
#include "game/AMenuBackground.h"
#include "game/ABonusLevelRounds.h"
#include "game/AGUIText.h"
#include "game/AGameEventManager.h"
#include "game/ABonusGame.h"
#include "toshi/T2Locale.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"
#include "game/APlayerManager.h"
#include "game/AGameStateController.h"
#include "toshi/T2Array.h"
#include "toshi/TString16.h"


TDEFINE_CLASS_NORUNTIME(ABonusLevelResultsMenuState, ABaseMenuState, 0x10000, 1);

ABonusLevelResultsMenuState::TextLine::TextLine() : m_strText(TS16_LITERAL("\000")) {}

ABonusLevelResultsMenuState::PlayerLine::PlayerLine() {}

ABonusLevelResultsMenuState::ABonusLevelResultsMenuState() : m_bLeave(TFALSE), m_iAnswer(0)
{
    Init();
}

ABonusLevelResultsMenuState::~ABonusLevelResultsMenuState() {}

void ABonusLevelResultsMenuState::Init()
{
    APlayerManager::ms_pSingleton->m_oPlayers.Size();
    m_iNoBack = 1;
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_Menu);
    m_oInput.AddMapping(AInputMap::ACTION_Confirm, 0, -1.0f);
    m_oInput.Update(0.0f);
    ABonusGame *pBonus = ABonusGame::ms_pSingleton;
    TINT iWinner = pBonus->GetWinner();
    TString16 strLevel(T2Locale::ms_pSingleton->GetString(AGameEventManager::ms_pSingleton->m_iLevel + 187));
    m_strTitle.Format(T2Locale::ms_pSingleton->GetString(ALocaleString::BONUS_Success), strLevel.GetString(), iWinner + 1);

    m_apElements[0] = &m_aPlayers[0].m_oText;
    m_apElements[1] = &m_aPlayers[1].m_oText;
    m_apElements[2] = &m_aPlayers[0].m_oRounds;
    m_apElements[3] = &m_aPlayers[1].m_oRounds;
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    m_oBox.SetDimensions(pData->m_fBonusResultBoxSize, pData->m_fBonusResultBoxHeight);
    m_oBox.SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_BOTTOMCENTER);
    for (TINT i = 0; i < NUM_ELEMENTS; i++) {
        TFLOAT fX;
        TFLOAT fY;
        GetElementPosition(i, fX, fY);
        m_apElements[i]->m_oTransform.SetTranslation(fX, fY);
        m_apElements[i]->SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
    }

    for (TINT i = 0; i < NUM_PLAYERS; i++) {
        m_aPlayers[i].m_strText.Format(T2Locale::ms_pSingleton->GetString(ALocaleString::BONUS_Player), i + 1);
        m_aPlayers[i].m_oText.ShowText(m_aPlayers[i].m_strText.GetString(), TTRUE);
        TBOOL abWon[NUM_ROUNDS];
        for (TINT j = 0; j < NUM_ROUNDS; j++) {
            TINT iRoundWinner = pBonus->GetRoundWinner(j);
            if (iRoundWinner != -1 && iRoundWinner == i)
                abWon[j] = TTRUE;
            else
                abWon[j] = TFALSE;
        }
        m_aPlayers[i].m_oRounds.SetWon(abWon[0], abWon[1], abWon[2]);
    }
}

void ABonusLevelResultsMenuState::OnInsertion()
{
    m_oMenu.AddText(m_strTitle.GetString(), &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    AGUIMenuStyle *pBox = &AGUIManager::ms_pSingleton->m_pData->m_oBonusLevelMenu;
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, pBox);
    m_oMenu.Layout(0);
    TFLOAT fWidth;
    TFLOAT fHeight;
    m_oMenu.GetDimensions(fWidth, fHeight);
    TFLOAT fBoxWidth;
    TFLOAT fBoxHeight;
    m_oBox.GetDimensions(fBoxWidth, fBoxHeight);
    TFLOAT fNewWidth = fWidth;
    if (fBoxWidth > fWidth - pBox->m_fMargin)
        fNewWidth = fBoxWidth + pBox->m_fMargin;
    m_oMenu.SetDimensions(fNewWidth, fHeight);
    ABaseMenuState::OnInsertion();
}

void ABonusLevelResultsMenuState::OnRemoval()
{
    RemoveElements();
    ABaseMenuState::OnRemoval();
    if (m_bLeave == TTRUE) {
        ABonusGame::ms_pSingleton->Restart();
    } else {
        AGameEventManager::ms_pSingleton->SkipToEndLevel();
        TSingleton<AMenuBackground>::ms_pSingleton->SetEndLevel(0, 1);
    }
}

void ABonusLevelResultsMenuState::OnActivate()
{
    m_oMenu.m_pContent->AddChildTail(&m_oBox);
    for (TINT i = 0; i < NUM_ELEMENTS; i++)
        m_oBox.AddChildTail(m_apElements[i]);
    ABaseMenuState::OnActivate();
    PlaceButtonPrompts(0, 7, 0.0f, 0.0f);
}

void ABonusLevelResultsMenuState::OnDeactivate()
{
    RemoveElements();
    ABaseMenuState::OnDeactivate();
}

TBOOL ABonusLevelResultsMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    TINT iAnswer = m_iAnswer;
    if (iAnswer == 1) {
        SetChosenEntry(0);
        m_bLeave = iAnswer;
    } else if (iAnswer == 2) {
        SetChosenEntry(0);
    } else {
        m_oInput.Update(a_fDeltaTime);
        if (m_oMenu.m_iState == AGUIMenu::STATE_Open) {
            if (m_oInput.IsJustDown(1) == 1) {
                AConfirmationState *pState =
                    new (g_apPoolBlocks[0]) AConfirmationState(T2Locale::ms_pSingleton->GetString(ALocaleString::BONUS_RestartBonusLevel), T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Yes),
                                                               T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_No), &m_iAnswer, TFALSE);
                AGameStateController::ms_pSingleton->PushState(pState);
            }
            for (TINT i = 0; i < NUM_PLAYERS; i++)
                m_aPlayers[i].m_oRounds.Play();
        }
    }
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}

void ABonusLevelResultsMenuState::GetElementPosition(TINT a_iElement, TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    const TVector2 *pvPositions = AGUIManager::ms_pSingleton->m_pData->m_avBonusResultPositions;
    a_rfX = pvPositions[a_iElement].x;
    a_rfY = pvPositions[a_iElement].y;
}

void ABonusLevelResultsMenuState::RemoveElements()
{
    for (TINT i = 0; i < NUM_ELEMENTS; i++)
        m_apElements[i]->RemoveSelf();
    m_oBox.RemoveSelf();
}
