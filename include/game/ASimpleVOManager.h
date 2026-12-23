#ifndef GAME_ASIMPLEVOMANAGER_H
#define GAME_ASIMPLEVOMANAGER_H

#include "toshi/Defines.h"
#include "game/TUnkSingletonBase.h"

class TUnk7F0AE88C;

// Plays the voices, one at a time, from a file that holds them all. (Its name
// is from the path in its .rodata: Source/Sound/ASimpleVOManager.cpp.)
class ASimpleVOManager : public TUnkSingletonBase<ASimpleVOManager> {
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

    ASimpleVOManager() __asm__("fn_7F012FF8");
    ~ASimpleVOManager();

    void Unk7F013064() __asm__("fn_7F013064");
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F01308C");
    // Takes the speaker's picture off the screen.
    void Unk7F0132E4() __asm__("fn_7F0132E4");
    void Open(const TCHAR *a_szFile) __asm__("fn_7F013330");
    void Close(TBOOL a_bWait) __asm__("fn_7F0133DC");
    void PlayStream(TINT a_iStream, const TCHAR *a_szText) __asm__("fn_7F013458");
    void Stop() __asm__("fn_7F0134A4");
    TBOOL IsPlaying() __asm__("fn_7F0134B8");
    TBOOL IsPaused() __asm__("fn_7F0134EC");
    void SetPaused(TBOOL a_bPause) __asm__("fn_7F013520");
    void SetVolume(TFLOAT a_fVolume) __asm__("fn_7F0135E0");
    void UpdateVolume() __asm__("fn_7F013630");
    void Play(TINT a_iSound) __asm__("fn_7F0136B4");

    TBOOL IsReady() const TSTRIPPED;

    static ASimpleVOManager *ms_pSingleton __asm__("lbl_801350C0");
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }

    TINT m_iStream;           // 0x4
    TINT m_iState;            // 0x8
    TINT m_iChannel;          // 0xC
    TINT m_iSound;            // 0x10: the sound's number, or -1
    const TCHAR *m_szText;    // 0x14
    TUnk7F0AE88C *m_pUnk18;   // 0x18
    TINT m_iUnk1C;            // 0x1C: 1 while nothing is to be updated
};

inline TBOOL ASimpleVOManager::IsReady() const { return m_iState == STATE_READY || m_iState == STATE_CLOSED; }

#endif
