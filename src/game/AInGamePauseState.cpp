// The pause menu.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/AInputMap.h"
#include "game/ALocaleString.h"
#include "game/AAudioSettingsMenuState.h"
#include "game/AAutosaveManager.h"
#include "game/AControllerHelpMenuState.h"
#include "game/GUICommon.h"
#include "game/InGameMenuStates.h"
#include "game/PoolBlocks.h"
#include "toshi/T2GUITextureSectionManager.h"
#include "game/AFindPicture.h"
#include "game/AAnimatedValueSettings.h"
#include "game/AGUIButton.h"
#include "game/AGameEventManager.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"
#include "game/APlayerManager.h"


TDEFINE_CLASS(AInGamePauseState, ABaseMenuState, 0x10000, 4);

AInGamePauseState::AInGamePauseState()
    : m_bQuit(TFALSE), m_bBaseCamp(TTRUE)
{
    InitQuitOption();
    InitBaseCampOption();
}

AInGamePauseState::~AInGamePauseState()
{
    ShowFinds(TFALSE);
}

void AInGamePauseState::OnInsertion()
{
    AGameEventManager::ms_pSingleton->m_iPaused = 1;
    const TWCHAR *wszTitle = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Pause);
    const TWCHAR *wszContinue = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Return_To_Game);
    const TWCHAR *wszBaseCamp = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Return_To_Base_Camp);
    const TWCHAR *wszAudio = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Audio_Settings);
    const TWCHAR *wszControls = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Controller_Help);
    const TWCHAR *wszAutosave = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Enable_Autosave);
    const TWCHAR *wszQuit = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Quit);
    const TWCHAR *wszLeave = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Leave);
    m_oMenu.AddText(wszTitle, &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_oMenu.AddButton(wszContinue, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(wszBaseCamp, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText)->SetEnabled(m_bBaseCamp);
    m_oMenu.AddButton(wszAudio, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(wszControls, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    if (!TSingleton<AAutosaveManager>::ms_pSingleton->m_bEnabled)
        m_oMenu.AddButton(wszAutosave, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    if (m_bQuit == TTRUE)
        m_oMenu.AddButton(wszQuit, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    else
        m_oMenu.AddButton(wszLeave, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(0);
    m_oInput.AddMapping(AInputMap::ACTION_Pause, TFALSE, -1.0f);
    m_oInput.Update(0.0f);
    StartFades();

    // The pictures of what is found in the level, and a hint.
    {
        // What to do in each part of the game, and in the bonus levels.
        static const TINT s_aiHints[10] = { 0x15B, 0x15C, 0x15D, 0x15E, 0x15F, 0x160, 0x161, 0x162, 0x163, 0x164 };
        static const TINT s_aiBonusHints[9] = { 0x165, 0x166, 0x167, 0x168, 0x169, 0x16A, 0x16B, 0x16C };

        AGameEventManager *pGame = AGameEventManager::ms_pSingleton;
        AGameEventManager::Finds oFinds;
        pGame->GetFinds(TString8(pGame->GetCurrentLevelName()), oFinds);
        TINT iNumFinds = oFinds.Size();
        AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
        m_oLeft.SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLELEFT);
        m_oRight.SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPRIGHT);
        TFLOAT fScreenWidth, fScreenHeight;
        AGUIManager::ms_pSingleton->GetSafeArea()->GetDimensions(fScreenWidth, fScreenHeight);
        m_oLeft.m_oTransform.SetTranslation(pData->m_fPausePictureSide, 0.0f);
        m_oRight.m_oTransform.SetTranslation(fScreenWidth - pData->m_fPausePictureSide * 2.0f, 0.0f);

        TString8 strNotFound;
        for (TINT i = 0; i < iNumFinds; i++) {
            const TCHAR *szPicture = GetFindPicture(oFinds.At(i));
            strNotFound = szPicture;
            strNotFound.Concat("1", -1);
            T2GUITextureSection *pFound = T2GUITextureSectionManager::GetTextureSection(szPicture);
            T2GUITextureSection *pNotFound = T2GUITextureSectionManager::GetTextureSection(strNotFound.GetBuffer());
            m_aFinds[i].SetAlpha(0.0f);
            if (!pGame->IsFound(oFinds.At(i))) {
                m_aFinds[i].SetMaterial(pNotFound, TTRUE);
                m_oFade.AddElement(&m_aFinds[i]);
            } else {
                m_aFinds[i].SetMaterial(pFound, TTRUE);
                m_oFade.AddElement(&m_aFinds[i]);
            }
        }

        m_oHint.SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_BOTTOMCENTER);
        m_oHint.m_oTransform.SetTranslation(0.0f, pData->m_fPauseTextTop);
        m_oHint.SetStyle(&AGUIManager::ms_pSingleton->m_pData->m_oPromptText);
        m_oHint.SetAlpha(0.0f);
        m_oFade.AddElement(&m_oHint);
        if (pGame->IsInBaseCamp() == TTRUE) {
            TINT iLevel = pGame->GetLastDoneLevel() - 1;
            if (iLevel >= 0 && iLevel < 8)
                m_oHint.ShowText(T2Locale::ms_pSingleton->GetString(s_aiBonusHints[iLevel]), TTRUE);
        } else {
            TINT iLevel = pGame->m_iLevel;
            if (iLevel >= 0 && iLevel < 10)
                m_oHint.ShowText(T2Locale::ms_pSingleton->GetString(s_aiHints[iLevel]), TTRUE);
        }
        m_oPauseFade.SetPlaying(TTRUE);
        m_oFade.SetPlaying(TTRUE);
    }
    ABaseMenuState::OnInsertion();
}

void AInGamePauseState::OnRemoval()
{
    ShowFinds(TFALSE);
    switch (m_iChosen) {
    case ENTRY_BaseCamp: {
        AReturnToBaseCampState *pState = new (g_apPoolBlocks[0]) AReturnToBaseCampState();
        pState->Enter(MENU_ReturnToBaseCamp);
        break;
    }
    case ENTRY_Audio: {
        AAudioSettingsMenuState *pState = new (g_apPoolBlocks[0]) AAudioSettingsMenuState();
        pState->Enter(MENU_PauseAudio);
        break;
    }
    case ENTRY_Controls: {
        AControllerHelpMenuState *pState = new (g_apPoolBlocks[0]) AControllerHelpMenuState();
        pState->Enter(MENU_PauseLoadGame);
        break;
    }
    case ENTRY_Autosave:
        if (!TSingleton<AAutosaveManager>::ms_pSingleton->m_bEnabled) {
            ACheckAutosaveMenuState *pState = new (g_apPoolBlocks[0]) ACheckAutosaveMenuState();
            pState->Enter(MENU_CheckAutosave);
            break;
        }
    case ENTRY_Leave:
        if (m_bQuit == TTRUE) {
            AInGameQuitState *pState = new (g_apPoolBlocks[0]) AInGameQuitState();
            pState->Enter(MENU_Quit);
        } else {
            AInGameLeaveState *pState = new (g_apPoolBlocks[0]) AInGameLeaveState();
            pState->Enter(MENU_Leave);
        }
        break;
    default:
        AInputManager2::ms_pSingleton->m_oActiveDevice = AInputDeviceHandle();
        AGameEventManager::ms_pSingleton->m_iPaused = 0;
        break;
    }
    ABaseMenuState::OnRemoval();
}

void AInGamePauseState::OnActivate()
{
    ShowFinds(TTRUE);
    ABaseMenuState::OnActivate();
}

void AInGamePauseState::OnDeactivate()
{
    ShowFinds(TFALSE);
    ABaseMenuState::OnDeactivate();
}

void AInGamePauseState::ShowFinds(TBOOL a_bShow)
{
    if (!a_bShow) {
        for (TINT i = 0; i < MAX_FINDS; i++)
            m_aFinds[i].RemoveSelf();
        m_oRight.RemoveSelf();
        m_oLeft.RemoveSelf();
        m_oHint.RemoveSelf();
    } else {
        m_oLeft.T2GUIElement::SetDimensions(0.0f, 0.0f);
        m_oRight.T2GUIElement::SetDimensions(0.0f, 0.0f);
        AGameEventManager *pGame = AGameEventManager::ms_pSingleton;
        AGameEventManager::Finds oFinds;
        pGame->GetFinds(TString8(pGame->GetCurrentLevelName()), oFinds);
        TINT iNumFinds = oFinds.Size();
        for (TINT i = 0; i < iNumFinds; i++) {
            if ((i & 1) == 0)
                AddBelow(&m_aFinds[i], &m_oLeft);
            else
                AddBelow(&m_aFinds[i], &m_oRight);
        }
        T2GUIElement *pRoot = AGUIManager::ms_pSingleton->GetSafeArea();
        pRoot->AddChildTail(&m_oHint);
        pRoot->AddChildTail(&m_oLeft);
        m_oLeft.AddChildTail(&m_oRight);
    }
}

TBOOL AInGamePauseState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_oMenu.m_iState == AGUIMenu::STATE_Open) {
        m_oPauseFade.Update(a_fDeltaTime);
        m_oFade.Update(a_fDeltaTime);
    }
    m_oInput.Update(a_fDeltaTime);
    if (m_oInput.IsJustDown(6) == 1) {
        AGameEventManager::ms_pSingleton->m_iPaused = 0;
        return TTRUE;
    }
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}

void AInGamePauseState::InitQuitOption()
{
    if (APlayerManager::ms_pSingleton->m_oPlayers.Size() == TTRUE || AGameEventManager::ms_pSingleton->IsInBonusLevel() == TTRUE)
        m_bQuit = TTRUE;
}

void AInGamePauseState::InitBaseCampOption()
{
    AGameEventManager *pGameEvents = AGameEventManager::ms_pSingleton;
    m_bBaseCamp = (!pGameEvents->IsInBaseCamp() && pGameEvents->IsLevelOpen(TString8(pGameEvents->GetLevelFile(10)))) || pGameEvents->IsInBonusLevel();
}

void AInGamePauseState::AddBelow(T2GUIElement *a_pElement, T2GUIElement *a_pParent)
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    TFLOAT fWidth;
    TFLOAT fHeight;
    a_pElement->GetDimensions(fWidth, fHeight);
    TFLOAT fParentWidth;
    TFLOAT fParentHeight;
    a_pParent->GetDimensions(fParentWidth, fParentHeight);
    // The height the parent has so far is where the new element goes.
    TFLOAT fTop = fParentHeight;
    a_pElement->SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_TOPCENTER);
    a_pElement->GetTransform().SetTranslation(0.0f, fTop + pData->m_fPauseGap);
    a_pParent->SetDimensions(TMath::Max(fWidth, fParentWidth), fTop + fHeight + pData->m_fPauseGap);
    a_pParent->AddChildTail(a_pElement);
}

void AInGamePauseState::StartFades()
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    AAnimatedValueSettings oParams;
    oParams.m_iHasStopValue = 1;
    oParams.m_fMax = 1.0f;
    oParams.m_iMode = 0;
    oParams.m_fPeriod = pData->m_fPauseFadePeriod;
    oParams.m_fMin = 0.0f;
    oParams.m_fStartValue = 0.0f;
    oParams.m_fStopValue = 1.0f;
    m_oFade.Start(oParams, TNULL);
    oParams.m_fStopValue = pData->m_fPauseFade;
    m_oPauseFade.Start(oParams, TNULL);
}
