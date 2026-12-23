#ifndef GAME_AAUTOSAVEMANAGER_H
#define GAME_AAUTOSAVEMANAGER_H

#include "game/TUnk7F06F378.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk7F0A7C60.h"
#include "toshi/TSingleton.h"

class SaveLoadSKU;

// The autosave (OpenToshi's AAutosaveManager), 0x364 bytes. It keeps a copy
// of the current save slot while it saves, and shows a text that fades in and
// out. Code in game/Unk7F0ADCD0.cpp.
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
    void GetFade(TINT a_iIconState, TUnk7F0676F4 &a_rParams);
    void StartFade(TINT a_iIconState);
    void UpdateFade(TFLOAT a_fDeltaTime);

    // Inline everywhere: the original has no copy of it.
    TBOOL IsUnk35C() const TSTRIPPED;

    // 0x0 is TSingleton (an empty base takes a word here).
    TINT m_eState;                 // 0x4
    TINT m_iIconState;             // 0x8
    TBOOL m_bEnabled;              // 0xC
    TUnk7F0A7C28Record m_oBackup;  // 0x10
    SaveLoadSKU *m_pAutosaveState; // 0x16C
    TUnk7F071B74 m_oText;          // 0x170
    TUnk7F06F378 m_oFade;          // 0x2E4
    TINT m_iUnk35C;                // 0x35C: 1 or 2 when the memory card was changed
};

inline TBOOL AAutosaveManager::IsUnk35C() const
{
    return m_iUnk35C != 0;
}

#endif
