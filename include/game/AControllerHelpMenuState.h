#ifndef GAME_ACONTROLLERHELPMENUSTATE_H
#define GAME_ACONTROLLERHELPMENUSTATE_H

#include "game/ABaseMenuState.h"

class AGUIMenuChoice;

// The menu with a controller's layout and whether it vibrates (0x17E0 bytes).
// Code in game/AControllerHelpMenuState.cpp.
class AControllerHelpMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    // m_iChosen
    enum {
        CHOICE_Layout,
        CHOICE_Vibration
    };

    AControllerHelpMenuState();
    virtual ~AControllerHelpMenuState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();

    // After trying to save.
    void OnSaved(TBOOL a_bDone);
    // Keeps the settings as they are now, and puts them back.
    void KeepSettings();
    void RestoreSettings();
    // The choice for a controller that vibrates or not, and back.
    TINT GetVibrationChoice(TINT a_iOn);
    TINT GetVibrationOn(TINT a_iChoice);
    // The settings of the menu's controller, or of the first one if it has
    // none. With a_bTry it vibrates for a moment.
    void SetVibration(TINT a_iOn, TBOOL a_bTry, TINT a_iController);
    TINT GetVibration();
    TINT GetLayout();
    void SetLayout(TINT a_iLayout);

    AGUIMenuChoice *m_pLayoutItem;    // 0x15CC
    AGUIMenuChoice *m_pVibrationItem; // 0x15D0
    TINT m_iOldLayout;                  // 0x15D4
    TINT m_iOldVibration;               // 0x15D8
    TINT m_iSaved;                      // 0x15DC
    TWCHAR m_awszLayout[0x80];          // 0x15E0
    TWCHAR m_awszVibration[0x80];       // 0x16E0
};

#endif
