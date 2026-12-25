#ifndef GAME_SOUNDFUNCTIONS_H
#define GAME_SOUNDFUNCTIONS_H

// The functions over the sound manager that the rest of the game calls
// (src/game/SoundFunctions.cpp).

#include "toshi/Defines.h"

class ASoundData;
class TVector4;

TINT FindSound(const TCHAR *a_szName);
TINT PlaySoundAtPosition(const TCHAR *a_szName, const TVector4 &a_rcPosition, TINT a_iTrack, TFLOAT a_fDistanceSq);
TINT PlaySound(const TCHAR *a_szName, TINT a_iTrack);
TINT PlayMusic(const TCHAR *a_szName);
TINT PlaySpeech(const TCHAR *a_szName);
TINT PlaySoundAtPosition(TINT a_iSound, const TVector4 &a_rcPosition, TINT a_iTrack, TFLOAT a_fDistanceSq);
TINT PlaySound(TINT a_iSound, TINT a_iTrack);
TINT PlaySoundEx(TINT a_iSound, TINT a_iPaused, TFLOAT a_fVolume, TFLOAT a_fDelay);
TINT PlayMusic(TINT a_iSound);
TINT PlayMusicFrom(TINT a_iSound, TINT a_iStartTime, TINT a_iSample);
void StopSound(TINT a_iVoice, TFLOAT a_fTime);
void PauseSoundCategory(TINT a_iGroup, TINT a_bPause);
void SetMasterVolume(TINT a_iVolume);
void SetMusicVolume(TFLOAT a_fVolume);
void SetEffectsVolume(TFLOAT a_fVolume);
void SetSpeechVolume(TFLOAT a_fVolume);
TBOOL StartLevelSoundLoad(TINT a_iLevel);
TBOOL UnloadLevelSounds(TINT a_iLevel);
TBOOL UnloadLevelSounds();
void SetSoundReverb(TINT a_iOn, TINT a_iPreset);
TINT GetSoundReverb();
TINT IsSoundUsed(TINT a_iVoice);
TBOOL IsSoundPaused(TINT a_iVoice);
TBOOL IsStreamSoundActive(TINT a_iVoice);
void SetSoundVolume(TINT a_iVoice, TFLOAT a_fVolume, TFLOAT a_fTime);
void PauseSound(TINT a_iVoice, TINT a_bPause);
void SetSoundPosition(TINT a_iVoice, const TVector4 &a_rcPosition, TFLOAT a_fTime);
TFLOAT GetSoundCategoryVolume(TINT a_iGroup);
TFLOAT GetMusicVolume();
TFLOAT GetEffectsVolume();
TFLOAT GetSpeechVolume();
TINT GetPlayingSound(TINT a_iVoice);
TINT GetStreamSoundTime(TINT a_iVoice);
TINT GetStreamSoundSample(TINT a_iVoice);
void SetSpeakerMode(TINT a_iMode);
TINT GetSpeakerMode();
TINT GetSpeechChannel();
ASoundData *GetSoundData();
void ResetSound();
void StopAllSounds();
TBOOL IsLevelSoundLoading();
void UpdateLevelSoundLoad();
TBOOL IsSoundLooping(TINT a_iSound);
TBOOL IsSoundLoaded(TINT a_iSound);

// Stops the speech (its code is in the sound library).
extern "C" void FSOUND_Update();

#endif
