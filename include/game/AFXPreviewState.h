#ifndef GAME_AFXPREVIEWSTATE_H
#define GAME_AFXPREVIEWSTATE_H

#include "game/AFXCompositionInstance.h"
#include "game/AGameState.h"
#include "game/AInputHelper.h"
#include "toshi/T2GUITextBox.h"

// Previews an effect composition (0x238 bytes; the class's name isn't in the
// game). Nothing makes it: its constructor was removed. Code in
// game/AFXPreviewState.cpp.
class AFXPreviewState : public AGameState {
public:
    enum {
        STATE_LoadModels,
        STATE_LoadParticles,
        STATE_LoadEffects,
        STATE_Running
    };

    enum {
        NUM_MODELS = 2,
        MODEL_None = 3
    };

    AFXPreviewState() TSTRIPPED;
    virtual ~AFXPreviewState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    AModelInstance *m_apModels[NUM_MODELS]; // 0x2C: to compare its size with
    TINT m_iState;                          // 0x34
    AFXCompositionInstance m_oEffect;       // 0x40
    AInputHelper m_oInput;                  // 0x110
    TINT m_iModel;                          // 0x130: that is shown
    TBOOL m_bRotating;                      // 0x134: the effect moves in a circle
    TBOOL m_bHelp;                          // 0x138
    TFLOAT m_fTime;                         // 0x13C
    T2GUITextBox m_oMovementText;           // 0x140
    T2GUITextBox m_oHelpText;               // 0x1BC
};

#endif
