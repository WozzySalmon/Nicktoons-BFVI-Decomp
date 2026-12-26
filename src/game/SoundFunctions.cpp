// Unit 0x7F0158A8-0x7F01610C: functions over the sound manager
// (include/game/ASoundManager.h), which the rest of the game calls.

#include <new>
#include "game/AAudioSettingsMenuState.h"
#include "game/AApplication.h"
#include "game/ASimpleVOManager.h"
#include "game/ASoundManager.h"
#include "game/SoundFunctions.h"
#include "game/ASaveFile.h"


TINT FindSound(const TCHAR *a_szName)
{
    return ASoundManager::GetSingleton()->m_oData.FindSound(a_szName);
}

TINT PlaySoundAtPosition(const TCHAR *a_szName, const TVector4 &a_rcPosition, TINT a_iTrack, TFLOAT a_fDistanceSq)
{
    ASoundManager *pManager = ASoundManager::GetSingleton();
    return pManager->PlayCueAtPosition(pManager->m_oData.FindSound(a_szName), a_rcPosition, a_fDistanceSq, a_iTrack);
}

TINT PlaySound(const TCHAR *a_szName, TINT a_iTrack)
{
    ASoundManager *pManager = ASoundManager::GetSingleton();
    return pManager->PlayCue(pManager->m_oData.FindSound(a_szName), a_iTrack);
}

TINT PlayMusic(const TCHAR *a_szName)
{
    ASoundManager *pManager = ASoundManager::GetSingleton();
    return pManager->PlayMusic(pManager->m_oData.FindSound(a_szName));
}

TINT PlaySpeech(const TCHAR *a_szName)
{
    ASoundManager *pManager = ASoundManager::GetSingleton();
    return pManager->PlaySpeech(pManager->m_oData.FindSound(a_szName));
}

TINT PlaySoundAtPosition(TINT a_iSound, const TVector4 &a_rcPosition, TINT a_iTrack, TFLOAT a_fDistanceSq)
{
    return ASoundManager::GetSingleton()->PlayCueAtPosition(a_iSound, a_rcPosition, a_fDistanceSq, a_iTrack);
}

TINT PlaySound(TINT a_iSound, TINT a_iTrack)
{
    return ASoundManager::GetSingleton()->PlayCue(a_iSound, a_iTrack);
}

TINT PlaySoundEx(TINT a_iSound, TINT a_iPaused, TFLOAT a_fVolume, TFLOAT a_fDelay)
{
    return ASoundManager::GetSingleton()->PlayCueEx(a_iSound, a_fVolume, a_iPaused, a_fDelay, -1, -2, -1, -1);
}

TINT PlayMusic(TINT a_iSound)
{
    return ASoundManager::GetSingleton()->PlayMusic(a_iSound);
}

TINT PlayMusicFrom(TINT a_iSound, TINT a_iStartTime, TINT a_iSample)
{
    return ASoundManager::GetSingleton()->PlayMusicFrom(a_iSound, a_iStartTime, a_iSample);
}

void StopSound(TINT a_iVoice, TFLOAT a_fTime)
{
    ASoundManager::GetSingleton()->StopCue(a_iVoice, a_fTime);
}

void PauseSoundCategory(TINT a_iGroup, TINT a_bPause)
{
    ASoundManager::GetSingleton()->PauseCategory(a_iGroup, a_bPause);
}

void SetMasterVolume(TINT a_iVolume)
{
    ASoundManager::GetSingleton()->SetMasterVolume(a_iVolume);
}

// The volumes of the options menu: the music's...
void SetMusicVolume(TFLOAT a_fVolume)
{
    g_oTheApp.m_pSaveFile->m_pData->m_oSettings.SetMusicVolume(a_fVolume);
    ASoundManager::GetSingleton()->SetCategoryVolume(2, a_fVolume, 0.0f);
}

// ...the effects'...
void SetEffectsVolume(TFLOAT a_fVolume)
{
    g_oTheApp.m_pSaveFile->m_pData->m_oSettings.SetEffectsVolume(a_fVolume);
    ASoundManager::GetSingleton()->SetCategoryVolume(3, a_fVolume, 0.0f);
    ASoundManager::GetSingleton()->SetCategoryVolume(0, a_fVolume, 0.0f);
}

// ...and the speech's.
void SetSpeechVolume(TFLOAT a_fVolume)
{
    g_oTheApp.m_pSaveFile->m_pData->m_oSettings.SetSpeechVolume(a_fVolume);
    ASoundManager::GetSingleton()->SetCategoryVolume(4, a_fVolume, 0.0f);
    ASimpleVOManager::ms_pSingleton->SetVolume(a_fVolume);
}

// The linker left a function out here; only its 0.0f is left. What it did is a
// guess.
void TSTRIPPED fn_7F0158A8_Stripped(TINT a_iVoice)
{
    ASoundManager::GetSingleton()->StopCue(a_iVoice, 0.0f);
}

TBOOL StartLevelSoundLoad(TINT a_iLevel)
{
    return ASoundManager::GetSingleton()->StartLevelLoad(a_iLevel);
}

TBOOL UnloadLevelSounds(TINT a_iLevel)
{
    return ASoundManager::GetSingleton()->UnloadLevel(a_iLevel);
}

TBOOL UnloadLevelSounds()
{
    return ASoundManager::GetSingleton()->UnloadLevel();
}

void SetSoundReverb(TINT a_iOn, TINT a_iPreset)
{
    ASoundManager::GetSingleton()->SetReverb(a_iOn, a_iPreset);
}

TINT GetSoundReverb()
{
    return ASoundManager::GetSingleton()->m_oReverb.m_iPreset;
}

TINT IsSoundUsed(TINT a_iVoice)
{
    return ASoundManager::GetSingleton()->IsCueUsed(a_iVoice);
}

TBOOL IsSoundPaused(TINT a_iVoice)
{
    return ASoundManager::GetSingleton()->IsCuePaused(a_iVoice);
}

TBOOL IsStreamSoundActive(TINT a_iVoice)
{
    return ASoundManager::GetSingleton()->IsStreamCueActive(a_iVoice);
}

void SetSoundVolume(TINT a_iVoice, TFLOAT a_fVolume, TFLOAT a_fTime)
{
    ASoundManager::GetSingleton()->SetSoundVolume(a_iVoice, a_fVolume, a_fTime);
}

void PauseSound(TINT a_iVoice, TINT a_bPause)
{
    ASoundManager::GetSingleton()->PauseCue(a_iVoice, a_bPause);
}

void SetSoundPosition(TINT a_iVoice, const TVector4 &a_rcPosition, TFLOAT a_fTime)
{
    ASoundManager::GetSingleton()->SetSoundPosition(a_iVoice, a_rcPosition, a_fTime);
}

TFLOAT GetSoundCategoryVolume(TINT a_iGroup)
{
    return ASoundManager::GetSingleton()->GetCategoryVolume(a_iGroup);
}

TFLOAT GetMusicVolume()
{
    return ASoundManager::GetSingleton()->GetCategoryVolume(2);
}

TFLOAT GetEffectsVolume()
{
    ASoundManager::GetSingleton()->GetCategoryVolume(3);
    return ASoundManager::GetSingleton()->GetCategoryVolume(0);
}

TFLOAT GetSpeechVolume()
{
    return ASoundManager::GetSingleton()->GetCategoryVolume(4);
}

TINT GetPlayingSound(TINT a_iVoice)
{
    return ASoundManager::GetSingleton()->GetCueSound(a_iVoice);
}

TINT GetStreamSoundTime(TINT a_iVoice)
{
    return ASoundManager::GetSingleton()->GetStreamCueTime(a_iVoice);
}

TINT GetStreamSoundSample(TINT a_iVoice)
{
    return ASoundManager::GetSingleton()->GetStreamCueSample(a_iVoice);
}

// Mono (0) or stereo (1).
void SetSpeakerMode(TINT a_iMode)
{
    ASoundManager *pManager = ASoundManager::GetSingleton();
    switch (a_iMode) {
    case AAudioSettingsMenuState::OUTPUT_Mono:
        pManager->SetSpeakerMode(2);
        break;
    case AAudioSettingsMenuState::OUTPUT_Stereo:
        pManager->SetSpeakerMode(4);
        break;
    }
    g_oTheApp.m_pSaveFile->m_pData->m_oSettings.SetSpeakerMode(a_iMode);
}

TINT GetSpeakerMode()
{
    TINT iMode = ASoundManager::GetSingleton()->m_iSpeakerMode;
    if (iMode == 2)
        return 0;
    if (iMode == 4)
        return 1;
    return 2;
}

TINT GetSpeechChannel()
{
    return 0x11;
}

ASoundData *GetSoundData()
{
    return &ASoundManager::GetSingleton()->m_oData;
}

void ResetSound()
{
    ASoundManager::GetSingleton()->Reset();
}

void StopAllSounds()
{
    ASoundManager::GetSingleton()->StopAllCues();
}

TBOOL IsLevelSoundLoading()
{
    return (TUINT)(ASoundManager::GetSingleton()->m_iLoadState - 1) <= 1;
}

void UpdateLevelSoundLoad()
{
    ASoundManager::GetSingleton()->UpdateLevelLoad();
}

TBOOL IsSoundLooping(TINT a_iSound)
{
    return ASoundManager::GetSingleton()->m_oData.IsLooping(a_iSound);
}

TBOOL IsSoundLoaded(TINT a_iSound)
{
    return ASoundManager::GetSingleton()->m_oData.IsLoaded(a_iSound);
}
