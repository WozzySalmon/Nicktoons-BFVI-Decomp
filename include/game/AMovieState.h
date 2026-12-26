#ifndef GAME_AMOVIESTATE_H
#define GAME_AMOVIESTATE_H

#include "game/AGameState.h"
#include "game/AInputHelper.h"
#include "game/ALoadingText.h"
#include "toshi/T2GUIRectangle.h"
#include "toshi/T2DynamicVector.h"

class ASubtitle;

// Plays movies one after the other, then enters the state a_pNext (0x48C
// bytes). Code in game/AMovieState.cpp.
class AMovieState : public AGameState {
    TDECLARE_CLASS();

public:
    enum {
        STATE_Loading,
        STATE_Playing,
        STATE_Done
    };

    AMovieState(const TCHAR *a_szName, TBOOL a_bSound, TBOOL a_bOfLanguage, AGameState *a_pNext);
    AMovieState(const TCHAR **a_pszNames, TINT a_iNumMovies, TBOOL a_bSound, TBOOL a_bOfLanguage, AGameState *a_pNext);
    virtual ~AMovieState();
    virtual TBOOL WasControllerRemoved() { return TTRUE; }
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TINT CheckForControllerRemoval();
    // Plays the current one.
    virtual void PlayMovie(TINT a_iFlags);

    void NextMovie();
    void StopMovie();
    TBOOL IsMovieDone();
    void PlaceText();

    T2DynamicVector<const TCHAR *> m_aMovies; // 0x2C
    TBOOL m_bSound;                // 0x44: with the language's sound
    TBOOL m_bOfLanguage;           // 0x48: the language is a part of the file's name
    TINT m_iMovie;                 // 0x4C
    AGameState *m_pNext;           // 0x50
    TINT m_iState;                 // 0x54
    T2GUIRectangle m_oUnused58;         // 0x58
    ASubtitle *m_pSubtitles;    // 0xD0
    TINT m_iOldMode;               // 0xD4: the control mode before
    AInputHelper m_oInput;         // 0xD8
    TINT m_iOldGroups;             // 0xF8: the GUI's groups before
    ALoadingText m_oText;          // 0xFC: while it loads
    TBOOL m_bAnyButton;            // 0x478: ends it
    TBOOL m_bShowBackground;       // 0x47C
    TBOOL m_bAutosaves;               // 0x480: autosaves at the end
    TBOOL m_bCredits;              // 0x484: come after it
    TFLOAT m_fTime;                // 0x488: since it started
};

#endif
