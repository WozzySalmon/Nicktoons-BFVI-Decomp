#ifndef GAME_ACREDITSMENUSTATE_H
#define GAME_ACREDITSMENUSTATE_H

#include "game/ABaseMenuState.h"
#include "game/AInputHelper.h"
#include "game/ACreditsLine.h"

// The credits (0x25EC bytes). Code in game/ACreditsMenuState.cpp.
class ACreditsMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    enum {
        NUM_LINES = 30, // on the screen at a time
        NUM_STYLES = 7,
        NUM_TEXTS = 288
    };

    // Goes through the styles of the texts.
    class StyleIterator {
    public:
        void Reset();
        const TINT *GetNext();
        TBOOL IsAtEnd();

        TINT m_iIndex;

        // The style of each text.
        static const TINT ms_aiStyles[NUM_TEXTS];
    };

    struct Style {
        T2GUIFont *m_pFont;
        TFLOAT m_fGap; // above it
        TUINT32 m_uiColour;
        TFLOAT m_fScale;
    };

    ACreditsMenuState();
    virtual ~ACreditsMenuState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();

    // Whether the player skips the credits.
    TBOOL IsSkipped(TFLOAT a_fDeltaTime);

    AInputHelper m_oInput;             // 0x15CC
    ACreditsLine m_aLines[NUM_LINES];  // 0x15EC
    TINT m_iLine;                      // 0x2564: the last one
    StyleIterator m_oStyles;           // 0x2568
    Style m_aStyles[NUM_STYLES];       // 0x256C
    TINT m_iText;                      // 0x25DC: its text's number
    TFLOAT m_fWidth;                   // 0x25E0
    TFLOAT m_fHeight;                  // 0x25E4
    TBOOL m_bEndOfGame;                // 0x25E8: the game is done
};

#endif
