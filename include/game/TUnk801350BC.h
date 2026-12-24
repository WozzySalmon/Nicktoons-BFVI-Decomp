#ifndef GAME_TUNK801350BC_H
#define GAME_TUNK801350BC_H

#include "toshi/Defines.h"
#include "toshi/T2SList.h"
#include "game/TUnkSingletonBase.h"

class TUnk801350BC;

// A command in the music's queue (a node of its lists). Fades and tracks run
// one after the other; Update returns TTRUE when the command is done.
class TUnk801350BCCommand : public T2GenericSList::Node {
public:
    virtual ~TUnk801350BCCommand() {}
    // Called when the command becomes the current one.
    virtual void Start() = 0;
    virtual TBOOL Update(TFLOAT a_fDeltaTime) = 0;
    // 0: play, 1: fade out and stop, 2: fade out and pause, 3: resume with a
    // fade in, 4: play a streamed track.
    virtual TINT GetType() = 0;
    virtual TINT GetTrack() { return -1; }

    TUnk801350BC *m_pManager; // 0x4
};

// The track that was playing when it was saved, to go on with it later.
struct TUnk801350BCParams {
    void Reset()
    {
        m_iVoice = -1;
        m_iTrack = -1;
        m_iUnk8 = -2;
        m_iUnkC = -1;
        m_iUnk10 = -1;
        m_iUnk14 = 1;
    }

    TINT m_iVoice;
    TINT m_iTrack;
    TINT m_iUnk8;
    TINT m_iUnkC;
    TINT m_iUnk10;
    TINT m_iUnk14; // 1: start from the beginning
};

// The music (0x54 bytes): it plays one track at a time through the sound
// manager and runs a queue of fade commands. TUnk80195710 in Nicktoons
// Unite!.
class TUnk801350BC : public TUnkSingletonBase<TUnk801350BC> {
public:
    TUnk801350BC() ;
    ~TUnk801350BC();

    void Update(TFLOAT a_fDeltaTime);
    // Whether the command still has something to do: pausing the paused music
    // hasn't, nor has resuming music that plays.
    TBOOL IsCommandValid(TUnk801350BCCommand *a_pCommand) ;
    // Holds the queue, or lets it go on.
    void HoldQueue(TBOOL a_bHold) ;
    // Queues a command (on the second list while the queue is held).
    void QueueCommand(TUnk801350BCCommand *a_pCommand);
    // Deletes every queued command and the current one.
    void ClearQueue() ;
    // Plays a track, with a fade in of a_fUnk1. When it has ended it starts
    // again after a random pause of up to a_fUnk2.
    void QueuePlay(TINT a_iId, TFLOAT a_fUnk1, TFLOAT a_fUnk2) ;
    void QueuePlay(TINT a_iTrack, TINT a_iUnk10, TINT a_iUnk1C, TFLOAT a_fUnk1, TFLOAT a_fUnk2) ;
    void QueueFadeOut(TFLOAT a_fDuration) ;
    void QueuePause(TBOOL a_bPause, TFLOAT a_fDuration) ;
    // Pauses (or resumes) the music with a fade.
    void QueuePause(TINT a_bPause, TFLOAT a_fDuration, TINT a_iArg3) ;
    TBOOL CanQueuePause(T2SList<TUnk801350BCCommand> &a_rList, TBOOL a_bPause) ;
    TBOOL IsPaused();
    void Stop();
    void Play(TINT a_iTrack);
    TFLOAT GetGroupVolume();
    void SetVolume(TFLOAT a_fVolume);
    TBOOL IsPlaying();
    void SetPaused(TBOOL a_bPause);
    void PlayStreamed(TINT a_iTrack, TINT a_iUnk1, TINT a_iUnk2);
    // Keeps which track plays (if a_bOnlyTrack, only if it is a_iTrack).
    void SavePosition(TBOOL a_bOnlyTrack, TINT a_iTrack) ;
    // Plays the track that SavePosition kept.
    TBOOL ResumeSaved(TFLOAT a_fValue) ;
    // Whether the track plays or is about to.
    TBOOL IsTrackPlaying(TINT a_iTrack) ;
    void StopAll() ;
    void PauseNow() __asm__("PauseNow__12TUnk801350BC");
    void Unk7F012938(TINT a_iUnk) __asm__("fn_7F012938");
    // Whether the current command is of this type.
    TBOOL IsCurrentCommand(TINT a_iType) ;

    static TUnk801350BC *ms_pSingleton __asm__("lbl_801350BC");

    TINT m_iUnk04;                          // 0x4: the voice, or -1
    TINT m_iUnk08;                          // 0x8: the track
    TINT m_iUnk0C;                          // 0xC
    TFLOAT m_fUnk10;                        // 0x10: time until the track starts again
    TFLOAT m_fUnk14;                        // 0x14: the longest pause
    TINT m_iState;                          // 0x18: 0: nothing, 1: playing, 2: waiting, 3: paused
    TUnk801350BCCommand *m_pCommand;        // 0x1C: the current command
    TINT m_iHold;                           // 0x20: 1 while the queue is held
    T2SList<TUnk801350BCCommand> m_oQueue;  // 0x24
    T2SList<TUnk801350BCCommand> m_oHeld;   // 0x28: commands queued while held
    TUnk801350BCParams m_oSaved;            // 0x2C
    TINT m_iUnk44;                          // 0x44: 1: the track starts again
    TINT m_iUnk48;                          // 0x48
    TINT m_iUnk4C;                          // 0x4C
    TINT m_iUnk50;                          // 0x50
};

#endif
