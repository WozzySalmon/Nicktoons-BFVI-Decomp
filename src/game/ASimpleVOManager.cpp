// Unit 0x7F012FF8-0x7F013714: ASimpleVOManager, which plays the voices.
#include <new>
#include "game/ASimpleVOManager.h"
#include "game/ASoundFileInfo.h"
#include "game/ASoundManager.h"
#include "game/AStaticCVars.h"
#include "game/FMODErrors.h"
#include "game/SoundFunctions.h"
#include "game/ASubtitleManager.h"
#include "game/AMessageBox.h"
#include "game/ATerrainInterface.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"
#include "toshi/TThread.h"

ASimpleVOManager *ASimpleVOManager::ms_pSingleton = TNULL;

TINT MakeMask(TINT a_iIndex);

// FMOD's functions (their names are unknown).
extern "C" {
TINT FSOUND_Stream_Open(const TCHAR *a_szPath, TUINT a_uiMode, TINT a_iOffset, TINT a_iLength); // opens a stream
signed char FSOUND_Stream_Close(TINT a_iStream);                    // closes it
TINT FSOUND_Stream_Play(TINT a_iChannel, TINT a_iStream);          // plays it
signed char FSOUND_Stream_Stop(TINT a_iStream);                    // stops it
signed char FSOUND_Stream_SetSubStream(TINT a_iStream, TINT a_iIndex);     // picks one of the file's streams
TINT FSOUND_Stream_GetOpenState(TINT a_iStream);                           // its state (0: ready, -2: opening)
signed char FSOUND_SetFrequency(TINT a_iChannel, TINT a_iFrequency);
signed char FSOUND_SetVolume(TINT a_iChannel, TINT a_iVolume);
TINT FSOUND_GetVolume(TINT a_iChannel);                          // the volume
signed char FSOUND_SetPan(TINT a_iChannel, TINT a_iPan);
signed char FSOUND_SetPaused(TINT a_iChannel, signed char a_bPause);
signed char FSOUND_GetPaused(TINT a_iChannel);                   // whether it is paused
signed char FSOUND_SetPriority(TINT a_iChannel, TINT a_iPriority);
signed char FSOUND_IsPlaying(TINT a_iChannel);                   // whether it plays
}

ASimpleVOManager::ASimpleVOManager()
    : m_iStream(0), m_iState(STATE_CLOSED), m_iChannel(-1), m_iSound(-1), m_szText(""), m_pSubtitle(TNULL), m_iPaused(0)
{
}

ASimpleVOManager::~ASimpleVOManager()
{
}

void ASimpleVOManager::Update()
{
    Update(0.0f);
}

void ASimpleVOManager::Update(TFLOAT a_fDeltaTime)
{
    if (m_iPaused == 1)
        return;
    TINT iState = -6;
    if (m_iStream)
        iState = FSOUND_Stream_GetOpenState(m_iStream);
    switch (m_iState) {
    case STATE_OPENING:
        if (iState == 0)
            m_iState = STATE_READY;
        break;
    case STATE_LOADING:
        if (iState == 0) {
            m_iChannel = FSOUND_Stream_Play(GetSpeechChannel(), m_iStream);
            ASoundData *pData = GetSoundData();
            FSOUND_SetFrequency(m_iChannel, pData->GetBank(3).m_pSounds[pData->GetSound(m_iSound).m_pSamples[0]].m_iFrequency);
            FSOUND_SetPriority(m_iChannel, 0xFF);
            FSOUND_SetPan(m_iChannel, 0x80);
            m_iState = STATE_PLAYING;
            StopSubtitle();
            if (!AMessageBox::ms_pSingleton->IsShown() && TStringManager::String8CompareNoCase(m_szText, "", -1) != 0)
                m_pSubtitle = ASubtitleManager::ms_pSingleton->Start(m_szText, MakeMask(0), -1.0f, 0);
        }
        break;
    case STATE_PLAYING:
        if (!IsPlaying() && !IsPaused()) {
            StopSubtitle();
            m_iState = STATE_READY;
        }
        if (m_pSubtitle)
            m_pSubtitle->Update(a_fDeltaTime);
        ATerrainInterface::ms_pSingleton->IsLoaded();
        break;
    case STATE_PAUSED:
        if (iState == 0)
            m_iState = STATE_UNK8;
        break;
    case STATE_STOPPING:
        if (iState == 0) {
            FSOUND_Stream_Stop(m_iStream);
            m_iState = STATE_READY;
            StopSubtitle();
        }
        break;
    case STATE_CLOSING:
        if (iState == 0) {
            FSOUND_Stream_Close(m_iStream);
            m_iStream = 0;
            m_iState = STATE_CLOSED;
            StopSubtitle();
        }
        break;
    case STATE_READY:
        break;
    case STATE_UNK8:
        break;
    case STATE_CLOSED:
        break;
    }
    UpdateVolume();
}

void ASimpleVOManager::StopSubtitle()
{
    if (m_pSubtitle) {
        ASubtitleManager::ms_pSingleton->Stop(m_pSubtitle);
        m_pSubtitle = TNULL;
    }
    m_iSound = -1;
}

void ASimpleVOManager::Open(const TCHAR *a_szFile)
{
    ASoundFileInfo oInfo;
    TFileManager::ms_pSingleton->GetFileInfo(a_szFile, oInfo);
    m_iStream = FSOUND_Stream_Open(oInfo.InternalPath.m_pBuffer, 0x1002000, oInfo.Offset, oInfo.Length);
    m_iState = STATE_OPENING;
}

void ASimpleVOManager::Close(TBOOL a_bWait)
{
    if (m_iStream) {
        if (a_bWait) {
            while (FSOUND_Stream_GetOpenState(m_iStream) == -2)
                TThread::Sleep(5);
            FSOUND_Stream_Close(m_iStream);
            m_iStream = 0;
            m_iState = STATE_CLOSED;
        } else {
            m_iState = STATE_CLOSING;
        }
    }
}

void ASimpleVOManager::PlayStream(TINT a_iStream, const TCHAR *a_szText)
{
    m_szText = a_szText;
    if (m_iStream && FSOUND_Stream_SetSubStream(m_iStream, a_iStream))
        m_iState = STATE_LOADING;
}

void ASimpleVOManager::Stop()
{
    m_iState = STATE_STOPPING;
    m_iChannel = -1;
}

TBOOL ASimpleVOManager::IsPlaying()
{
    return FSOUND_IsPlaying(m_iChannel) != 0;
}

TBOOL ASimpleVOManager::IsPaused()
{
    return FSOUND_GetPaused(m_iChannel) != 0;
}

void ASimpleVOManager::SetPaused(TBOOL a_bPause)
{
    if (m_iChannel == -1)
        return;
    FSOUND_SetPaused(m_iChannel, a_bPause);
    if (a_bPause == TTRUE) {
        if (m_iState == STATE_PLAYING) {
            m_iState = STATE_PAUSED;
            if (m_pSubtitle)
                m_pSubtitle->GetText().SetVisible(TFALSE);
        }
    } else {
        m_iState = STATE_PLAYING;
        if (m_pSubtitle)
            m_pSubtitle->GetText().SetVisible(TTRUE);
    }
}

void ASimpleVOManager::SetVolume(TFLOAT a_fVolume)
{
    FSOUND_SetVolume(m_iChannel, (TINT)(a_fVolume * 255.0f));
    AStaticCVars::cvVOVolume.m_fValue = a_fVolume;
}

void ASimpleVOManager::UpdateVolume()
{
    if (m_iChannel != -1 && IsPlaying()) {
        TFLOAT fVolume = AStaticCVars::cvVOVolume.m_fValue;
        if ((TINT)(fVolume * 255.0f) != FSOUND_GetVolume(m_iChannel))
            SetVolume(fVolume);
    }
}

void ASimpleVOManager::Play(TINT a_iSound)
{
    m_iSound = a_iSound;
    ASoundData *pData = GetSoundData();
    ms_pSingleton->PlayStream(pData->GetFirstSample(a_iSound), pData->GetName(a_iSound));
}

// Stand-ins for functions the original linker removed. Their strings and
// constants are still in .rodata: a check of the last FMOD error, with this
// file's name, and five numbers.
static const TCHAR *UnkStripped0(TINT a_iError, TINT a_iPart) TSTRIPPED;
static const TCHAR *UnkStripped0(TINT a_iError, TINT a_iPart)
{
    if (a_iPart == 0)
        return "\nFSOUND_Init: %s\n";
    if (a_iPart == 1)
        return FMOD_ErrorString(a_iError);
    if (a_iPart == 2)
        return "Z:/Nicktoons06/Source/Sound/ASimpleVOManager.cpp";
    return "\nAborted\n";
}

static TFLOAT UnkStripped1(TFLOAT a_fValue) TSTRIPPED;
static TFLOAT UnkStripped1(TFLOAT a_fValue)
{
    if (a_fValue == 100.0f)
        return 7.0f;
    if (a_fValue == 0.1f)
        return 0.5f;
    return -1.0f;
}
