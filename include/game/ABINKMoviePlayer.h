#ifndef GAME_ABINKMOVIEPLAYER_H
#define GAME_ABINKMOVIEPLAYER_H

#include "game/AMoviePlayer.h"
#include "toshi/TMemory.h"

// The Bink movie player, as in OpenBarnyard/Unite's ABINKMoviePlayer. Only the
// fields and virtuals of this unit are declared so far.
class ABINKMoviePlayer : public AMoviePlayer {
public:
    ABINKMoviePlayer() __asm__("fn_7F00FF7C");
    static AMoviePlayer *Create();
    virtual TBOOL PlayMovie(const TCHAR *a_szName, PLAYFLAGS a_eFlags, TFLOAT a_fVolume, TINT a_iUnk);
    virtual void StopMovie();
    virtual void PauseMovie(TBOOL a_bPause);
    virtual void Render(TFLOAT a_fDeltaTime);
    void CloseMovie() __asm__("fn_7F010CBC");
    virtual TBOOL IsMoviePlaying();
    virtual TBOOL IsMoviePaused();
    virtual TBOOL IsLooping();

    void SoundOff();
    void SoundOn();

    TBOOL m_bIsPlaying; // 0x24
    TBOOL m_bIsPaused;  // 0x28
    TBOOL m_bLoop;      // 0x2C
    TUINT8 m_aUnk30[0x104]; // 0x30..0x133
    void *m_hBink;      // 0x134
    TUINT8 m_aUnk138[0x1C]; // 0x138..0x153
    TMemory::MemBlock *m_pMemBlock; // 0x154
    TUINT8 m_aUnk158[8]; // 0x158..0x15F
};

#endif
