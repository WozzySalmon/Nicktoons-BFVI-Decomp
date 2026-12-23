#ifndef GAME_AMOVIEPLAYER_H
#define GAME_AMOVIEPLAYER_H

#include "toshi/TSingleton.h"
#include "toshi/TEvent.h"

// The base of the Bink movie player, as in OpenToshi's AMoviePlayer (de Blob):
// the task-like functions (OnUpdate, OnCreate, OnDestroy, OnActivate and
// OnDeactivate) are its own virtual functions after Render, and the vtable
// pointer is after the data (0x20). The code is in src/game/AMoviePlayer.cpp.
class AMoviePlayer : public TSingleton<AMoviePlayer> {
public:
    typedef TUINT32 PLAYFLAGS;
    enum {
        PLAYFLAGS_LOOP = 0x1,
        PLAYFLAGS_MUTE = 0x2,
        PLAYFLAGS_TEXTURE = 0x8 // onto a texture that Render draws, not into the picture
    };

    AMoviePlayer();
    virtual ~AMoviePlayer();

    virtual TBOOL PlayMovie(const TCHAR *a_szName, TUINT32 a_uiTrack, TFLOAT a_fVolume, PLAYFLAGS a_eFlags) = 0; // slot 1
    virtual void StopMovie() = 0;                                                             // slot 2
    virtual void PauseMovie(TBOOL a_bPause) = 0;                                              // slot 3
    virtual void Mute(TBOOL a_bMute);                                                         // slot 4
    virtual TBOOL IsMoviePlaying() = 0;                                                       // slot 5
    virtual TBOOL IsMoviePaused() = 0;                                                        // slot 6
    virtual TBOOL IsFullScreen();                                                             // slot 7
    virtual TINT Unk1();                                                                      // slot 8
    virtual TINT Unk2();                                                                      // slot 9
    virtual TINT Unk3();                                                                      // slot 10
    virtual void SetHideMovie(TBOOL a_bHide);                                                 // slot 11
    virtual void SetFullScreen(TBOOL a_bFullscreen);                                          // slot 12
    virtual void Render(TFLOAT a_fDeltaTime) = 0;                                             // slot 13
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);                                              // slot 14
    virtual void OnCreate();                                                                  // slot 15
    virtual void OnDestroy();                                                                 // slot 16
    virtual void OnActivate();                                                                // slot 17
    virtual void OnDeactivate();                                                              // slot 18

    void ThrowEvent(TBOOL a_bEvent);

    TEmitter<AMoviePlayer, TBOOL> m_SomeEmitter; // 0x4
    TBOOL m_bCreated;                            // 0x10
    TBOOL m_bIsFullscreen;                       // 0x14
    TBOOL m_bIsMuted;                            // 0x18
    TBOOL m_bIsHidden;                           // 0x1C
};

#endif
