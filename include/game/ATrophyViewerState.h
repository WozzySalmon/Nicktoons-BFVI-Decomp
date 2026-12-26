#ifndef GAME_ATROPHYVIEWERSTATE_H
#define GAME_ATROPHYVIEWERSTATE_H

#include "game/AGameState.h"
#include "game/AInputHelper.h"
#include "toshi/T2GUIElement.h"

class AButtonPrompt;
class AGUIPolygon;
class AGUIText;
class AGUIFrame;
class T2GUIRectangle;

// The trophies that have been won (0x10C bytes): four pages that slide in from
// the sides. Code in game/ATrophyViewerState.cpp.
class ATrophyViewerState : public AGameState {
    TDECLARE_CLASS();

public:
    enum {
        NUM_PAGES = 4
    };

    enum {
        STATE_Still,
        STATE_FromRight,
        STATE_FromLeft
    };

    struct Page {
        TINT m_iTitle;              // 0x0: the text's number
        TBOOL m_bCanPlay;           // 0x4: whether what is selected can be played
        T2GUIElement *m_pElement;   // 0x8
    };

    ATrophyViewerState();
    virtual ~ATrophyViewerState();
    virtual TBOOL WasControllerRemoved() { return TTRUE; }
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TINT CheckForControllerRemoval() { return 1; }

    TINT m_iState;                // 0x2C
    TFLOAT m_fTime;               // 0x30: since the page was changed
    AGUIFrame *m_pFrame;       // 0x34
    AGUIText *m_pTitle;       // 0x38
    T2GUIElement m_oRoot;         // 0x3C
    T2GUIRectangle *m_pPrompts;     // 0x90: what the next three are in
    AButtonPrompt *m_pBack;        // 0x94
    AButtonPrompt *m_pPlay;        // 0x98
    AButtonPrompt *m_pMove;        // 0x9C
    AGUIPolygon *m_pLeftArrow;   // 0xA0
    AGUIText *m_pLeftText;    // 0xA4
    AGUIPolygon *m_pRightArrow;  // 0xA8
    AGUIText *m_pRightText;   // 0xAC
    Page m_aPages[NUM_PAGES];     // 0xB0
    TINT m_iPage;                 // 0xE0
    TINT m_iOldPage;              // 0xE4
    AInputHelper m_oInput;        // 0xE8
    TFLOAT m_fPulse;              // 0x108: the angle of the arrows' pulse
};

#endif
