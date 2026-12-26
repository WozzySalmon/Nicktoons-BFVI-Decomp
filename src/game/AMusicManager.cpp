// Unit 0x7F011A28-0x7F012FF8: AMusicManager, the music.
#include <new>
#include "game/ARandom.h"
#include "game/ASimpleVOManager.h"
#include "game/PoolBlocks.h"
#include "game/SoundFunctions.h"
#include "game/AMusicManager.h"

AMusicManager *AMusicManager::ms_pSingleton = TNULL;

// The music commands.

// Type 1: fades the music out and stops it.
class AMusicFadeOutCommand : public AMusicCommand {
public:
    AMusicFadeOutCommand(AMusicManager *a_pManager, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_fDuration = a_fDuration;
        m_fTimeLeft = a_fDuration;
    }
    virtual ~AMusicFadeOutCommand() {}
    virtual TINT GetType() { return TYPE_Stop; }
    virtual void Start() {}
    virtual TBOOL Update(TFLOAT a_fDeltaTime)
    {
        if (m_fDuration <= 0.0f) {
            m_pManager->Stop();
            return TTRUE;
        }
        if (m_pManager->IsPlaying() == 0)
            return TTRUE;
        m_fTimeLeft -= a_fDeltaTime;
        if (m_fTimeLeft > 0.0f) {
            m_pManager->SetVolume(m_fTimeLeft / m_fDuration);
            return TFALSE;
        }
        m_pManager->Stop();
        return TTRUE;
    }

    TFLOAT m_fTimeLeft; // 0xC
    TFLOAT m_fDuration; // 0x10
};

// Type 0: starts a track and fades it in over m_fDuration.
class AMusicPlayCommand : public AMusicCommand {
public:
    AMusicPlayCommand(AMusicManager *a_pManager, TINT a_iTrack, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_iTrack = a_iTrack;
        m_fElapsed = 0.0f;
        m_fDuration = a_fDuration;
    }
    virtual ~AMusicPlayCommand() {}
    virtual TINT GetType() { return TYPE_Play; }
    virtual TINT GetTrack() { return m_iTrack; }
    virtual void Start()
    {
        m_pManager->Stop();
        m_pManager->Play(m_iTrack);
        if (m_fDuration <= 0.0f) {
            m_pManager->SetVolume(1.0f);
            return;
        }
        m_pManager->SetVolume(0.0f);
    }
    virtual TBOOL Update(TFLOAT a_fDeltaTime)
    {
        TBOOL bDone = TTRUE;
        if (m_fDuration <= 0.0f)
            return bDone;
        if (m_pManager->IsPlaying() == 0)
            return bDone;
        m_fElapsed += a_fDeltaTime;
        if (m_fElapsed < m_fDuration) {
            m_pManager->SetVolume(m_fElapsed / m_fDuration);
            bDone = TFALSE;
            return bDone;
        }
        m_pManager->SetVolume(1.0f);
        return bDone;
    }

    TINT m_iTrack;      // 0xC
    TFLOAT m_fElapsed;  // 0x10
    TFLOAT m_fDuration; // 0x14
};

// Type 2: fades the music out and pauses it.
class AMusicPauseCommand : public AMusicCommand {
public:
    AMusicPauseCommand(AMusicManager *a_pManager, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_fTimeLeft = a_fDuration;
        m_fDuration = a_fDuration;
    }
    virtual ~AMusicPauseCommand() {}
    virtual TINT GetType() { return TYPE_Pause; }
    virtual void Start() {}
    virtual TBOOL Update(TFLOAT a_fDeltaTime)
    {
        if (m_pManager->IsPlaying() == 0 || m_pManager->IsPaused() == 1)
            return TTRUE;
        if (m_fDuration <= 0.0f) {
            m_pManager->SetPaused(1);
            return TTRUE;
        }
        if (m_pManager->IsPlaying() == 0)
            return TTRUE;
        m_fTimeLeft -= a_fDeltaTime;
        if (m_fTimeLeft > 0.0f) {
            m_pManager->SetVolume(m_fTimeLeft / m_fDuration);
            return TFALSE;
        }
        m_pManager->SetPaused(1);
        return TTRUE;
    }

    TFLOAT m_fTimeLeft; // 0xC
    TFLOAT m_fDuration; // 0x10
};

// Type 3: resumes the music with a fade in.
class AMusicResumeCommand : public AMusicCommand {
public:
    AMusicResumeCommand(AMusicManager *a_pManager, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_fElapsed = 0.0f;
        m_fDuration = a_fDuration;
    }
    virtual ~AMusicResumeCommand() {}
    virtual TINT GetType() { return TYPE_Resume; }
    virtual void Start()
    {
        if (m_pManager->IsPlaying() != 0) {
            m_pManager->SetPaused(0);
            if (m_fDuration <= 0.0f) {
                m_pManager->SetVolume(1.0f);
                return;
            }
            m_pManager->SetVolume(0.0f);
        }
    }
    virtual TBOOL Update(TFLOAT a_fDeltaTime)
    {
        TBOOL bDone = TTRUE;
        if (m_pManager->IsPlaying() == 0)
            return bDone;
        if (m_fDuration <= 0.0f)
            return bDone;
        if (m_pManager->IsPlaying() == 0)
            return bDone;
        m_fElapsed += a_fDeltaTime;
        if (m_fElapsed < m_fDuration) {
            m_pManager->SetVolume(m_fElapsed / m_fDuration);
            bDone = TFALSE;
            return bDone;
        }
        m_pManager->SetVolume(1.0f);
        return bDone;
    }

    TFLOAT m_fElapsed;  // 0xC
    TFLOAT m_fDuration; // 0x10
};

// Type 4: starts a streamed track (a track and two values for the
// sound manager) and fades it in over m_fDuration.
class AMusicStreamCommand : public AMusicCommand {
public:
    AMusicStreamCommand(AMusicManager *a_pManager, TINT a_iTrack, TINT a_iStreamArgument2, TINT a_iStreamArgument1, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_iTrack = a_iTrack;
        m_iSample = a_iStreamArgument2;
        m_fElapsed = 0.0f;
        m_fDuration = a_fDuration;
        m_iStartTime = a_iStreamArgument1;
    }
    virtual ~AMusicStreamCommand() {}
    virtual TINT GetType() { return TYPE_Stream; }
    virtual TINT GetTrack() { return m_iTrack; }
    virtual void Start()
    {
        m_pManager->Stop();
        m_pManager->PlayStreamed(m_iTrack, m_iStartTime, m_iSample);
        if (m_fDuration <= 0.0f) {
            m_pManager->SetVolume(1.0f);
            return;
        }
        m_pManager->SetVolume(0.0f);
    }
    virtual TBOOL Update(TFLOAT a_fDeltaTime)
    {
        TBOOL bDone = TTRUE;
        if (m_fDuration <= 0.0f)
            return bDone;
        if (m_pManager->IsPlaying() == 0)
            return bDone;
        m_fElapsed += a_fDeltaTime;
        if (m_fElapsed < m_fDuration) {
            m_pManager->SetVolume(m_fElapsed / m_fDuration);
            bDone = TFALSE;
            return bDone;
        }
        m_pManager->SetVolume(1.0f);
        return bDone;
    }

    TINT m_iTrack;      // 0xC
    TINT m_iSample;      // 0x10
    TFLOAT m_fElapsed;  // 0x14
    TFLOAT m_fDuration; // 0x18
    TINT m_iStartTime;      // 0x1C
};

AMusicManager::AMusicManager()
    : m_iVoice(-1), m_iTrack(-1), m_iUnused0C(-1), m_fRestartTime(0.0f), m_fMaxPause(0.0f), m_iState(0), m_pCommand(TNULL), m_iHold(0)
{
    m_oSaved.Reset();
    m_iLoops = 1;
    m_iPaused = 0;
    m_iUnused4C = 0;
    m_iPauseLocked = 0;
}

AMusicManager::~AMusicManager()
{
}

// Runs the current command, takes the next one from the queue, and restarts
// the track after a random pause when it has ended.
void AMusicManager::Update(TFLOAT a_fDeltaTime)
{
    if (m_pCommand != TNULL) {
        if (m_pCommand->Update(a_fDeltaTime) != 0) {
            delete m_pCommand;
            m_pCommand = TNULL;
        }
        if (m_pCommand == TNULL)
            goto NextCommand;
    } else {
    NextCommand:
        if (!m_oQueue.IsEmpty()) {
            m_pCommand = static_cast<AMusicCommand *>(m_oQueue.PopFront());
            if (!IsCommandValid(m_pCommand)) {
                delete m_pCommand;
                m_pCommand = TNULL;
            } else {
                m_pCommand->Start();
            }
        }
    }
    switch (m_iState) {
    case STATE_Playing: {
        TINT iPlaying = IsSoundUsed(m_iVoice);
        if (iPlaying == 0 && m_iLoops == 1) {
            TFLOAT fGap = m_fMaxPause;
            if (fGap >= 0.0f) {
                m_fRestartTime = fGap * ARandom::ms_pSingleton->m_oRandom.GetFloat();
                m_iState = STATE_Waiting;
                return;
            }
            m_iState = iPlaying;
            m_iVoice = -1;
            return;
        }
        return;
    }
    case STATE_Waiting:
        m_fRestartTime -= a_fDeltaTime;
        if (m_fRestartTime <= 0.0f)
            QueuePlay(m_iTrack, 1.0f, 30.0f);
        break;
    case STATE_Stopped:
        break;
    }
}

TBOOL AMusicManager::IsCommandValid(AMusicCommand *a_pCommand)
{
    if (a_pCommand) {
        switch (a_pCommand->GetType()) {
        case AMusicCommand::TYPE_Pause:
            if (IsPaused() == TTRUE && !IsCurrentCommand(AMusicCommand::TYPE_Resume))
                return TFALSE;
            break;
        case AMusicCommand::TYPE_Resume:
        case AMusicCommand::TYPE_Unused5:
            if (!IsPaused() && !IsCurrentCommand(AMusicCommand::TYPE_Pause))
                return TFALSE;
            break;
        }
    } else {
        return TFALSE;
    }
    return TTRUE;
}

void AMusicManager::HoldQueue(TBOOL a_bHold)
{
    if (a_bHold) {
        m_iHold = 1;
        return;
    }
    if (m_iHold != 0) {
        m_iHold = a_bHold;
        while (!m_oHeld.IsEmpty()) {
            AMusicCommand *pCommand = static_cast<AMusicCommand *>(m_oHeld.PopFront());
            if (IsCommandValid(pCommand) == TTRUE)
                m_oQueue.PushBack(pCommand);
        }
    }
}

void AMusicManager::QueueCommand(AMusicCommand *a_pCommand)
{
    if (m_iHold != 0)
        m_oHeld.PushBack(a_pCommand);
    else
        m_oQueue.PushBack(a_pCommand);
}

void AMusicManager::ClearQueue()
{
    m_oQueue.DeleteAll();
    m_oHeld.DeleteAll();
    delete m_pCommand;
    m_pCommand = TNULL;
}

void AMusicManager::QueuePlay(TINT a_iId, TFLOAT a_fDuration, TFLOAT a_fMaxPause)
{
    m_fMaxPause = a_fMaxPause;
    m_iTrack = a_iId;
    QueueCommand(new (g_apPoolBlocks[0]) AMusicPlayCommand(this, a_iId, a_fDuration));
}

void AMusicManager::QueuePlay(TINT a_iTrack, TINT a_iSample, TINT a_iStartTime, TFLOAT a_fDuration, TFLOAT a_fMaxPause)
{
    m_fMaxPause = a_fMaxPause;
    m_iTrack = a_iTrack;
    if (a_iStartTime == 0)
        QueueCommand(new (g_apPoolBlocks[0]) AMusicPlayCommand(this, a_iTrack, a_fDuration));
    else
        QueueCommand(new (g_apPoolBlocks[0]) AMusicStreamCommand(this, a_iTrack, a_iSample, a_iStartTime, a_fDuration));
}

void AMusicManager::QueueFadeOut(TFLOAT a_fDuration)
{
    QueueCommand(new (g_apPoolBlocks[0]) AMusicFadeOutCommand(this, a_fDuration));
}

void AMusicManager::QueuePause(TBOOL a_bPause, TFLOAT a_fDuration)
{
    if (a_bPause || m_iPauseLocked != 1)
        QueuePause(a_bPause, a_fDuration, 1);
}

void AMusicManager::QueuePause(TINT a_bPause, TFLOAT a_fDuration, TINT a_iDontLock)
{
    if (m_iHold == 1) {
        if (!CanQueuePause(m_oHeld, a_bPause))
            return;
    } else {
        if (!CanQueuePause(m_oQueue, a_bPause))
            return;
    }
    if (a_bPause == TTRUE && IsCurrentCommand(AMusicCommand::TYPE_Pause) == TTRUE)
        return;
    if (a_bPause == TFALSE && IsCurrentCommand(AMusicCommand::TYPE_Resume) == TTRUE)
        return;
    if (a_iDontLock == 0)
        m_iPauseLocked = a_bPause;
    else
        m_iPauseLocked = 0;
    if (a_bPause)
        QueueCommand(new (g_apPoolBlocks[0]) AMusicPauseCommand(this, a_fDuration));
    else
        QueueCommand(new (g_apPoolBlocks[0]) AMusicResumeCommand(this, a_fDuration));
}

// Whether the list's first command allows another one that pauses (or
// resumes). A waiting one that does the opposite is deleted: the two cancel
// each other out.
TBOOL AMusicManager::CanQueuePause(T2SList<AMusicCommand> &a_rList, TBOOL a_bPause)
{
    T2SList<AMusicCommand>::Iterator it(a_rList.Begin());
    T2SList<AMusicCommand>::Iterator itEnd(a_rList.End());
    if (it != itEnd) {
        if (a_bPause == TTRUE) {
            if (it->GetType() == AMusicCommand::TYPE_Resume) {
                delete static_cast<AMusicCommand *>(a_rList.PopFront());
                return TFALSE;
            }
            if (it->GetType() == AMusicCommand::TYPE_Pause)
                return TFALSE;
        } else {
            if (it->GetType() == AMusicCommand::TYPE_Pause) {
                delete static_cast<AMusicCommand *>(a_rList.PopFront());
                return TFALSE;
            }
            if (it->GetType() == AMusicCommand::TYPE_Resume)
                return TFALSE;
        }
    }
    return TTRUE;
}

TBOOL AMusicManager::IsPaused()
{
    if (m_iVoice != -1)
        return m_iState == STATE_Paused && IsSoundPaused(m_iVoice);
    return m_iState == STATE_Paused;
}

void AMusicManager::Stop()
{
    if (m_iVoice != -1) {
        StopSound(m_iVoice, 0.0f);
        m_iVoice = -1;
        m_iState = STATE_Stopped;
        m_iTrack = -1;
    }
}

void AMusicManager::Play(TINT a_iTrack)
{
    m_iTrack = a_iTrack;
    m_iVoice = PlayMusic(a_iTrack);
    if (m_iVoice != -1)
        m_iState = STATE_Playing;
    else
        m_iState = STATE_Stopped;
}

TFLOAT AMusicManager::GetGroupVolume()
{
    return GetSoundCategoryVolume(2);
}

void AMusicManager::SetVolume(TFLOAT a_fVolume)
{
    if (IsPlaying())
        SetSoundVolume(m_iVoice, a_fVolume * GetGroupVolume(), 0.0f);
}

TBOOL AMusicManager::IsPlaying()
{
    return m_iVoice != -1;
}

void AMusicManager::SetPaused(TBOOL a_bPause)
{
    if (IsPlaying()) {
        PauseSound(m_iVoice, a_bPause);
        if (a_bPause) {
            if (m_iPaused == 1) {
                FSOUND_Update();
                m_iPaused = 0;
                ASimpleVOManager::ms_pSingleton->m_iPaused = 0;
            }
            m_iState = STATE_Paused;
        } else {
            m_iState = STATE_Playing;
        }
    }
}

void AMusicManager::PlayStreamed(TINT a_iTrack, TINT a_iStartTime, TINT a_iSample)
{
    m_iTrack = a_iTrack;
    m_iVoice = PlayMusicFrom(a_iTrack, a_iStartTime, a_iSample);
    if (m_iVoice != -1)
        m_iState = STATE_Playing;
    else
        m_iState = STATE_Stopped;
}

void AMusicManager::SavePosition(TBOOL a_bOnlyTrack, TINT a_iTrack)
{
    if (m_iState == STATE_Playing || m_iState == STATE_Waiting) {
        if (a_bOnlyTrack == TTRUE && a_iTrack != m_iTrack)
            return;
        m_oSaved.m_iTrack = m_iTrack;
        m_oSaved.m_iSample = GetStreamSoundSample(m_iVoice);
        m_oSaved.m_iVoice = m_iVoice;
        m_oSaved.m_iTime = GetStreamSoundTime(m_iVoice);
        if (m_oSaved.m_iTime >= 0) {
            m_oSaved.m_iLastTime = m_oSaved.m_iTime;
            m_oSaved.m_iFromStart = 0;
        }
    }
}

TBOOL AMusicManager::ResumeSaved(TFLOAT a_fDuration)
{
    m_iTrack = m_oSaved.m_iTrack;
    if (m_oSaved.m_iTrack == -1 || m_oSaved.m_iSample == -2)
        return TFALSE;
    TINT iPosition = m_oSaved.m_iTime;
    if (iPosition == -1) {
        iPosition = m_oSaved.m_iLastTime;
        if (iPosition == -1)
            return TFALSE;
    }
    if (m_oSaved.m_iFromStart == 1)
        iPosition = 0;
    QueuePlay(m_oSaved.m_iTrack, m_oSaved.m_iSample, iPosition, a_fDuration, 30.0f);
    return TTRUE;
}

TBOOL AMusicManager::IsTrackPlaying(TINT a_iTrack)
{
    TBOOL bPlaying = TFALSE;
    if (m_iVoice != -1)
        bPlaying = m_iTrack == a_iTrack;
    T2SList<AMusicCommand>::Iterator it(m_oQueue.Begin());
    T2SList<AMusicCommand>::Iterator itEnd(m_oQueue.End());
    while (it != itEnd) {
        if (it->GetType() == AMusicCommand::TYPE_Play && it->GetTrack() == a_iTrack)
            bPlaying = TTRUE;
        it++;
    }
    return bPlaying;
}

void AMusicManager::StopAll()
{
    ClearQueue();
    Stop();
    ResetSound();
    FSOUND_Update();
}

void AMusicManager::PauseNow()
{
    ClearQueue();
    SetPaused(TTRUE);
    FSOUND_Update();
}

void AMusicManager::SetPausedFlag(TINT a_iPaused)
{
    m_iPaused = a_iPaused;
    if (ASimpleVOManager::IsSingletonCreated() == TTRUE)
        ASimpleVOManager::ms_pSingleton->m_iPaused = a_iPaused;
}

TBOOL AMusicManager::IsCurrentCommand(TINT a_iType)
{
    TBOOL bIs = TFALSE;
    if (m_pCommand)
        bIs = a_iType == m_pCommand->GetType();
    return bIs;
}

// A stand-in for a function the original linker removed: it ran a command's
// destructor directly, which puts the commands' base vtable and destructor
// where the original has them.
static void UnkStripped(AMusicCommand *a_pCommand) TSTRIPPED;
static void UnkStripped(AMusicCommand *a_pCommand)
{
    a_pCommand->AMusicCommand::~AMusicCommand();
}
