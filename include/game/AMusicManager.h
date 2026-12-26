#ifndef GAME_AMUSICMANAGER_H
#define GAME_AMUSICMANAGER_H

#include "toshi/Defines.h"
#include "toshi/T2SList.h"
#include "toshi/TStaticSingleton.h"

class AMusicManager;

// A command in the music's queue (a node of its lists). Fades and tracks run
// one after the other; Update returns TTRUE when the command is done.
class AMusicCommand : public T2GenericSList::Node {
public:
    // GetType: play a track, fade out and stop, fade out and pause, go on with a
    // fade in, play a streamed track
    enum {
        TYPE_Play,
        TYPE_Stop,
        TYPE_Pause,
        TYPE_Resume,
        TYPE_Stream,
        TYPE_Unused5
    };

    virtual ~AMusicCommand() {}
    // Called when the command becomes the current one.
    virtual void Start() = 0;
    virtual TBOOL Update(TFLOAT a_fDeltaTime) = 0;
    // A TYPE.
    virtual TINT GetType() = 0;
    virtual TINT GetTrack() { return -1; }

    AMusicManager *m_pManager; // 0x4
};

// The track that was playing when it was saved, to go on with it later.
struct AMusicPosition {
    void Reset()
    {
        m_iVoice = -1;
        m_iTrack = -1;
        m_iSample = -2;
        m_iTime = -1;
        m_iLastTime = -1;
        m_iFromStart = 1;
    }

    TINT m_iVoice;
    TINT m_iTrack;
    TINT m_iSample;
    TINT m_iTime;
    TINT m_iLastTime;
    TINT m_iFromStart; // 1: start from the beginning
};

// The music (0x54 bytes): it plays one track at a time through the sound
// manager and runs a queue of fade commands. AMusicManager in Nicktoons
// Unite!.
class AMusicManager : public TStaticSingleton<AMusicManager> {
public:
    // m_iState
    enum {
        STATE_Stopped,
        STATE_Playing,
        STATE_Waiting,
        STATE_Paused
    };

    AMusicManager() ;
    ~AMusicManager();

    void Update(TFLOAT a_fDeltaTime);
    // Whether the command still has something to do: pausing the paused music
    // hasn't, nor has resuming music that plays.
    TBOOL IsCommandValid(AMusicCommand *a_pCommand) ;
    // Holds the queue, or lets it go on.
    void HoldQueue(TBOOL a_bHold) ;
    // Queues a command (on the second list while the queue is held).
    void QueueCommand(AMusicCommand *a_pCommand);
    // Deletes every queued command and the current one.
    void ClearQueue() ;
    // Plays a track, with a fade in of a_fUnk1. When it has ended it starts
    // again after a random pause of up to a_fUnk2.
    void QueuePlay(TINT a_iId, TFLOAT a_fDuration, TFLOAT a_fMaxPause) ;
    void QueuePlay(TINT a_iTrack, TINT a_iSample, TINT a_iStartTime, TFLOAT a_fDuration, TFLOAT a_fMaxPause) ;
    void QueueFadeOut(TFLOAT a_fDuration) ;
    void QueuePause(TBOOL a_bPause, TFLOAT a_fDuration) ;
    // Pauses (or resumes) the music with a fade.
    void QueuePause(TINT a_bPause, TFLOAT a_fDuration, TINT a_iDontLock) ;
    TBOOL CanQueuePause(T2SList<AMusicCommand> &a_rList, TBOOL a_bPause) ;
    TBOOL IsPaused();
    void Stop();
    void Play(TINT a_iTrack);
    TFLOAT GetGroupVolume();
    void SetVolume(TFLOAT a_fVolume);
    TBOOL IsPlaying();
    void SetPaused(TBOOL a_bPause);
    void PlayStreamed(TINT a_iTrack, TINT a_iStartTime, TINT a_iSample);
    // Keeps which track plays (if a_bOnlyTrack, only if it is a_iTrack).
    void SavePosition(TBOOL a_bOnlyTrack, TINT a_iTrack) ;
    // Plays the track that SavePosition kept.
    TBOOL ResumeSaved(TFLOAT a_fValue) ;
    // Whether the track plays or is about to.
    TBOOL IsTrackPlaying(TINT a_iTrack) ;
    void StopAll() ;
    void PauseNow() __asm__("PauseNow__13AMusicManager");
    void SetPausedFlag(TINT a_iPaused);
    // Whether the current command is of this type.
    TBOOL IsCurrentCommand(TINT a_iType) ;

    static AMusicManager *ms_pSingleton;

    TINT m_iVoice;                          // 0x4: the voice, or -1
    TINT m_iTrack;                          // 0x8: the track
    TINT m_iUnused0C;                          // 0xC
    TFLOAT m_fRestartTime;                        // 0x10: time until the track starts again
    TFLOAT m_fMaxPause;                        // 0x14: the longest pause
    TINT m_iState;                          // 0x18: a STATE, 3: paused
    AMusicCommand *m_pCommand;        // 0x1C: the current command
    TINT m_iHold;                           // 0x20: 1 while the queue is held
    T2SList<AMusicCommand> m_oQueue;  // 0x24
    T2SList<AMusicCommand> m_oHeld;   // 0x28: commands queued while held
    AMusicPosition m_oSaved;            // 0x2C
    TINT m_iLoops;                          // 0x44: 1: the track starts again
    TINT m_iPaused;                          // 0x48
    TINT m_iUnused4C;                          // 0x4C
    TINT m_iPauseLocked;                          // 0x50
};

#endif
