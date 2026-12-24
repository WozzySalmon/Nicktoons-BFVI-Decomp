#ifndef GAME_ABINKMOVIEPLAYER_H
#define GAME_ABINKMOVIEPLAYER_H

#include "game/AMoviePlayer.h"
#include "toshi/TMemory.h"

class AGUIPicture;
class TTextureResourceHAL;

// RAD's Bink movie (only the fields that are used).
struct BINK {
    TUINT32 Width;       // 0x0
    TUINT32 Height;      // 0x4
    TUINT32 Frames;      // 0x8
    TUINT8 m_aUnk00C[0xE4];
    TINT32 NumTracks;    // 0xF0
    TUINT8 m_aUnk0F4[0x168];
    TINT32 *TrackIDs;    // 0x25C
};
typedef BINK *HBINK;

// The Bink movie player (OpenBarnyard's and Unite's ABINKMoviePlayer, 0x160
// bytes). Code in game/ABINKMoviePlayer.cpp.
class ABINKMoviePlayer : public AMoviePlayer {
public:
    ABINKMoviePlayer();
    virtual ~ABINKMoviePlayer();
    static AMoviePlayer *Create();

    virtual TBOOL PlayMovie(const TCHAR *a_szName, TUINT32 a_uiTrack, TFLOAT a_fVolume, PLAYFLAGS a_eFlags);
    virtual void StopMovie();
    virtual void PauseMovie(TBOOL a_bPause);
    virtual void Mute(TBOOL a_bMute);
    virtual TBOOL IsMoviePlaying();
    virtual TBOOL IsMoviePaused();
    virtual void Render(TFLOAT a_fDeltaTime);
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnCreate();
    virtual void OnDestroy();
    virtual TBOOL IsLooping();

    // Plays the movie again from a frame.
    void GoToFrame(TUINT a_uiFrame);
    void SoundOff();
    void SoundOn();
    // Shows the whole picture again.
    void ResetDisplayCopy();
    void CloseMovie();

    TBOOL m_bIsPlaying;             // 0x24
    TBOOL m_bIsPaused;              // 0x28
    TBOOL m_bLoop;                  // 0x2C
    TBOOL m_bToTexture;             // 0x30
    TCHAR m_szMovieName[0x100];     // 0x34
    HBINK m_hBink;                  // 0x134
    TINT m_iFrame;                  // 0x138
    TFLOAT m_fVolume;               // 0x13C
    TUINT32 m_uiTrack;              // 0x140
    PLAYFLAGS m_eFlags;             // 0x144
    void *m_apSoundFuncs[2];        // 0x148
    AGUIPicture *m_pElement;       // 0x150: black, behind the movie
    TMemory::MemBlock *m_pMemBlock; // 0x154
    TINT m_iStartFrame;             // 0x158: or -1
    TTextureResourceHAL *m_pTexture;       // 0x15C
};

#endif
