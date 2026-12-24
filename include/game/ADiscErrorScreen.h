#ifndef GAME_ADISCERRORSCREEN_H
#define GAME_ADISCERRORSCREEN_H

#include "game/TUnkSingletonBase.h"

// The disc error screen (0x18 bytes; TUnk80195F48 in Nicktoons Unite!), kept
// in lbl_801350A0. While something loads it looks at the disc drive: on an
// error it stops the sound, the movie and the vibration, and shows a message
// until the disc is back. Code in game/ADiscErrorScreen.cpp.
class ADiscErrorScreen : public TUnkSingletonBase<ADiscErrorScreen> {
public:
    ADiscErrorScreen();
    ~ADiscErrorScreen();

    // Looks at the drive, if the screen exists.
    static void CheckCallback();

    void Check();
    TBOOL IsError();
    void Show();
    void ResetLanguage();
    // The message for a status of the drive, or TNULL.
    const TCHAR *GetMessage(TINT a_iStatus);
    void Pause();
    void Resume();

    static ADiscErrorScreen *ms_pSingleton __asm__("lbl_801350A0");

    TINT m_iLanguage;       // 0x4: the row of the messages
    TINT m_iUnk08;          // 0x8
    TBOOL m_bWasPaused;     // 0xC: the vibration was paused already
    TBOOL m_bMoviePlaying;  // 0x10
    TUINT m_uiMovieFrame;   // 0x14
};

#endif
