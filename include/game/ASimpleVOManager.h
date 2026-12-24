#ifndef GAME_ASIMPLEVOMANAGER_H
#define GAME_ASIMPLEVOMANAGER_H

#include "toshi/Defines.h"
#include "game/TStaticSingleton.h"

class ASubtitle;

// Plays the voices, one at a time, from a file that holds them all. (Its name
// is from the path in its .rodata: Source/Sound/ASimpleVOManager.cpp.)
class ASimpleVOManager : public TStaticSingleton<ASimpleVOManager> {
public:
    enum STATE {
        STATE_OPENING = 1,
        STATE_LOADING,
        STATE_PLAYING,
        STATE_STOPPING,
        STATE_CLOSING,
        STATE_READY,
        STATE_PAUSED,
        STATE_UNK8,
        STATE_CLOSED,
    };

    ASimpleVOManager();
    ~ASimpleVOManager();

    void Update();
    void Update(TFLOAT a_fDeltaTime);
    // Takes the speaker's picture off the screen.
    void StopSubtitle();
    void Open(const TCHAR *a_szFile);
    void Close(TBOOL a_bWait);
    void PlayStream(TINT a_iStream, const TCHAR *a_szText);
    void Stop();
    TBOOL IsPlaying();
    TBOOL IsPaused();
    void SetPaused(TBOOL a_bPause);
    void SetVolume(TFLOAT a_fVolume);
    void UpdateVolume();
    void Play(TINT a_iSound);

    TBOOL IsReady() const TSTRIPPED;

    static ASimpleVOManager *ms_pSingleton __asm__("lbl_801350C0");
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }

    TINT m_iStream;           // 0x4
    TINT m_iState;            // 0x8
    TINT m_iChannel;          // 0xC
    TINT m_iSound;            // 0x10: the sound's number, or -1
    const TCHAR *m_szText;    // 0x14
    ASubtitle *m_pSubtitle;   // 0x18
    TINT m_iPaused;            // 0x1C: 1 while nothing is to be updated
};

inline TBOOL ASimpleVOManager::IsReady() const { return m_iState == STATE_READY || m_iState == STATE_CLOSED; }

#endif
