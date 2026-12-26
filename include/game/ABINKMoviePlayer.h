#ifndef GAME_ABINKMOVIEPLAYER_H
#define GAME_ABINKMOVIEPLAYER_H

#include "game/AMoviePlayer.h"
#include "toshi/TMemory.h"

class AGUIPicture;
class TTextureResourceHAL;

// RAD's Bink movie, with the names of Bink 1.5k's bink.h (in OpenJPOG), up to
// the last member that is known. This game's library has the same layout.
struct BINK {
    struct Rect {
        TINT32 Left, Top, Width, Height;
    };

    TUINT32 Width;            // 0x0
    TUINT32 Height;           // 0x4
    TUINT32 Frames;           // 0x8
    TUINT32 FrameNum;         // 0xC: the one to show, from 1
    TUINT32 LastFrameNum;     // 0x10
    TUINT32 FrameRate;        // 0x14: divided by the next one
    TUINT32 FrameRateDiv;     // 0x18
    TUINT32 ReadError;        // 0x1C
    TUINT32 OpenFlags;        // 0x20
    TUINT32 BinkType;         // 0x24
    TUINT32 Size;             // 0x28: of the file
    TUINT32 FrameSize;        // 0x2C
    TUINT32 SndSize;          // 0x30
    Rect FrameRects[8];       // 0x34: what changed in the frame
    TINT32 NumRects;          // 0xB4
    TUINT32 PlaneNum;         // 0xB8: which of the two planes is shown
    void *YPlane[2];          // 0xBC
    void *APlane[2];          // 0xC4
    TUINT32 YWidth;           // 0xCC
    TUINT32 YHeight;          // 0xD0
    TUINT32 UVWidth;          // 0xD4
    TUINT32 UVHeight;         // 0xD8
    void *MaskPlane;          // 0xDC
    TUINT32 MaskPitch;        // 0xE0
    TUINT32 MaskLength;       // 0xE4
    TUINT32 LargestFrameSize; // 0xE8
    TUINT32 InternalFrames;   // 0xEC
    TINT32 NumTracks;         // 0xF0
    TUINT32 Highest1SecRate;  // 0xF4
    TUINT32 Highest1SecFrame; // 0xF8
    TINT32 Paused;            // 0xFC
    TUINT32 BackgroundThread; // 0x100
    void *compframe;          // 0x104
    void *preloadptr;         // 0x108
    TUINT32 *frameoffsets;    // 0x10C
    TUINT8 bio[0x13C];        // 0x110: what reads the file (a BINKIO)
    TUINT8 *ioptr;            // 0x24C
    TUINT32 iosize;           // 0x250
    TUINT32 decompwidth;      // 0x254
    TUINT32 decompheight;     // 0x258
    TINT32 *trackindexes;     // 0x25C: which track each of the playing ones is
    TUINT32 *tracksizes;      // 0x260
    TUINT32 *tracktypes;      // 0x264
    TINT32 *trackIDs;         // 0x268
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
