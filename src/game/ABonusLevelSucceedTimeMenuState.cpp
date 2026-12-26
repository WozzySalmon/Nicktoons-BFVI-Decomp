// ABonusLevelSucceedTimeMenuState, the time a player needed for a round of a
// bonus level.
#include <new>
#include "toshi/TEmptyName.h"
#include "game/AInputMap.h"
#include "game/ALocaleString.h"
#include "game/AConfirmationState.h"
#include "game/ABonusLevelSucceedTimeMenuState.h"
#include "game/PoolBlocks.h"
#include "game/AInputHelper.h"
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


TDEFINE_CLASS_NORUNTIME(ABonusLevelSucceedTimeMenuState, ABaseMenuState, 0x10000, 1);

ABonusLevelSucceedTimeMenuState::TextLine::TextLine() : m_strText(TS16_LITERAL("\000")) {}

ABonusLevelSucceedTimeMenuState::PlayerLine::PlayerLine() {}

ABonusLevelSucceedTimeMenuState::ABonusLevelSucceedTimeMenuState(TINT a_iRound, TINT a_iPlayer, TFLOAT a_fTime)
    : m_bLast(TFALSE), m_bLeave(TFALSE), m_iAnswer(0)
{
    Init(a_iRound, a_iPlayer, a_fTime);
}

ABonusLevelSucceedTimeMenuState::~ABonusLevelSucceedTimeMenuState() {}

void ABonusLevelSucceedTimeMenuState::Init(TINT a_iRound, TINT a_iPlayer, TFLOAT a_fTime)
{
    m_oController = APlayerManager::ms_pSingleton->GetPlayerAt(a_iPlayer)->m_oController;
    m_iNoBack = 1;
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_Menu);
    m_oInput.AddMapping(AInputMap::ACTION_Confirm, 0, -1.0f);
    m_oInput.Update(0.0f);
    ABonusGame *pBonus = ABonusGame::ms_pSingleton;
    TINT iWinner = pBonus->GetRoundWinner(a_iRound);
    TString16 strLevel(T2Locale::ms_pSingleton->GetString(AGameEventManager::ms_pSingleton->m_iLevel + ALocaleString::LevelName_A1L1));
    if (APlayerManager::ms_pSingleton->m_oPlayers.Size() > 1 && a_iPlayer == 0)
        m_strTitle.Format(T2Locale::ms_pSingleton->GetString(ALocaleString::BONUS_StageComplete), strLevel.GetString(), a_iRound + 1);
    else
        m_strTitle.Format(T2Locale::ms_pSingleton->GetString(ALocaleString::BONUS_StageSuccess), strLevel.GetString(), iWinner + 1, a_iRound + 1);
    m_oRound.m_strText.Format(T2Locale::ms_pSingleton->GetString(ALocaleString::BONUS_Stage), a_iRound + 1);

    m_apElements[0] = &m_oRound.m_oText;
    m_apElements[1] = &m_aPlayers[0].m_oText;
    m_apElements[2] = &m_aPlayers[1].m_oText;
    m_apElements[3] = &m_aPlayers[0].m_oTime;
    m_apElements[4] = &m_aPlayers[1].m_oTime;
    m_apElements[5] = &m_aPlayers[0].m_oRounds;
    m_apElements[6] = &m_aPlayers[1].m_oRounds;
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    m_oBox.SetDimensions(pData->m_fBonusResultBoxSize, pData->m_fBonusResultBoxHeight);
    m_oBox.SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_BOTTOMCENTER);
    if (APlayerManager::ms_pSingleton->m_oPlayers.Size() == 1)
        m_oBox.m_oTransform.SetTranslation(pData->m_fOnePlayerRounds, pData->m_fOnePlayerRoundsY);
    for (TINT i = 0; i < NUM_ELEMENTS; i++) {
        TFLOAT fX;
        TFLOAT fY;
        GetElementPosition(i, fX, fY);
        m_apElements[i]->m_oTransform.SetTranslation(fX, fY);
        if (i != 3 && i != 4)
            m_apElements[i]->SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
        else
            m_apElements[i]->SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_MIDDLECENTER);
    }

    m_oRound.m_oText.ShowText(m_oRound.m_strText.GetString(), TTRUE);
    if (APlayerManager::ms_pSingleton->m_oPlayers.Size() > 1) {
        for (TINT i = 0; i < NUM_PLAYERS; i++) {
            m_aPlayers[i].m_strText.Format(T2Locale::ms_pSingleton->GetString(ALocaleString::BONUS_Player), i + 1);
            m_aPlayers[i].m_oText.ShowText(m_aPlayers[i].m_strText.GetString(), TTRUE);
            TFLOAT fTime = pBonus->GetTime(i, a_iRound);
            m_aPlayers[i].m_oTime.SetTime(fTime);
            TBOOL abWon[NUM_ROUNDS];
            for (TINT j = 0; j < NUM_ROUNDS; j++) {
                TINT iRoundWinner = pBonus->GetRoundWinner(j);
                if (iRoundWinner != -1 && iRoundWinner == i && (pBonus->HaveOthersTime(i, j) == 1 || a_iPlayer == 1 || j != a_iRound))
                    abWon[j] = TTRUE;
                else
                    abWon[j] = TFALSE;
            }
            m_aPlayers[i].m_oRounds.SetWon(abWon[0], abWon[1], abWon[2]);
        }
    } else {
        m_aPlayers[0].m_strText.Format(TS16_LITERAL("\000P\000l\000a\000y\000e\000r\000 \000%\000d\000"), a_iPlayer + 1);
        m_aPlayers[0].m_oText.ShowText(m_aPlayers[0].m_strText.GetString(), TTRUE);
        m_aPlayers[0].m_oTime.SetTime(a_fTime);
    }
    if (a_iRound == 2 && APlayerManager::ms_pSingleton->m_oPlayers.Size() == 1)
        m_bLast = TTRUE;
}

void ABonusLevelSucceedTimeMenuState::OnInsertion()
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

void ABonusLevelSucceedTimeMenuState::OnRemoval()
{
    RemoveElements();
    ABaseMenuState::OnRemoval();
    if (m_bLast == TTRUE && m_bLeave == TTRUE)
        ABonusGame::ms_pSingleton->Restart();
    else
        ABonusGame::ms_pSingleton->Next();
}

void ABonusLevelSucceedTimeMenuState::OnActivate()
{
    m_oMenu.m_pContent->AddChildTail(&m_oBox);
    if (APlayerManager::ms_pSingleton->m_oPlayers.Size() > 1) {
        for (TINT i = 0; i < NUM_ELEMENTS; i++)
            m_oBox.AddChildTail(m_apElements[i]);
    } else {
        m_oBox.AddChildTail(m_apElements[0]);
        m_oBox.AddChildTail(m_apElements[1]);
        m_oBox.AddChildTail(m_apElements[3]);
    }
    ABaseMenuState::OnActivate();
    PlaceButtonPrompts(0, 7, 0.0f, 0.0f);
}

void ABonusLevelSucceedTimeMenuState::OnDeactivate()
{
    RemoveElements();
    ABaseMenuState::OnDeactivate();
}

TBOOL ABonusLevelSucceedTimeMenuState::OnUpdate(TFLOAT a_fDeltaTime)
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
            AInputHelperResult oResult = m_oInput.IsJustDownWithResult(1);
            TBOOL bSamePlayer = oResult.m_oController.m_pDevice == m_oController.m_pDevice;
            if (oResult.m_iPressed == 1 && bSamePlayer == TTRUE) {
                if (m_bLast == TTRUE) {
                    AConfirmationState *pState =
                        new (g_apPoolBlocks[0]) AConfirmationState(T2Locale::ms_pSingleton->GetString(ALocaleString::BONUS_RestartBonusLevel), T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Yes),
                                                                   T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_No), &m_iAnswer, TFALSE);
                    AInputDeviceHandle oController = oResult.m_oController;
                    pState->SetController(oController);
                    AGameStateController::ms_pSingleton->PushState(pState);
                } else {
                    SetChosenEntry(0);
                }
            }
            if (APlayerManager::ms_pSingleton->m_oPlayers.Size() > 1) {
                for (TINT i = 0; i < NUM_PLAYERS; i++)
                    m_aPlayers[i].m_oRounds.Play();
            }
        }
    }
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}

void ABonusLevelSucceedTimeMenuState::GetElementPosition(TINT a_iElement, TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    const TVector2 *pvPositions = AGUIManager::ms_pSingleton->m_pData->m_avBonusResultParts;
    a_rfX = pvPositions[a_iElement].x;
    a_rfY = pvPositions[a_iElement].y;
}

void ABonusLevelSucceedTimeMenuState::RemoveElements()
{
    for (TINT i = 0; i < NUM_ELEMENTS; i++)
        m_apElements[i]->RemoveSelf();
    m_oBox.RemoveSelf();
}
