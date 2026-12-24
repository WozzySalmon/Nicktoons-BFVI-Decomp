#ifndef GAME_AAUTOSAVEMANAGER_H
#define GAME_AAUTOSAVEMANAGER_H

#include "game/AGUIFadeAnimation.h"
#include "game/AGUIText.h"
#include "game/ASaveFile.h"
#include "toshi/TSingleton.h"

class SaveLoadSKU;

// The autosave (OpenToshi's AAutosaveManager), 0x364 bytes. It keeps a copy
// of the current save slot while it saves, and shows a text that fades in and
// out. Code in game/AAutosaveState.cpp.
class AAutosaveManager : public TSingleton<AAutosaveManager> {
public:
    enum STATE {
        STATE_Idle,
        STATE_Start,
        STATE_Save,
        STATE_Saving,
        STATE_Done,
        STATE_Failed
    };

    // m_iIconState
    enum ICONSTATE {
        ICONSTATE_FadeIn,
        ICONSTATE_FadeOut,
        ICONSTATE_Shown,
        ICONSTATE_Hidden
    };

    AAutosaveManager();
    virtual ~AAutosaveManager();

    void SetUpText();
    // The result of a save; the slot is restored unless it succeeded.
    void OnSaveFinished(TINT a_iResult);
    // Puts the copy back into the current slot.
    void RestoreSlot();
    // Stops the save's memory-card job.
    void CancelSave();
    void Update(TFLOAT a_fDeltaTime);
    void UpdateTextPosition();
    // Starts an autosave.
    void Save();
    void GetFade(TINT a_iIconState, AAnimatedValueSettings &a_rParams);
    void StartFade(TINT a_iIconState);
    void UpdateFade(TFLOAT a_fDeltaTime);

    // Inline everywhere: the original has no copy of it.
    TBOOL WasCardChanged() const TSTRIPPED;

    // 0x0 is TSingleton (an empty base takes a word here).
    TINT m_eState;                 // 0x4
    TINT m_iIconState;             // 0x8
    TBOOL m_bEnabled;              // 0xC
    ASaveSlot m_oBackup;  // 0x10
    SaveLoadSKU *m_pAutosaveState; // 0x16C
    AGUIText m_oText;          // 0x170
    AGUIFadeAnimation m_oFade;          // 0x2E4
    TINT m_iCardChanged;                // 0x35C: 1 or 2 when the memory card was changed
};

inline TBOOL AAutosaveManager::WasCardChanged() const
{
    return m_iCardChanged != 0;
}

#endif
