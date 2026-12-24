#ifndef GAME_AGAMESTATE_H
#define GAME_AGAMESTATE_H

#include "toshi/TObject.h"
#include "toshi/T2DList.h"
#include "game/AInputButtons.h"

// The base of the game's states, as in OpenBarnyard. The states are kept in a
// stack (game/AGameStateController.h), and each can have child states.
class AGameState : public TObject, public T2DList<AGameState>::Node {
    TDECLARE_CLASS();

public:
    // m_uiStateFlags
    enum {
        FLAG_Active = 1,
        FLAG_Inserted = 2,
        FLAG_Suspended = 4
    };

    AGameState();
    virtual ~AGameState();
    virtual void Unk7F045AF8() {}
    virtual TBOOL WasControllerRemoved() { return TFALSE; }
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnSuspend();
    virtual void OnResume(AGameState *a_pPrev);
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TBOOL CanActivateConsoleState() { return TTRUE; }
    virtual TINT CheckForControllerRemoval() { return 0; }
    virtual TINT PauseOnControllerReinserted() { return 0; }

    // Takes the element over the screen away and frees its picture.
    static void DestroyLoadIcon();
    // Leaves the state on top of the stack.
    void RemoveSelf();

    // Used by the stack: call the event when it is due.
    void DoDeactivate() TSTRIPPED;
    void DoRemoval() TSTRIPPED;
    TUINT8 GetFlags() const TSTRIPPED;
    TUINT8 GetFlags(TUINT8 a_uiMask) const TSTRIPPED;

    T2DList<AGameState> m_ChildStates; // 0xC
    AInputButtons m_oInputButtons;             // 0x14: the keyboard key it watches
    TINT m_iUnk24;                     // 0x24
    TUINT8 m_uiStateFlags;                   // 0x28
};

inline TUINT8 AGameState::GetFlags() const { return m_uiStateFlags; }
inline TUINT8 AGameState::GetFlags(TUINT8 a_uiMask) const { return GetFlags() & a_uiMask; }

inline void AGameState::DoDeactivate()
{
    if (GetFlags(FLAG_Active)) {
        OnDeactivate();
        m_uiStateFlags &= ~FLAG_Active;
    }
}

inline void AGameState::DoRemoval()
{
    if (GetFlags(FLAG_Inserted)) {
        OnRemoval();
        m_uiStateFlags &= ~FLAG_Inserted;
    }
}

#endif
