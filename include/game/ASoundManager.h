#ifndef GAME_ASOUNDMANAGER_H
#define GAME_ASOUNDMANAGER_H

#include "game/ASoundReverb.h"
#include "toshi/T2Array.h"
#include "toshi/T2DList.h"
#include "toshi/T2SortedList.h"
#include "toshi/T2ObjectPool.h"
#include "toshi/T2Vector.h"
#include "toshi/TEvent.h"
#include "toshi/THashTable.h"
#include "toshi/THPTimer.h"
#include "toshi/TSingleton.h"
#include "toshi/TTRB.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"

class ASoundBank;
class TFileSystem;

// The sound manager, as in Nicktoons Unite!, but the sounds are described in
// loaded files (data/sound/Sound.trb and Banks.trb) instead of a text file, and
// a sample is known by its number in its sound.

// Up to twelve numbers.
typedef T2Vector<TINT, 12> TSoundIntArray;

// Four words the play functions pass by value: the first is unused, the other
// three go to the voice.
struct TSoundExtra {
    TSoundExtra() : m_iUnused0(0), m_iStartTime(-1), m_iSample(-2), m_iChannel(-1) {}

    // The music plays set the words through these (direct stores give the
    // original's copy a different order).
    void SetChannel(TINT a_iChannel) { m_iChannel = a_iChannel; }
    void SetStartTime(TINT a_iStartTime) { m_iStartTime = a_iStartTime; }
    void SetSample(TINT a_iSample) { m_iSample = a_iSample; }

    TINT m_iUnused0;
    TINT m_iStartTime;
    TINT m_iSample;
    TINT m_iChannel;
};

// A sound of a bank in Banks.trb (0x10 bytes).
struct ASoundBankSoundDef {
    const TCHAR *m_szName; // 0x0
    TINT m_iUnused4;          // 0x4
    TINT m_iFrequency;     // 0x8
    TFLOAT m_fLength;      // 0xC
};

// A bank in Banks.trb (0x24 bytes).
struct ASoundBankDef {
    const TCHAR *m_szName;        // 0x0
    TINT m_iUnused4;                 // 0x4
    const TCHAR *m_szLibrary;     // 0x8
    const TCHAR *m_szType;        // 0xC
    const TCHAR *m_szPath;        // 0x10
    const TCHAR *m_szExtension;   // 0x14
    TINT m_iStream;               // 0x18
    TINT m_iNumSounds;            // 0x1C
    ASoundBankSoundDef *m_pSounds; // 0x20
};

struct ASoundBankDefs {
    TINT m_iCount;          // 0x0
    ASoundBankDef *m_pBanks; // 0x4
};

// A sound in Sound.trb (0x58 bytes). Its samples are split over tracks: the
// first track has the first samples and so on.
struct ASoundDef {
    // m_pTrackModes; GetNextSample treats each three alike
    enum {
        TRACKMODE_InTurn1 = 1,
        TRACKMODE_InTurn2,
        TRACKMODE_InTurn3,
        TRACKMODE_Random1,
        TRACKMODE_Random2,
        TRACKMODE_Random3
    };

    // Which of the samples a_iStart..a_iEnd - 1 (track a_iTrack) to play next:
    // in turn or at random, by the track's mode; a_rPlayed remembers them.
    TINT GetNextSample(TINT a_iTrack, TUINT a_uiFlags, TSoundIntArray &a_rPlayed, TINT a_iStart, TINT a_iEnd);
    // The index of the sample with the same name as sound a_iSound of the first
    // sample's bank, or -1.
    TINT FindSample(TINT a_iSound);
    // Picks one of the samples at random, each as likely as its weight.
    TINT GetRandomSampleWeighted(TINT a_iTrack, TINT a_iStart, TINT a_iEnd);

    const TCHAR *m_szName;  // 0x0
    TINT m_iUnused04;          // 0x4
    TINT m_iUnused08;          // 0x8
    TINT m_iGroup;          // 0xC
    TUINT32 m_uiFlags;      // 0x10 (4: positional, 8: one sample, 0x10: streamed, 0x20: plays, 0x80: weights)
    TFLOAT m_fMinDistance;  // 0x14
    TINT m_iPriority;       // 0x18
    TINT m_iNumSamples;     // 0x1C
    TINT *m_pBanks;         // 0x20: each sample's bank
    TINT *m_pSamples;       // 0x24: and its number there
    TFLOAT *m_pVolumes;     // 0x28
    TFLOAT *m_pVolumeRanges; // 0x2C: two for each sample
    TFLOAT *m_pPitches;     // 0x30
    TFLOAT *m_pPitchRanges; // 0x34: two for each sample
    TINT m_iNumTracks;      // 0x38
    TINT *m_pTrackModes;    // 0x3C (1-3: in turn, 4-6: at random)
    TFLOAT *m_pStarts;      // 0x40: delay of each sample
    TFLOAT *m_pVarDelays;   // 0x44: up to this much more
    TINT *m_pTrackCounts;   // 0x48: each track's number of samples
    TFLOAT *m_pWeights;     // 0x4C
    TINT *m_pTrackFlags;    // 0x50 (1: its samples loop)
    TINT *m_pTrackLoops;    // 0x54 (-1: for ever)
};

struct ASoundDefs {
    TINT m_iCount;       // 0x0
    ASoundDef *m_pSounds; // 0x4
};

// The banks a level loads, in LevelFSBData.trb (0x10 bytes).
struct ASoundLevelDef {
    TINT m_iUnused0;              // 0x0
    TINT m_iNumBanks;          // 0x4
    const TCHAR **m_pBankNames; // 0x8
    TINT *m_pBankTypes;        // 0xC (1: the speech)
};

struct ASoundLevelDefs {
    TINT m_iCount;             // 0x0
    ASoundLevelDef *m_pLevels; // 0x4
};

// The three sound data files (0x3FC bytes). Code in game/ASoundData.cpp.
class ASoundData {
public:
    // GetCategory
    enum {
        CATEGORY_Sound,
        CATEGORY_Music = 2,
        CATEGORY_Sound3,
        CATEGORY_Speech
    };

    ASoundData();
    virtual ~ASoundData();

    void Unk7F014CA8();
    // Loads the files and creates the banks.
    TBOOL Load();
    TBOOL LoadLevels();
    TBOOL IsLooping(TINT a_iSound);
    TBOOL IsPositional(TINT a_iSound);
    TINT GetCategory(TINT a_iSound);
    const TCHAR *GetName(TINT a_iSound);
    // The length of the sound's first sample (0 for -1).
    TFLOAT GetLength(TINT a_iSound);
    // Scales the frequencies of a bank that loaded by its sounds' pitches.
    void ScaleFrequencies(ASoundBank *a_pBank);
    void CreateBanks();
    TINT GetFirstSample(TINT a_iSound);
    // Whether the banks of all of the sound's samples are loaded.
    TBOOL IsLoaded(TINT a_iSound);
    // The number of the sound with this name, or -1.
    TINT FindSound(const TCHAR *a_szName);
    void MakeStringToIDHashTable();
    static TBOOL CompareNames(void *a_pName1, void *a_pName2, TINT a_iSize);

    const ASoundBankDef &GetBank(TINT a_iBank) const TSTRIPPED;
    const ASoundDef &GetSound(TINT a_iSound) const TSTRIPPED;
    TINT GetSoundIndex(const ASoundDef *a_pSound) const TSTRIPPED;

    TTRB m_oSoundFile;          // 0x0
    TTRB m_oBanksFile;          // 0x140
    TTRB m_oLevelsFile;         // 0x280
    ASoundDefs *m_pSounds;      // 0x3C0
    ASoundBankDefs *m_pBanks;   // 0x3C4
    ASoundLevelDefs *m_pLevels; // 0x3C8
    THashTable m_oNames;        // 0x3CC
};

inline const ASoundBankDef &ASoundData::GetBank(TINT a_iBank) const
{
    return m_pBanks->m_pBanks[a_iBank];
}

inline const ASoundDef &ASoundData::GetSound(TINT a_iSound) const
{
    return m_pSounds->m_pSounds[a_iSound];
}

inline TINT ASoundData::GetSoundIndex(const ASoundDef *a_pSound) const
{
    return a_pSound - m_pSounds->m_pSounds;
}

struct ASoundVoice;

// A group of sounds, with its volume (0x1C bytes).
struct ASoundGroup {
    ASoundGroup() : m_iPauses(1), m_iUnused4(1), m_iUnused8(0), m_fVolume(1.0f) {}

    TINT m_iPauses;                   // 0x0: 1 if it pauses
    TINT m_iUnused4;                   // 0x4
    TINT m_iUnused8;                   // 0x8
    TFLOAT m_fVolume;               // 0xC
    TFLOAT m_fOldVolume;                // 0x10
    T2DList<ASoundVoice> m_oVoices; // 0x14, its playing voices
};

// A function a voice calls when its sound starts or ends (0x10 bytes).
struct ASoundCallback : public T2DList<ASoundCallback>::Node {
    ASoundCallback() : m_pfnCallback(TNULL), m_pData(TNULL) {}

    void (*m_pfnCallback)(void *, TINT, void *); // 0x8
    void *m_pData;                               // 0xC
};

// One sample a voice plays (0x1C bytes).
struct ASoundVoicePart : public T2DList<ASoundVoicePart>::Node {
    ASoundVoicePart()
        : m_iChannel(-1), m_iFlags(0), m_fVolume(1.0f), m_iFrequency(44100)
    {
        m_iSample = -1;
    }

    TINT GetSample() const { return m_iSample; }

    TINT m_iChannel;   // 0x8: its FMOD channel (-1: none)
    TINT m_iSample;    // 0xC
    TINT m_iFlags;     // 0x10
    TFLOAT m_fVolume;  // 0x14: kept until the channel starts
    TINT m_iFrequency; // 0x18: the same
};

// A streamed voice part waiting for its stream to start (0x14 bytes).
struct ASoundStream : public T2DList<ASoundStream>::Node {
    ASoundStream() : m_pPart(TNULL), m_pVoice(TNULL), m_iUnused10(-1) {}

    ASoundVoicePart *m_pPart; // 0x8
    ASoundVoice *m_pVoice;    // 0xC
    TINT m_iUnused10;            // 0x10
};

// A timed change to a voice (0x30 bytes): m_iType is one of
// ASoundManager::COMMAND_*.
struct ASoundCommand : public T2DList<ASoundCommand>::Node {
    ASoundCommand();
    ~ASoundCommand();

    TINT m_iType;             // 0x8
    TFLOAT m_fEndTime;        // 0xC
    TINT m_iFlags;            // 0x10
    ASoundVoice *m_pVoice;    // 0x14
    TINT m_iSample;           // 0x18
    ASoundVoicePart *m_pPart; // 0x1C
    TVector3 m_vValue;        // 0x20: the new volume or pitch (x), or position
    TINT m_iTrack;            // 0x2C: the track
};

template <> ASoundCommand *T2DList<ASoundCommand>::Front() const;
template <> TUINT T2DList<ASoundCommand>::Size() const;
template <> TBOOL T2DList<ASoundCommand>::IsEmpty() const;
template <> T2DList<ASoundCommand>::Iterator T2DList<ASoundCommand>::Begin() const;

// Orders a voice's commands by time.
struct ASoundCommandSortResults {
    TINT operator()(const ASoundCommand &a_rcA, const ASoundCommand &a_rcB) const
    {
        TFLOAT fA = a_rcA.m_fEndTime;
        TFLOAT fB = a_rcB.m_fEndTime;
        if (fA > fB)
            return 1;
        if (fA < fB)
            return -1;
        return 0;
    }
};

typedef T2SortedList<ASoundCommand, T2DList<ASoundCommand>, ASoundCommandSortResults> ASoundCommandList;

// A voice's timed commands (0xC bytes); the node links the voice into the
// manager's list of voices with commands.
struct ASoundVoiceBuffer : public T2DList<ASoundVoiceBuffer>::Node {
    ASoundVoiceBuffer() { m_pCommands = new ASoundCommandList(); }
    ~ASoundVoiceBuffer()
    {
        if (m_pCommands)
            delete m_pCommands;
    }

    ASoundCommandList *m_pCommands; // 0x8
};

// Orders the voices with commands by their first command's time, a voice with
// commands before one without.
struct ASoundVoiceBufferSortResults {
    TINT operator()(const ASoundVoiceBuffer &a_rcA, const ASoundVoiceBuffer &a_rcB) const
    {
        if ((TINT)a_rcA.m_pCommands->Size() > 0) {
            if ((TINT)a_rcB.m_pCommands->Size() > 0) {
                ASoundCommand *pA = a_rcA.m_pCommands->Begin();
                ASoundCommand *pB = a_rcB.m_pCommands->Begin();
                if (pA->m_fEndTime > pB->m_fEndTime)
                    return 1;
                if (pA->m_fEndTime < pB->m_fEndTime)
                    return -1;
                return 0;
            }
            return 1;
        }
        if ((TINT)a_rcB.m_pCommands->Size() > 0)
            return -1;
        return 0;
    }
};

typedef T2SortedList<ASoundVoiceBuffer, T2DList<ASoundVoiceBuffer>, ASoundVoiceBufferSortResults> ASoundVoiceBufferList;

// A playing voice (0xF0 bytes).
struct ASoundVoice : public T2DList<ASoundVoice>::Node {
    ASoundVoice();
    ~ASoundVoice();
    // Stops the voice: calls its end callbacks, releases its samples and gives
    // its commands, callbacks and parts back to the manager's pools.
    void Reset();

    // 0x0: the node in its group's list of voices
    TINT m_iUsed;                      // 0x8, 1 while the voice is in use
    TINT m_iFadingIn;                      // 0xC
    TINT m_iFadingOut;                     // 0x10
    TFLOAT m_fStartTime;                   // 0x14, the start time
    ASoundDef *m_pSound;               // 0x18
    TFLOAT m_fPauseTime;                   // 0x1C, when it was paused
    TINT m_iStreamTime;                     // 0x20: a stream's position, kept while paused
    TVector4 m_vPosition;              // 0x30
    TFLOAT m_fVolume;                  // 0x40
    TFLOAT m_fPitch;                   // 0x44
    TINT m_iNumSamples;                     // 0x48
    T2DList<ASoundVoicePart> m_oParts; // 0x4C, the samples it plays
    ASoundVoiceBuffer m_oCommands;        // 0x54
    T2DList<ASoundCallback> m_aCallbacks[2]; // 0x60: at the start and at the end
    TSoundIntArray m_oLoops;           // 0x70: each track's loops left
    TINT m_iStartTime;                     // 0xA4
    TINT m_iStartSample;                     // 0xA8
    TINT m_iReservedChannel;                     // 0xAC: its reserved channel
    TSoundIntArray m_oPlayed;          // 0xB0: the samples its tracks played
};

// The manager's 128 voices. A struct of their own: the manager's destructor
// finds the array's end from its start.
struct ASoundVoiceArray {
    ASoundVoice m_aVoices[128];
};

// Where the listener is (0x40 bytes).
struct ASoundCameraData {
    ASoundCameraData()
        : m_vPosition(TVector4::VEC_ZERO), m_vVelocity(TVector4::VEC_ZERO), m_vForward(TVector4::VEC_POSZ),
          m_vUp(TVector4::VEC_NEGY)
    {
    }

    TVector4 m_vPosition; // 0x0
    TVector4 m_vVelocity;                              // 0x10
    TVector4 m_vForward;                               // 0x20
    TVector4 m_vUp;                                    // 0x30
};

// Code in game/ASoundManager.cpp (the original's file is ASoundManager.cpp).
class ASoundManager : public TSingleton<ASoundManager> {
public:
    typedef void (ASoundManager::*CommandHandler)(ASoundCommand *a_pCommand);

    // The command types (5 and 7 have no handler).
    enum {
        COMMAND_PlaySound = 0,
        COMMAND_PlayStream = 1,
        COMMAND_Stop = 2,
        COMMAND_Volume = 3,
        COMMAND_Frequency = 4,
        COMMAND_Position = 6,
        COMMAND_NUMOF = 8
    };

    struct CommandHandlers {
        // Inline, in game/ASoundManager.cpp (it clears the table with memset).
        CommandHandlers();
        void Set(TINT a_iType, CommandHandler a_fnHandler) { m_aHandlers[a_iType] = a_fnHandler; }
        void Execute(TINT a_iType, ASoundManager *a_pManager, ASoundCommand *a_pCommand)
        {
            CommandHandler fnHandler = m_aHandlers[a_iType];
            (a_pManager->*fnHandler)(a_pCommand);
        }

        CommandHandler m_aHandlers[COMMAND_NUMOF]; // 0x0
    };

    ASoundManager();
    ~ASoundManager();

    // Stops everything and starts the clock again.
    TBOOL Reset();
    TBOOL LoadData();
    void OnCreate();
    static TBOOL OnSystemPause(void *a_pCaller, void *a_pOwner, void *a_pData);
    TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    // FMOD's file functions fail from now on.
    void DisableFileAccess();
    // The number of the sound that voice a_iVoice plays, or -1.
    TINT GetCueSound(TINT a_iVoice);

    // These start sound a_iSound (only its track a_iTrack, unless it is -1) and
    // return the voice, or -1.
    TINT PlayCue(TINT a_iSound, TINT a_iTrack);
    TINT PlayCue(TINT a_iSound, TSoundExtra a_oExtra);
    TINT PlayCueEx(TINT a_iSound, TINT a_iPaused, TSoundExtra a_oExtra, TFLOAT a_fVolume, TFLOAT a_fDelay);
    TINT PlayCueEx(TINT a_iSound, TFLOAT a_fVolume, TINT a_iPaused, TFLOAT a_fDelay, TINT a_iStartTime, TINT a_iStartSample, TINT a_iReservedChannel,
                     TINT a_iTrack);
    // At a position, unless the camera is further away than a_fDistanceSq
    // (squared; -1: always).
    TINT PlayCueAtPosition(TINT a_iSound, const TVector4 &a_rcPosition, TFLOAT a_fDistanceSq, TINT a_iTrack);
    TINT PlayCueAtPositionEx(TINT a_iSound, const TVector4 &a_rcPosition, TFLOAT a_fVolume, TINT a_iPaused, TFLOAT a_fDelay,
                     TFLOAT a_fDistanceSq, TINT a_iTrack);

    // Stops a voice, fading it out.
    void StopCue(TINT a_iVoice, TFLOAT a_fTime);
    void StopCueAsync(TINT a_iVoice, TFLOAT a_fTime);
    // Stops every voice; stops one voice at once.
    void StopAllCues();
    void StopVoice(ASoundVoice *a_pVoice);
    // A voice's volume.
    void SetSoundVolume(TINT a_iVoice, TFLOAT a_fVolume, TFLOAT a_fTime);
    void SetCueVolume(TINT a_iVoice, TFLOAT a_fVolume, TFLOAT a_fTime);
    void UpdateChannelVolume(ASoundVoice *a_pVoice, const TINT &a_rcSample, TFLOAT a_fVolume, ASoundVoicePart *a_pPart);
    // A group's volume.
    void SetCategoryVolume(TINT a_iGroup, TFLOAT a_fVolume, TFLOAT a_fTime);
    TFLOAT GetCategoryVolume(TINT a_iGroup);
    // A part's frequency, by its pitch.
    void UpdateChannelFrequency(ASoundVoice *a_pVoice, TFLOAT a_fPitch, ASoundVoicePart *a_pPart);
    // A voice's position.
    void SetSoundPosition(TINT a_iVoice, const TVector4 &a_rcPosition, TFLOAT a_fTime);
    void SetCuePosition(TINT a_iVoice, const TVector4 &a_rcPosition, TFLOAT a_fTime);
    void UpdateChannelPosition(ASoundVoice *a_pVoice, const TVector3 &a_rcPosition, ASoundVoicePart *a_pPart);
    // Pauses (1) or unpauses (0) a voice, a group and everything.
    void PauseCue(TINT a_iVoice, TINT a_bPause);
    void PauseCategory(TINT a_iGroup, TINT a_bPause);
    void PauseAllCues(TINT a_bPause);
    TBOOL IsCuePaused(TINT a_iVoice);
    TINT IsCueUsed(TINT a_iVoice);
    // Whether a voice is paused, has commands waiting or plays.
    TBOOL IsCuePlaying(TINT a_iVoice);

    // Make a command for a voice and queue it.
    ASoundCommand *CreateSoundEvent(TINT a_iType, TFLOAT a_fTime, ASoundVoice *a_pVoice, const TINT &a_rcSample,
                               ASoundVoicePart *a_pPart, TINT a_iFlags, TINT a_iTrack);
    ASoundCommand *CreateSoundEvent(TINT a_iType, TFLOAT a_fTime, ASoundVoice *a_pVoice, const TINT &a_rcSample,
                               TFLOAT a_fValue, ASoundVoicePart *a_pPart, TINT a_iFlags, TINT a_iTrack);
    ASoundCommand *CreateSoundEvent(TINT a_iType, TFLOAT a_fTime, ASoundVoice *a_pVoice, const TINT &a_rcSample,
                               const TVector3 &a_rcValue, ASoundVoicePart *a_pPart, TINT a_iFlags, TINT a_iTrack);
    void AddEventToCue(ASoundVoice *a_pVoice, ASoundCommand *a_pCommand);
    // Starts a stream once FMOD has opened it; 1 when it is done with (started
    // or failed), 0 while it is still opening.
    TINT UpdateStreamCue(ASoundStream *a_pStream, TINT a_iChannel);
    // Takes a channel from the least important voice.
    TINT StealChannel();
    // A free voice after the last one handed out, or -1.
    TINT GetAvailableCueIndex();

    // The command handlers.
    void EventHandler_PlaySound(ASoundCommand *a_pCommand);
    void EventHandler_PlayStream(ASoundCommand *a_pCommand);
    void EventHandler_StopAudio(ASoundCommand *a_pCommand);
    void StopVoicePart(ASoundVoice *a_pVoice, ASoundVoicePart *a_pPart);
    void EventHandler_UpdateChannelVolume(ASoundCommand *a_pCommand);
    void EventHandler_UpdateChannelFrequency(ASoundCommand *a_pCommand);
    void EventHandler_UpdatePosition(ASoundCommand *a_pCommand);

    // Start and end FMOD.
    TBOOL Initialise();
    void SetSpeakerMode(TINT a_iMode);
    void ShutdownFMOD();

    TBOOL IsStreamCueActive(TINT a_iVoice);
    TINT IsCueFadingIn(TINT a_iVoice);
    TINT IsCueFadingOut(TINT a_iVoice);
    // Remove a voice's commands of a type, set their value, move them on.
    void CancelCueEvents(ASoundVoice *a_pVoice, TINT a_iType);
    void SetCommandValues(ASoundVoice *a_pVoice, TINT a_iType, TFLOAT a_fValue);
    void DelayCommands(ASoundVoice *a_pVoice, TFLOAT a_fTime);
    // Queue the samples of a track, and one sample.
    void CreatePlaySoundEvent(ASoundVoice *a_pVoice, TINT a_iTrack, TINT a_iStart, TINT a_iEnd, TUINT32 a_uiFlags,
                     TFLOAT a_fDelay, TINT a_iFirstTime);
    void QueueSample(ASoundVoice *a_pVoice, TINT a_iSample, TINT a_iTrack, TINT a_iStart, TINT a_iEnd,
                     TUINT32 a_uiFlags, TFLOAT a_fDelay, TINT a_iFirstTime);

    void SetMasterVolume(TINT a_iVolume);
    // Play music (the three differ in the extra words).
    TINT PlayMusic(TINT a_iSound);
    TINT PlaySpeech(TINT a_iSound);
    TINT PlayMusicFrom(TINT a_iSound, TINT a_iStartTime, TINT a_iSample);
    // Where a streamed voice is, and which sound of its bank it plays.
    TINT GetStreamCueTime(TINT a_iVoice);
    TINT GetStreamCueSample(TINT a_iVoice);
    // The seconds since the last reset.
    TFLOAT GetTime();
    TFLOAT GetSoundLength(TINT a_iSound);
    TINT GetSampleFrequency(ASoundDef *a_pSound, ASoundVoicePart *a_pPart);

    // Load the banks of a level (UpdateLevelLoad each frame) and unload them.
    TBOOL StartLevelLoad(TINT a_iLevel);
    TBOOL UnloadLevel();
    TBOOL UnloadLevel(TINT a_iLevel);
    void SetReverb(TINT a_iOn, TINT a_iPreset);
    void UpdateLevelLoad();

    ASoundVoice *GetVoice(TINT a_iVoice)
    {
        ASoundVoice *pVoices = m_oVoices.m_aVoices;
        return &pVoices[a_iVoice];
    }

    static TFileSystem *ms_pFileSystem;
    // How often everything is paused.
    static TINT ms_iPauseCount;

    // 0x0: TSingleton's
    T2DynamicObjectPool<ASoundCommand> m_oCommandPool; // 0x4
    T2DynamicObjectPool<ASoundStream> m_oStreamPool;   // 0x1C
    T2DynamicObjectPool<ASoundVoicePart> m_oPartPool;  // 0x34
    // The same type as the part pool (they share a vtable).
    T2DynamicObjectPool<ASoundVoicePart> m_oCallbackPool; // 0x4C
    ASoundCameraData m_oCameraData;         // 0x70
    ASoundVoiceArray m_oVoices;             // 0xB0
    T2DList<ASoundStream> m_oStreams;       // 0x78B0, streams waiting to start
    T2Array<ASoundGroup, 16> m_aGroups;     // 0x78B8
    TINT m_iLastVoice;                      // 0x7A78, the voice last handed out
    ASoundVoiceBufferList m_oCommandVoices; // 0x7A7C
    THPTimer m_oTimer;                      // 0x7A84
    TFLOAT m_fTime;                         // 0x7A94
    CommandHandlers m_oHandlers;            // 0x7A98
    TINT m_iMute;                           // 0x7AD8: 1 plays channels silent
    TINT m_iUnused7ADC;                        // 0x7ADC
    TINT m_iUnused7AE0;                        // 0x7AE0
    TINT m_iUnused7AE4;                        // 0x7AE4
    TINT m_iUnusedSampleRate;                        // 0x7AE8
    TINT m_iSpeakerMode;                    // 0x7AEC (2: mono, 4: stereo)
    TSoundExtra m_oUnused7AF0;                 // 0x7AF0
    TINT m_iUnused7B00;                        // 0x7B00
    ASoundData m_oData;                   // 0x7B04
    TGenericListener m_oListener;           // 0x7F00
    TINT m_iLevel;                          // 0x7F14: whose banks are loaded, or -1
    TINT m_iAudioMemorySize;                        // 0x7F18: the size of the audio memory
    TINT m_iAudioMemory;                        // 0x7F1C: and where it is
    TINT m_iFMODMemorySize;                        // 0x7F20: the size of FMOD's memory
    void *m_pFMODMemory;                       // 0x7F24
    ASoundReverb m_oReverb;                 // 0x7F28
    TINT m_iLoadState;                      // 0x7F40 (0: done, 1: start a bank, 2: wait for it)
    TINT m_iLoadBank;                       // 0x7F44
    TINT m_iLoadLevel;                      // 0x7F48
    TBOOL m_bLoaded;                        // 0x7F4C
};

#endif
