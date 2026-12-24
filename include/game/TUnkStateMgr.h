#ifndef GAME_TUNKSTATEMGR_H
#define GAME_TUNKSTATEMGR_H

#include "game/TUnkSingletonBase.h"
#include "toshi/T2Vector.h"

class AGameState;
class T2GUIRectangle;

// The stack of game states (0x64 bytes), kept in lbl_801351C8. It also fades
// the screen and shows the black bars of the cut scenes. Code in
// game/TUnkStateMgr.cpp.
class TUnkStateMgr : public TUnkSingletonBase<TUnkStateMgr> {
public:
    typedef T2Vector<AGameState *, 10> States;

    TUnkStateMgr();
    virtual ~TUnkStateMgr();

    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    // Makes the elements, and the first state.
    void Create();
    void Update(TFLOAT a_fDeltaTime);
    // Takes the last state and the elements away.
    void Destroy();

    void PushState(AGameState *a_pState);
    void PopCurrentState();
    void PopState(AGameState *a_pState);
    AGameState *GetCurrentState();
    // All but the first state.
    void PopAllStates();

    void SetFadeVisible(TBOOL a_bVisible);
    void SetFadeAlpha(TFLOAT a_fAlpha);
    TFLOAT GetFadeAlpha();
    void FadeOut(TFLOAT a_fDuration);
    void FadeIn(TFLOAT a_fDuration);
    TBOOL IsFading();
    void UpdateFade(TFLOAT a_fDeltaTime);
    void DestroyElements();

    // The black bars, which move in or out in a_fDuration.
    void ShowBars(TBOOL a_bShow, TFLOAT a_fDuration);
    void UpdateBars(TFLOAT a_fDeltaTime);

    static TUnkStateMgr *ms_pSingleton __asm__("lbl_801351C8");

    States m_vStates;            // 0x4
    TBOOL m_bPushing;            // 0x30
    TFLOAT m_fFadeTime;          // 0x34
    TFLOAT m_fFadeDuration;      // 0x38: 0.0f when it doesn't fade
    TBOOL m_bFadeOut;            // 0x3C
    T2GUIRectangle *m_pFade;       // 0x40
    TFLOAT m_fBarsTime;          // 0x44
    TFLOAT m_fBarsDuration;      // 0x48: 0.0f when they don't move
    TBOOL m_bShowBars;           // 0x4C
    T2GUIRectangle *m_pTopBar;     // 0x50
    T2GUIRectangle *m_pBottomBar;  // 0x54
    TFLOAT m_fTopBarHeight;      // 0x58
    TFLOAT m_fBottomBarHeight;   // 0x5C
};

#endif
