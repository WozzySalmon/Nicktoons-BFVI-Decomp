#ifndef GAME_AAUDIOSETTINGSMENUSTATE_H
#define GAME_AAUDIOSETTINGSMENUSTATE_H

#include "game/ABaseMenuState.h"

class AGUIMenuChoice;
class AGUIMenuSlider;

// The menu with the volumes and the subtitles (0x1600 bytes). Code in
// game/AAudioSettingsMenuState.cpp.
class AAudioSettingsMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    // The values of CHOICE_Output (SetSpeakerMode)
    enum {
        OUTPUT_Mono,
        OUTPUT_Stereo
    };

    // m_iChosen
    enum {
        CHOICE_Output,
        CHOICE_Subtitles,
        CHOICE_MusicVolume,
        CHOICE_FXVolume,
        CHOICE_CharacterVolume
    };

    AAudioSettingsMenuState();
    virtual ~AAudioSettingsMenuState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();

    // After trying to save.
    void OnSaved(TBOOL a_bDone);
    // Keeps the settings as they are now, and puts them back.
    void KeepSettings();
    void RestoreSettings();

    AGUIMenuChoice *m_pModeItem;      // 0x15CC: mono or stereo
    AGUIMenuChoice *m_pSubtitlesItem; // 0x15D0
    AGUIMenuSlider *m_pVolumeItem1; // 0x15D4
    AGUIMenuSlider *m_pVolumeItem2; // 0x15D8
    AGUIMenuSlider *m_pVolumeItem3; // 0x15DC
    TINT m_iOldMode;                    // 0x15E0
    TUINT8 m_uiOldSubtitles;            // 0x15E4
    TFLOAT m_fOldVolume1;               // 0x15E8
    TFLOAT m_fOldVolume2;               // 0x15EC
    TFLOAT m_fOldVolume3;               // 0x15F0
    TINT m_iMarked;                     // 0x15F4: the entry that was marked last
    TFLOAT m_fMusicTimer;               // 0x15F8: until the music plays, or -1
    TINT m_iSaved;                      // 0x15FC
};

#endif
