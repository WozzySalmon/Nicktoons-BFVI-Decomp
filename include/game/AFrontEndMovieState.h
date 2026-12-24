#ifndef GAME_AFRONTENDMOVIESTATE_H
#define GAME_AFRONTENDMOVIESTATE_H

#include "game/AGameState.h"
#include "game/AInputHelper.h"
#include "game/AFullScreenPicture.h"

// The legal text and the logos when the game starts, while it loads what all
// levels share (0x158 bytes; OpenToshi's). Code in game/AFrontEndMovieState.cpp.
class AFrontEndMovieState : public AGameState {
    TDECLARE_CLASS();

public:
    enum STATE {
        STATE_LEGAL = 0,
        STATE_NICK = 1,
        STATE_THQ = 2,
        STATE_BLUETONGUE = 3,
        STATE_BINK = 4,
        STATE_FMOD = 5,
        NUM_STATES
    };

    AFrontEndMovieState();
    virtual ~AFrontEndMovieState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    TBOOL HasBackgroundStoppedShowing();
    TBOOL HasMovieStopped();
    void GoToNextMovie(STATE a_eState);
    void GoToNextBackground(STATE a_eState);
    void InitState(STATE a_eState);
    void UpdateInput();
    void StopMovieIfPlaying();
    TBOOL IsSkipped();
    // Whether the state's picture or movie is there.
    TBOOL IsShowing();

    static const TCHAR *scm_szAssetName[NUM_STATES];

    AFullScreenPicture m_oBackground;   // 0x2C
    TFLOAT m_fBackgroundLeftTime; // 0x124
    STATE m_eState;               // 0x128
    TBOOL m_bSkipMovie;           // 0x12C
    TBOOL m_bSkipAllMovies;       // 0x130
    AInputHelper m_oInput;        // 0x134
    TBOOL m_bEntityDataLoaded;    // 0x154
};

#endif
