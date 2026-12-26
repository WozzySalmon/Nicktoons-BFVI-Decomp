// AAudioSettingsMenuState, the menu with the volumes and the subtitles, and
// InGameOptionsTrySavingState, which saves after that.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AMenuIDs.h"
#include "game/ALocaleString.h"
#include "game/AApplication.h"
#include "game/AAudioSettingsMenuState.h"
#include "game/SaveLoadSKU.h"
#include "game/SoundFunctions.h"
#include "game/ARenderer.h"
#include "game/AGUIMenuEntry.h"
#include "game/ASaveFile.h"
#include "toshi/T2Locale.h"
#include "game/AMusicManager.h"
#include "game/AGUIManager.h"
#include "game/AGameStateController.h"


class InGameOptionsTrySavingState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    InGameOptionsTrySavingState(AAudioSettingsMenuState *a_pMenu);
    virtual ~InGameOptionsTrySavingState() {}

    virtual void OnRemoval();

    AAudioSettingsMenuState *m_pMenu; // 0x2D4
};

TDEFINE_CLASS(AAudioSettingsMenuState, ABaseMenuState, 0x10000, 4);
TDEFINE_CLASS_NORUNTIME(InGameOptionsTrySavingState, SaveLoadSKU, 0x10000, 1);

InGameOptionsTrySavingState::InGameOptionsTrySavingState(AAudioSettingsMenuState *a_pMenu) : SaveLoadSKU(g_oTheApp.m_pSaveFile, TTRUE)
{
    m_pMenu = a_pMenu;
}

void InGameOptionsTrySavingState::OnRemoval()
{
    TBOOL bDone = TFALSE;
    switch (GetResult()) {
    case RESULT_CardUnusable:
    case RESULT_NoSpace:
    case RESULT_Done:
        bDone = TTRUE;
        break;
    }
    m_pMenu->OnSaved(bDone);
    SaveLoadSKU::OnRemoval();
}

AAudioSettingsMenuState::AAudioSettingsMenuState()
{
    m_pModeItem = TNULL;
    m_pSubtitlesItem = TNULL;
    m_pVolumeItem1 = TNULL;
    m_pVolumeItem2 = TNULL;
    m_pVolumeItem3 = TNULL;
    m_iOldMode = 2;
    m_fOldVolume1 = 0.0f;
    m_fOldVolume2 = 0.0f;
    m_fOldVolume3 = 0.0f;
    m_iMarked = -1;
    m_fMusicTimer = -1.0f;
    m_iSaved = 0;
    KeepSettings();
}

AAudioSettingsMenuState::~AAudioSettingsMenuState() {}

void AAudioSettingsMenuState::OnInsertion()
{
    const TWCHAR *pTitle = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Audio_Settings);
    const TWCHAR *pMode = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Output);
    const TWCHAR *pSubtitles = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Subtitles);
    const TWCHAR *pVolume1 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Music_Volume);
    const TWCHAR *pVolume2 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_FX_Volume);
    const TWCHAR *pVolume3 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Character_Volume);
    const TWCHAR *pMode0 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Mono);
    const TWCHAR *pMode1 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Stereo);
    const TWCHAR *apSubtitles[3];
    apSubtitles[0] = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_On_All);
    apSubtitles[1] = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_On_Cutscene_Only);
    apSubtitles[2] = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Off);

    m_oMenu.AddText(pTitle, &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);

    m_pModeItem = m_oMenu.AddChoice(pMode, TTRUE, &AGUIManager::ms_pSingleton->m_pData->m_oChoiceValues, &AGUIManager::ms_pSingleton->m_pData->m_oChoiceEntry);
    m_pModeItem->AddValue(pMode0, TTRUE);
    m_pModeItem->AddValue(pMode1, TTRUE);
    TINT iMode = GetSpeakerMode();
    m_pModeItem->m_oValues.Choose(iMode);

    m_pSubtitlesItem = m_oMenu.AddChoice(pSubtitles, TTRUE, &AGUIManager::ms_pSingleton->m_pData->m_oChoiceValues, &AGUIManager::ms_pSingleton->m_pData->m_oChoiceEntry);
    m_pSubtitlesItem->AddValue(apSubtitles[0], TTRUE);
    m_pSubtitlesItem->AddValue(apSubtitles[1], TTRUE);
    m_pSubtitlesItem->AddValue(apSubtitles[2], TTRUE);
    m_pSubtitlesItem->m_oValues.Choose(g_oTheApp.m_pSaveFile->m_pData->m_oSettings.m_uiSubtitles);

    m_pVolumeItem1 = m_oMenu.AddBar(pVolume1, &AGUIManager::ms_pSingleton->m_pData->m_oVolumeSlider, &AGUIManager::ms_pSingleton->m_pData->m_oVolumeSliderEntry, &AGUIManager::ms_pSingleton->m_pData->m_oChoiceEntry);
    m_pVolumeItem1->m_oBar.SetValue(m_fOldVolume1);
    m_pVolumeItem1->SetSound(TFALSE);
    m_pVolumeItem2 = m_oMenu.AddBar(pVolume2, &AGUIManager::ms_pSingleton->m_pData->m_oVolumeSlider, &AGUIManager::ms_pSingleton->m_pData->m_oVolumeSliderEntry, &AGUIManager::ms_pSingleton->m_pData->m_oChoiceEntry);
    m_pVolumeItem2->m_oBar.SetValue(m_fOldVolume2);
    m_pVolumeItem3 = m_oMenu.AddBar(pVolume3, &AGUIManager::ms_pSingleton->m_pData->m_oVolumeSlider, &AGUIManager::ms_pSingleton->m_pData->m_oVolumeSliderEntry, &AGUIManager::ms_pSingleton->m_pData->m_oChoiceEntry);
    m_pVolumeItem3->m_oBar.SetValue(m_fOldVolume3);
    m_pVolumeItem3->SetSound(TFALSE);

    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
}

void AAudioSettingsMenuState::OnRemoval()
{
    if (GetMenuID() == MENU_PauseAudio) {
        AMusicManager *pAudio = AMusicManager::ms_pSingleton;
        if (!pAudio->IsPaused())
            pAudio->QueuePause(1, 1.0f, 0);
    }
    switch (m_iChosen) {
    case CHOICE_Output:
    case CHOICE_Subtitles:
    case CHOICE_MusicVolume:
    case CHOICE_FXVolume:
    case CHOICE_CharacterVolume:
        GoBack();
        break;
    default:
        GoBack();
        RestoreSettings();
        break;
    }
    ABaseMenuState::OnRemoval();
}

TBOOL AAudioSettingsMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_iSaved == 1)
        return TTRUE;

    TINT iMode = m_pModeItem->m_oValues.GetChosen();
    if (GetSpeakerMode() != iMode)
        SetSpeakerMode(iMode);

    TINT iSubtitles = m_pSubtitlesItem->m_oValues.GetChosen();
    AGameSettings &rSettings = g_oTheApp.m_pSaveFile->m_pData->m_oSettings;
    if (rSettings.m_uiSubtitles != iSubtitles)
        rSettings.SetSubtitles(iSubtitles);

    TFLOAT fVolume1 = m_pVolumeItem1->m_oBar.GetValue();
    TFLOAT fVolume2 = m_pVolumeItem2->m_oBar.GetValue();
    TFLOAT fVolume3 = m_pVolumeItem3->m_oBar.GetValue();
    if (GetMusicVolume() != fVolume1)
        SetMusicVolume(fVolume1);
    if (GetEffectsVolume() != fVolume2)
        SetEffectsVolume(fVolume2);
    if (GetSpeechVolume() != fVolume3) {
        SetSpeechVolume(fVolume3);
        PlaySoundEx(5, 0, fVolume3, 0.0f);
    }

    if (GetMenuID() == MENU_PauseAudio) {
        TINT iMarked = m_oMenu.GetCurrent();
        AMusicManager *pAudio = AMusicManager::ms_pSingleton;
        if (m_iMarked != iMarked) {
            m_iMarked = iMarked;
            if (iMarked == 2) {
                m_fMusicTimer = 0.0f;
            } else {
                m_fMusicTimer = -1.0f;
                pAudio->QueuePause(1, 0.0f, 0);
            }
        }
        if (m_fMusicTimer != -1.0f) {
            m_fMusicTimer += a_fDeltaTime;
            if (m_fMusicTimer > 0.5f) {
                pAudio->QueuePause(0, 1.0f, 0);
                m_fMusicTimer = -1.0f;
            }
        }
    }

    if (m_oMenu.IsPressed() == 1)
        m_iChosen = m_oMenu.GetPressed();
    if (m_iChosen > -1) {
        if (GetMenuID() == MENU_PauseAudio)
            return TTRUE;
        m_oMenu.Hide();
        m_oMenu.SetEnabled(TFALSE);
        InGameOptionsTrySavingState *pState = new InGameOptionsTrySavingState(this);
        pState->StartSettingsSave();
        AGameStateController::ms_pSingleton->PushState(pState);
        return TFALSE;
    }
    m_oMenuInput.Update(a_fDeltaTime);
    if (m_iNoBack == 0 && m_oMenuInput.IsJustDown(0) != 0) {
        m_oMenu.PlayBackSound();
        return TTRUE;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AAudioSettingsMenuState::OnSaved(TBOOL a_bDone)
{
    m_oMenu.Show();
    m_oMenu.SetEnabled(TTRUE);
    if (a_bDone == TTRUE) {
        ARenderer::ms_pSingleton->m_bSkipFrame = a_bDone;
        m_iSaved = a_bDone;
    } else {
        m_iSaved = 0;
        m_iChosen = -1;
        m_oMenu.Release();
    }
}

void AAudioSettingsMenuState::KeepSettings()
{
    m_iOldMode = GetSpeakerMode();
    m_uiOldSubtitles = g_oTheApp.m_pSaveFile->m_pData->m_oSettings.m_uiSubtitles;
    m_fOldVolume1 = GetMusicVolume();
    m_fOldVolume2 = GetEffectsVolume();
    m_fOldVolume3 = GetSpeechVolume();
}

void AAudioSettingsMenuState::RestoreSettings()
{
    SetSpeakerMode(m_iOldMode);
    g_oTheApp.m_pSaveFile->m_pData->m_oSettings.SetSubtitles(m_uiOldSubtitles);
    SetMusicVolume(m_fOldVolume1);
    SetEffectsVolume(m_fOldVolume2);
    SetSpeechVolume(m_fOldVolume3);
}
