#ifndef GAME_AAUDIOSETTINGSMENUSTATE_H
#define GAME_AAUDIOSETTINGSMENUSTATE_H

#include "game/ABaseMenuState.h"

class TUnk7F06ListItem;
class TUnk7F06SliderItem;

// The menu with the volumes and the subtitles (0x1600 bytes). Code in
// game/Unk7F047360.cpp.
class AAudioSettingsMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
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

    TUnk7F06ListItem *m_pModeItem;      // 0x15CC: mono or stereo
    TUnk7F06ListItem *m_pSubtitlesItem; // 0x15D0
    TUnk7F06SliderItem *m_pVolumeItem1; // 0x15D4
    TUnk7F06SliderItem *m_pVolumeItem2; // 0x15D8
    TUnk7F06SliderItem *m_pVolumeItem3; // 0x15DC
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
