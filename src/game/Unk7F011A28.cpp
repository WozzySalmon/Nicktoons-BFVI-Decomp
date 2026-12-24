// Unit 0x7F011A28-0x7F012FF8: TUnk801350BC, the music (TUnk80195710 in
// Nicktoons Unite!).
#include <new>
#include "game/ARandom.h"
#include "game/ASimpleVOManager.h"
#include "game/PoolBlocks.h"
#include "game/SoundFunctions.h"
#include "game/TUnk801350BC.h"

// The music commands.

// Type 1: fades the music out and stops it.
class TUnk801350BCFadeOut : public TUnk801350BCCommand {
public:
    TUnk801350BCFadeOut(TUnk801350BC *a_pManager, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_fDuration = a_fDuration;
        m_fTimeLeft = a_fDuration;
    }
    virtual ~TUnk801350BCFadeOut() {}
    virtual TINT GetType() { return 1; }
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
class TUnk801350BCPlay : public TUnk801350BCCommand {
public:
    TUnk801350BCPlay(TUnk801350BC *a_pManager, TINT a_iTrack, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_iTrack = a_iTrack;
        m_fElapsed = 0.0f;
        m_fDuration = a_fDuration;
    }
    virtual ~TUnk801350BCPlay() {}
    virtual TINT GetType() { return 0; }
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
class TUnk801350BCPause : public TUnk801350BCCommand {
public:
    TUnk801350BCPause(TUnk801350BC *a_pManager, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_fTimeLeft = a_fDuration;
        m_fDuration = a_fDuration;
    }
    virtual ~TUnk801350BCPause() {}
    virtual TINT GetType() { return 2; }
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
class TUnk801350BCResume : public TUnk801350BCCommand {
public:
    TUnk801350BCResume(TUnk801350BC *a_pManager, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_fElapsed = 0.0f;
        m_fDuration = a_fDuration;
    }
    virtual ~TUnk801350BCResume() {}
    virtual TINT GetType() { return 3; }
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
class TUnk801350BCStream : public TUnk801350BCCommand {
public:
    TUnk801350BCStream(TUnk801350BC *a_pManager, TINT a_iTrack, TINT a_iUnk10, TINT a_iUnk1C, TFLOAT a_fDuration)
    {
        m_pManager = a_pManager;
        m_iTrack = a_iTrack;
        m_iUnk10 = a_iUnk10;
        m_fElapsed = 0.0f;
        m_fDuration = a_fDuration;
        m_iUnk1C = a_iUnk1C;
    }
    virtual ~TUnk801350BCStream() {}
    virtual TINT GetType() { return 4; }
    virtual TINT GetTrack() { return m_iTrack; }
    virtual void Start()
    {
        m_pManager->Stop();
        m_pManager->PlayStreamed(m_iTrack, m_iUnk1C, m_iUnk10);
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
    TINT m_iUnk10;      // 0x10
    TFLOAT m_fElapsed;  // 0x14
    TFLOAT m_fDuration; // 0x18
    TINT m_iUnk1C;      // 0x1C
};

TUnk801350BC::TUnk801350BC()
    : m_iUnk04(-1), m_iUnk08(-1), m_iUnk0C(-1), m_fUnk10(0.0f), m_fUnk14(0.0f), m_iState(0), m_pCommand(TNULL), m_iHold(0)
{
    m_oSaved.Reset();
    m_iUnk44 = 1;
    m_iUnk48 = 0;
    m_iUnk4C = 0;
    m_iUnk50 = 0;
}

TUnk801350BC::~TUnk801350BC()
{
}

// Runs the current command, takes the next one from the queue, and restarts
// the track after a random pause when it has ended.
void TUnk801350BC::Update(TFLOAT a_fDeltaTime)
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
            m_pCommand = static_cast<TUnk801350BCCommand *>(m_oQueue.PopFront());
            if (!IsCommandValid(m_pCommand)) {
                delete m_pCommand;
                m_pCommand = TNULL;
            } else {
                m_pCommand->Start();
            }
        }
    }
    switch (m_iState) {
    case 1: {
        TINT iPlaying = IsSoundUsed(m_iUnk04);
        if (iPlaying == 0 && m_iUnk44 == 1) {
            TFLOAT fGap = m_fUnk14;
            if (fGap >= 0.0f) {
                m_fUnk10 = fGap * ARandom::ms_pSingleton->m_oRandom.GetFloat();
                m_iState = 2;
                return;
            }
            m_iState = iPlaying;
            m_iUnk04 = -1;
            return;
        }
        return;
    }
    case 2:
        m_fUnk10 -= a_fDeltaTime;
        if (m_fUnk10 <= 0.0f)
            QueuePlay(m_iUnk08, 1.0f, 30.0f);
        break;
    case 0:
        break;
    }
}

TBOOL TUnk801350BC::IsCommandValid(TUnk801350BCCommand *a_pCommand)
{
    if (a_pCommand) {
        switch (a_pCommand->GetType()) {
        case 2:
            if (IsPaused() == TTRUE && !IsCurrentCommand(3))
                return TFALSE;
            break;
        case 3:
        case 5:
            if (!IsPaused() && !IsCurrentCommand(2))
                return TFALSE;
            break;
        }
    } else {
        return TFALSE;
    }
    return TTRUE;
}

void TUnk801350BC::HoldQueue(TBOOL a_bHold)
{
    if (a_bHold) {
        m_iHold = 1;
        return;
    }
    if (m_iHold != 0) {
        m_iHold = a_bHold;
        while (!m_oHeld.IsEmpty()) {
            TUnk801350BCCommand *pCommand = static_cast<TUnk801350BCCommand *>(m_oHeld.PopFront());
            if (IsCommandValid(pCommand) == TTRUE)
                m_oQueue.PushBack(pCommand);
        }
    }
}

void TUnk801350BC::QueueCommand(TUnk801350BCCommand *a_pCommand)
{
    if (m_iHold != 0)
        m_oHeld.PushBack(a_pCommand);
    else
        m_oQueue.PushBack(a_pCommand);
}

void TUnk801350BC::ClearQueue()
{
    m_oQueue.DeleteAll();
    m_oHeld.DeleteAll();
    delete m_pCommand;
    m_pCommand = TNULL;
}

void TUnk801350BC::QueuePlay(TINT a_iId, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    m_fUnk14 = a_fUnk2;
    m_iUnk08 = a_iId;
    QueueCommand(new (g_apPoolBlocks[0]) TUnk801350BCPlay(this, a_iId, a_fUnk1));
}

void TUnk801350BC::QueuePlay(TINT a_iTrack, TINT a_iUnk10, TINT a_iUnk1C, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    m_fUnk14 = a_fUnk2;
    m_iUnk08 = a_iTrack;
    if (a_iUnk1C == 0)
        QueueCommand(new (g_apPoolBlocks[0]) TUnk801350BCPlay(this, a_iTrack, a_fUnk1));
    else
        QueueCommand(new (g_apPoolBlocks[0]) TUnk801350BCStream(this, a_iTrack, a_iUnk10, a_iUnk1C, a_fUnk1));
}

void TUnk801350BC::QueueFadeOut(TFLOAT a_fDuration)
{
    QueueCommand(new (g_apPoolBlocks[0]) TUnk801350BCFadeOut(this, a_fDuration));
}

void TUnk801350BC::QueuePause(TBOOL a_bPause, TFLOAT a_fDuration)
{
    if (a_bPause || m_iUnk50 != 1)
        QueuePause(a_bPause, a_fDuration, 1);
}

void TUnk801350BC::QueuePause(TINT a_bPause, TFLOAT a_fDuration, TINT a_iArg3)
{
    if (m_iHold == 1) {
        if (!CanQueuePause(m_oHeld, a_bPause))
            return;
    } else {
        if (!CanQueuePause(m_oQueue, a_bPause))
            return;
    }
    if (a_bPause == TTRUE && IsCurrentCommand(2) == TTRUE)
        return;
    if (a_bPause == TFALSE && IsCurrentCommand(3) == TTRUE)
        return;
    if (a_iArg3 == 0)
        m_iUnk50 = a_bPause;
    else
        m_iUnk50 = 0;
    if (a_bPause)
        QueueCommand(new (g_apPoolBlocks[0]) TUnk801350BCPause(this, a_fDuration));
    else
        QueueCommand(new (g_apPoolBlocks[0]) TUnk801350BCResume(this, a_fDuration));
}

// Whether the list's first command allows another one that pauses (or
// resumes). A waiting one that does the opposite is deleted: the two cancel
// each other out.
TBOOL TUnk801350BC::CanQueuePause(T2SList<TUnk801350BCCommand> &a_rList, TBOOL a_bPause)
{
    T2SList<TUnk801350BCCommand>::Iterator it(a_rList.Begin());
    T2SList<TUnk801350BCCommand>::Iterator itEnd(a_rList.End());
    if (it != itEnd) {
        if (a_bPause == TTRUE) {
            if (it->GetType() == 3) {
                delete static_cast<TUnk801350BCCommand *>(a_rList.PopFront());
                return TFALSE;
            }
            if (it->GetType() == 2)
                return TFALSE;
        } else {
            if (it->GetType() == 2) {
                delete static_cast<TUnk801350BCCommand *>(a_rList.PopFront());
                return TFALSE;
            }
            if (it->GetType() == 3)
                return TFALSE;
        }
    }
    return TTRUE;
}

TBOOL TUnk801350BC::IsPaused()
{
    if (m_iUnk04 != -1)
        return m_iState == 3 && IsSoundPaused(m_iUnk04);
    return m_iState == 3;
}

void TUnk801350BC::Stop()
{
    if (m_iUnk04 != -1) {
        StopSound(m_iUnk04, 0.0f);
        m_iUnk04 = -1;
        m_iState = 0;
        m_iUnk08 = -1;
    }
}

void TUnk801350BC::Play(TINT a_iTrack)
{
    m_iUnk08 = a_iTrack;
    m_iUnk04 = PlayMusic(a_iTrack);
    if (m_iUnk04 != -1)
        m_iState = 1;
    else
        m_iState = 0;
}

TFLOAT TUnk801350BC::GetGroupVolume()
{
    return GetSoundCategoryVolume(2);
}

void TUnk801350BC::SetVolume(TFLOAT a_fVolume)
{
    if (IsPlaying())
        SetSoundVolume(m_iUnk04, a_fVolume * GetGroupVolume(), 0.0f);
}

TBOOL TUnk801350BC::IsPlaying()
{
    return m_iUnk04 != -1;
}

void TUnk801350BC::SetPaused(TBOOL a_bPause)
{
    if (IsPlaying()) {
        PauseSound(m_iUnk04, a_bPause);
        if (a_bPause) {
            if (m_iUnk48 == 1) {
                fn_7F1ADDA8();
                m_iUnk48 = 0;
                ASimpleVOManager::ms_pSingleton->m_iUnk1C = 0;
            }
            m_iState = 3;
        } else {
            m_iState = 1;
        }
    }
}

void TUnk801350BC::PlayStreamed(TINT a_iTrack, TINT a_iUnk1, TINT a_iUnk2)
{
    m_iUnk08 = a_iTrack;
    m_iUnk04 = PlayMusicFrom(a_iTrack, a_iUnk1, a_iUnk2);
    if (m_iUnk04 != -1)
        m_iState = 1;
    else
        m_iState = 0;
}

void TUnk801350BC::SavePosition(TBOOL a_bOnlyTrack, TINT a_iTrack)
{
    if (m_iState == 1 || m_iState == 2) {
        if (a_bOnlyTrack == TTRUE && a_iTrack != m_iUnk08)
            return;
        m_oSaved.m_iTrack = m_iUnk08;
        m_oSaved.m_iUnk8 = GetStreamSoundSample(m_iUnk04);
        m_oSaved.m_iVoice = m_iUnk04;
        m_oSaved.m_iUnkC = GetStreamSoundTime(m_iUnk04);
        if (m_oSaved.m_iUnkC >= 0) {
            m_oSaved.m_iUnk10 = m_oSaved.m_iUnkC;
            m_oSaved.m_iUnk14 = 0;
        }
    }
}

TBOOL TUnk801350BC::ResumeSaved(TFLOAT a_fDuration)
{
    m_iUnk08 = m_oSaved.m_iTrack;
    if (m_oSaved.m_iTrack == -1 || m_oSaved.m_iUnk8 == -2)
        return TFALSE;
    TINT iPosition = m_oSaved.m_iUnkC;
    if (iPosition == -1) {
        iPosition = m_oSaved.m_iUnk10;
        if (iPosition == -1)
            return TFALSE;
    }
    if (m_oSaved.m_iUnk14 == 1)
        iPosition = 0;
    QueuePlay(m_oSaved.m_iTrack, m_oSaved.m_iUnk8, iPosition, a_fDuration, 30.0f);
    return TTRUE;
}

TBOOL TUnk801350BC::IsTrackPlaying(TINT a_iTrack)
{
    TBOOL bPlaying = TFALSE;
    if (m_iUnk04 != -1)
        bPlaying = m_iUnk08 == a_iTrack;
    T2SList<TUnk801350BCCommand>::Iterator it(m_oQueue.Begin());
    T2SList<TUnk801350BCCommand>::Iterator itEnd(m_oQueue.End());
    while (it != itEnd) {
        if (it->GetType() == 0 && it->GetTrack() == a_iTrack)
            bPlaying = TTRUE;
        it++;
    }
    return bPlaying;
}

void TUnk801350BC::StopAll()
{
    ClearQueue();
    Stop();
    ResetSound();
    fn_7F1ADDA8();
}

void TUnk801350BC::PauseNow()
{
    ClearQueue();
    SetPaused(TTRUE);
    fn_7F1ADDA8();
}

void TUnk801350BC::Unk7F012938(TINT a_iUnk)
{
    m_iUnk48 = a_iUnk;
    if (ASimpleVOManager::IsSingletonCreated() == TTRUE)
        ASimpleVOManager::ms_pSingleton->m_iUnk1C = a_iUnk;
}

TBOOL TUnk801350BC::IsCurrentCommand(TINT a_iType)
{
    TBOOL bIs = TFALSE;
    if (m_pCommand)
        bIs = a_iType == m_pCommand->GetType();
    return bIs;
}

// A stand-in for a function the original linker removed: it ran a command's
// destructor directly, which puts the commands' base vtable and destructor
// where the original has them.
static void UnkStripped(TUnk801350BCCommand *a_pCommand) TSTRIPPED;
static void UnkStripped(TUnk801350BCCommand *a_pCommand)
{
    a_pCommand->TUnk801350BCCommand::~TUnk801350BCCommand();
}
