// Unit 0x7F01610C-0x7F01C094: ASoundManager (include/game/ASoundManager.h). The
// original's file is Source/Sound/ASoundManager.cpp (its name is in the file
// functions' calls); most of it is as in Nicktoons Unite!.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TFile.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMemory.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/FMODErrorCodes.h"
#include "game/ASimpleVOManager.h"
#include "game/ARandom.h"
#include "game/ASoundBank.h"
#include "game/ASoundManager.h"
#include "toshi/TLoadingCallback.h"
#include "game/ACameraManager.h"
#include "dolphin/dvd.h"
#include <string.h>
#include "toshi/TMathConstants.h"

// FMOD 3. Its names aren't in the game; these are the functions by what they
// do. FSOUND_...: SetReserved, SetPriority, GetPriority, StopSound, SetPaused,
// IsPlaying, SetVolume, SetFrequency, SetPan, GetError, Update.
extern "C" signed char FSOUND_SetReserved(TINT a_iChannel, signed char a_bReserved);
extern "C" signed char FSOUND_SetPriority(TINT a_iChannel, TINT a_iPriority);
extern "C" TINT FSOUND_GetPriority(TINT a_iChannel);
extern "C" TBOOL FSOUND_StopSound(TINT a_iChannel);
extern "C" signed char FSOUND_SetPaused(TINT a_iChannel, signed char a_bPause);
extern "C" TBOOL FSOUND_IsPlaying(TINT a_iChannel);
extern "C" signed char FSOUND_SetVolume(TINT a_iChannel, TINT a_iVolume);
extern "C" signed char FSOUND_SetFrequency(TINT a_iChannel, TINT a_iFrequency);
extern "C" TINT FSOUND_GetFrequency(TINT a_iChannel);
extern "C" signed char FSOUND_SetPan(TINT a_iChannel, TINT a_iPan);
extern "C" TINT FSOUND_GetError();
extern "C" void FSOUND_Update();
// Sample_SetMode, Sample_GetMode, PlaySoundEx.
extern "C" signed char FSOUND_Sample_SetMode(TINT a_iSample, TUINT a_uiMode);
extern "C" TUINT FSOUND_Sample_GetMode(TINT a_iSample);
extern "C" TINT FSOUND_PlaySoundEx(TINT a_iChannel, TINT a_iSample, void *a_pDsp, TBOOL a_bPaused);
// Stream_GetTime, Stream_GetNumSubStreams, Stream_SetSubStream,
// Stream_GetOpenState, Stream_PlayEx, Stream_SetMode, Stream_SetLoopCount.
extern "C" TINT FSOUND_Stream_GetTime(TINT a_iStream);
extern "C" TINT FSOUND_Stream_GetNumSubStreams(TINT a_iStream);
extern "C" signed char FSOUND_Stream_SetSubStream(TINT a_iStream, TINT a_iIndex);
extern "C" TINT FSOUND_Stream_GetOpenState(TINT a_iStream);
extern "C" TINT FSOUND_Stream_PlayEx(TINT a_iChannel, TINT a_iStream, void *a_pDsp, TBOOL a_bPaused);
extern "C" signed char FSOUND_Stream_SetMode(TINT a_iStream, TUINT a_uiMode);
extern "C" signed char FSOUND_Stream_SetTime(TINT a_iStream, TINT a_iCount);
// 3D_SetMinMaxDistance, 3D_SetAttributes, 3D_Listener_SetAttributes.
extern "C" signed char FSOUND_3D_SetMinMaxDistance(TINT a_iChannel, TFLOAT a_fMin, TFLOAT a_fMax);
extern "C" signed char FSOUND_3D_SetAttributes(TINT a_iChannel, const TFLOAT *a_pPosition, const TFLOAT *a_pVelocity);
extern "C" void FSOUND_3D_Listener_SetAttributes(const TFLOAT *a_pPosition, const TFLOAT *a_pVelocity, TFLOAT a_fForwardX, TFLOAT a_fForwardY,
                            TFLOAT a_fForwardZ, TFLOAT a_fUpX, TFLOAT a_fUpY, TFLOAT a_fUpZ);
// Memory statistics, and the start and the end.
extern "C" void FSOUND_GetMemoryStats(TUINT *a_pCurrent, TUINT *a_pMax);
extern "C" void FMOD_SetAudioMemory(TINT a_iAddress, TINT a_iSize) __asm__("fn_7F1B11F4");
extern "C" void FSOUND_SetMemorySystem(void *a_pMemory, TINT a_iSize, TINT, TINT, TINT);
extern "C" TINT FSOUND_Init(TINT a_iRate, TINT a_iChannels, TINT a_iFlags);
extern "C" void FMOD_SetAuxLevels(TINT a_iChannel, TINT, TINT) __asm__("fn_7F1B1134");
extern "C" void fn_7F1B122C(TINT);
extern "C" void FSOUND_Stream_SetBufferSize(TINT);
extern "C" void FSOUND_3D_SetDistanceFactor(TFLOAT);
extern "C" void FSOUND_3D_SetRolloffFactor(TFLOAT);
extern "C" void FSOUND_3D_SetDopplerFactor(TFLOAT);
extern "C" void FSOUND_SetSpeakerMode(TINT a_iMode);
extern "C" void FSOUND_Close();
extern "C" void FMOD_SetMasterVolume(TINT) __asm__("fn_7F1AD3CC");
// FMOD's memory functions, with the caller's file and line, and its disc read.
extern "C" void *FMOD_Calloc(void *a_pPool, TINT a_iSize, const TCHAR *a_szFile, TINT a_iLine) __asm__("fn_7F1AB08C");
extern "C" void FMOD_Free(void *a_pPool, void *a_pMemory, const TCHAR *a_szFile, TINT a_iLine) __asm__("fn_7F1AAFD0");
extern "C" void *FMOD_Alloc(void *a_pPool, TINT a_iSize, const TCHAR *a_szFile, TINT a_iLine) __asm__("fn_7F1AADE4");

// The Dolphin SDK: ARAlloc, ARFree, OSSetSoundMode, printf.
extern "C" TINT ARAlloc(TINT a_iSize);
extern "C" void ARFree(TINT);
extern "C" void OSSetSoundMode(TINT a_iMode);
extern "C" void printf(const TCHAR *a_szFormat, ...) __asm__("fn_80007DB0");

extern "C" void *memset(void *a_pDst, int a_iValue, unsigned int a_uiSize, ...);

template <> ASoundManager *TSingleton<ASoundManager>::ms_pSingleton = TNULL;
TFileSystem *ASoundManager::ms_pFileSystem = TNULL;
TINT ASoundManager::ms_iPauseCount = 0;
const TCHAR *g_szSoundFileSystem = "local";
const TCHAR *g_szSoundPath = "Data/Sound/";
// Set for good by ASoundManager::DisableFileAccess: FMOD's file functions then fail.
TBOOL g_bSoundFilesOff = TFALSE;

inline ASoundManager::CommandHandlers::CommandHandlers()
{
    memset(m_aHandlers, 0, sizeof(m_aHandlers));
}

// A position as FMOD takes it: FMOD's z axis points the other way.
static inline void ToFMODVector(TVector3 &a_rOut, const TVector4 &a_rcVec)
{
    a_rOut.x = a_rcVec.x;
    a_rOut.y = a_rcVec.y;
    a_rOut.z = -a_rcVec.z;
}

// A name for FMOD's error, without the ones that don't matter.
const TCHAR *GetFMODErrorName(TINT a_iError) ;

static inline void CheckFMODError()
{
    TINT iError = FSOUND_GetError();
    if (iError != 0 && iError != 14)
        GetFMODErrorName(iError);
}

ASoundManager::ASoundManager()
    : m_oCommandPool(&g_oGlobalAllocator, 0x100), m_oStreamPool(&g_oGlobalAllocator, 0x40), m_oPartPool(&g_oGlobalAllocator, 0x80),
      m_oCallbackPool(&g_oGlobalAllocator, 0x100, sizeof(ASoundCallback)), m_iLastVoice(-1), m_fTime(0.0f), m_iMute(0),
      m_iUnused7ADC(1), m_iUnused7AE0(0x20), m_iUnused7AE4(0x20), m_iUnusedSampleRate(22050), m_iSpeakerMode(4), m_iUnused7B00(0),
      m_iLevel(-1), m_iLoadState(2), m_iLoadBank(-1), m_iLoadLevel(-1), m_bLoaded(TTRUE)
{
    ms_pFileSystem = TFileManager::GetSingleton()->FindFileSystem(TString8(g_szSoundFileSystem));
    m_oHandlers.Set(COMMAND_PlaySound, &ASoundManager::EventHandler_PlaySound);
    m_oHandlers.Set(COMMAND_PlayStream, &ASoundManager::EventHandler_PlayStream);
    m_oHandlers.Set(COMMAND_Stop, &ASoundManager::EventHandler_StopAudio);
    m_oHandlers.Set(COMMAND_Volume, &ASoundManager::EventHandler_UpdateChannelVolume);
    m_oHandlers.Set(COMMAND_Frequency, &ASoundManager::EventHandler_UpdateChannelFrequency);
    m_oHandlers.Set(COMMAND_Position, &ASoundManager::EventHandler_UpdatePosition);
    // FMOD channels 17 and 18 are reserved for the manager.
    FSOUND_SetReserved(0x11, 1);
    FSOUND_SetPriority(0x11, 0xFF);
    FSOUND_SetReserved(0x12, 1);
    FSOUND_SetPriority(0x12, 0xFF);
}

ASoundManager::~ASoundManager()
{
    FSOUND_SetReserved(0x11, 0);
    FSOUND_SetReserved(0x12, 0);
    Reset();
    for (TINT i = 0; i < 16; i++)
        m_aGroups[i].m_oVoices.RemoveAll();
    ASoundBank::DestroyAll();
    ShutdownFMOD();
}

TBOOL ASoundManager::Reset()
{
    StopAllCues();
    for (T2DList<ASoundVoiceBuffer>::Iterator it = m_oCommandVoices.Begin(); it != m_oCommandVoices.End(); ++it)
        it->m_pCommands->DeleteAll(&m_oCommandPool);
    for (TINT i = 0; i < 128; i++)
        GetVoice(i)->Reset();
    m_oStreams.DeleteAll(&m_oStreamPool);
    m_oData.Unk7F014CA8();
    m_fTime = 0.0f;
    m_oTimer.Reset();
    return TTRUE;
}

TBOOL ASoundManager::LoadData()
{
    TBOOL bResult = m_oData.Load();
    TUINT uiCurrent;
    TUINT uiMax;
    FSOUND_GetMemoryStats(&uiCurrent, &uiMax);
    return bResult;
}

void ASoundManager::OnCreate()
{
    Initialise();
    m_oListener.Connect(&TKernelInterface::GetSingleton()->m_oEmitter, this, OnSystemPause, 0);
}

TBOOL ASoundManager::OnSystemPause(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    static_cast<ASoundManager *>(a_pCaller)->PauseAllCues(*static_cast<TINT *>(a_pData));
    return TTRUE;
}

// A camera axis with w = 1 (copied whole, then w set through the reference).
static inline void CopyAxis(TVector4 &a_rDst, const TVector4 &a_rAxis)
{
    a_rDst = a_rAxis;
    a_rDst.w = 1.0f;
}

// Runs the commands that are due, drops the streams that are done with, frees
// the voices that stopped, and moves FMOD's listener to the camera.
TBOOL ASoundManager::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (ms_iPauseCount == 0) {
        TFLOAT fTime = GetTime();
        ASoundVoiceBuffer *pBuffer;
        while (!m_oCommandVoices.IsEmpty() && (pBuffer = m_oCommandVoices.Front())->m_pCommands->Front()->m_fEndTime <= fTime) {
            while (TTRUE) {
                ASoundCommand *pCommand = pBuffer->m_pCommands->PopFront();
                m_oHandlers.Execute(pCommand->m_iType, this, pCommand);
                m_oCommandPool.Delete(pCommand);
                if (pBuffer->IsLinked() != TTRUE)
                    break;
                if (pBuffer->m_pCommands->IsEmpty()) {
                    pBuffer->Remove();
                    break;
                }
                if (pBuffer->m_pCommands->Front()->m_fEndTime <= fTime)
                    continue;
                pBuffer->Remove();
                m_oCommandVoices.Push(pBuffer);
                break;
            }
        }
        T2DList<ASoundStream>::Iterator it = m_oStreams.Begin();
        while (it != m_oStreams.End()) {
            if (UpdateStreamCue(it, -1) == 1) {
                T2DList<ASoundStream>::Iterator itStream = it;
                ++it;
                itStream->Remove();
                m_oStreamPool.Delete<ASoundStream>(itStream);
            } else
                ++it;
        }
        for (TINT i = 0; i < 128; i++) {
            ASoundVoice *pVoice = GetVoice(i);
            if (pVoice->m_fStartTime <= 0.0f || IsCuePlaying(i))
                continue;
            TINT iSound = m_oData.GetSoundIndex(pVoice->m_pSound);
            if (iSound < 0x494)
                pVoice->Reset();
        }
    }
    TBOOL bHasCamera = TSingleton<ACameraManager>::ms_pSingleton != TNULL;
    if (bHasCamera == TTRUE && TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera() != TNULL) {
        ACamera *pCamera = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera();
        m_oCameraData.m_vPosition = pCamera->GetMatrix().AsBasisVector4(BASISVECTOR_TRANSLATION);
        CopyAxis(m_oCameraData.m_vForward, pCamera->GetMatrix().AsBasisVector4(BASISVECTOR_FORWARD));
        CopyAxis(m_oCameraData.m_vUp, pCamera->GetMatrix().AsBasisVector4(BASISVECTOR_UP));
        TVector4 &rUp = m_oCameraData.m_vUp;
        rUp.x = -rUp.x;
        rUp.y = -rUp.y;
        rUp.z = -rUp.z;
    } else {
        m_oCameraData.m_vPosition.Set(0.0f, 0.0f, 0.0f, 1.0f);
        m_oCameraData.m_vForward.Set(0.0f, 0.0f, 1.0f, 1.0f);
        m_oCameraData.m_vUp.Set(0.0f, 1.0f, 0.0f, 1.0f);
    }
    const TVector4 &rForward = m_oCameraData.m_vForward;
    const TVector4 &rUp = m_oCameraData.m_vUp;
    TVector3 vPosition;
    ToFMODVector(vPosition, m_oCameraData.m_vPosition);
    TVector3 vVelocity;
    ToFMODVector(vVelocity, m_oCameraData.m_vVelocity);
    FSOUND_3D_Listener_SetAttributes(&vPosition.x, &vVelocity.x, rForward.x, rForward.y, -rForward.z, rUp.x, rUp.y, -rUp.z);
    FSOUND_Update();
    return TTRUE;
}

// The linker left out some functions of this file; the constants of the
// ASoundManager_Stripped functions are left of them.
static TSTRIPPED TFLOAT ASoundManager_StrippedOne()
{
    return 1.0f;
}

TINT ASoundManager::GetCueSound(TINT a_iVoice)
{
    TINT iSound = -1;
    if (a_iVoice != -1) {
        ASoundDef *pSound = GetVoice(a_iVoice)->m_pSound;
        if (pSound)
            iSound = pSound - m_oData.m_pSounds->m_pSounds;
    }
    return iSound;
}

TINT ASoundManager::PlayCue(TINT a_iSound, TINT a_iTrack)
{
    return PlayCueEx(a_iSound, 1.0f, 0, 0.0f, -1, -2, -1, a_iTrack);
}

TINT ASoundManager::PlayCue(TINT a_iSound, TSoundExtra a_oExtra)
{
    return PlayCueEx(a_iSound, 0, a_oExtra, 1.0f, 0.0f);
}

TINT ASoundManager::PlayCueEx(TINT a_iSound, TINT a_iPaused, TSoundExtra a_oExtra, TFLOAT a_fVolume, TFLOAT a_fDelay)
{
    return PlayCueEx(a_iSound, a_fVolume, a_iPaused, a_fDelay, a_oExtra.m_iStartTime, a_oExtra.m_iSample, a_oExtra.m_iChannel, -1);
}

TINT ASoundManager::PlayCueEx(TINT a_iSound, TFLOAT a_fVolume, TINT a_iPaused, TFLOAT a_fDelay, TINT a_iStartTime, TINT a_iStartSample,
                                TINT a_iReservedChannel, TINT a_iTrack)
{
    TINT iVoice = -1;
    if (a_iSound != -1) {
        ASoundDef *pSound = &m_oData.m_pSounds->m_pSounds[a_iSound];
        if (pSound->m_iNumSamples != 0) {
            iVoice = GetAvailableCueIndex();
            if (iVoice == -1)
                return -1;
            ASoundVoice *pVoice = GetVoice(iVoice);
            pVoice->m_iStartTime = a_iStartTime;
            pVoice->m_iStartSample = a_iStartSample;
            pVoice->m_iReservedChannel = a_iReservedChannel;
            pVoice->m_fStartTime = GetTime();
            m_aGroups[pSound->m_iGroup].m_oVoices.PushBack(pVoice);
            TUINT32 uiFlags = pSound->m_uiFlags;
            if (a_iPaused == 1) {
                uiFlags |= 1;
                pVoice->m_fPauseTime = GetTime();
            }
            if (a_fVolume > 1.0f)
                a_fVolume = 1.0f;
            pVoice->m_fVolume = a_fVolume;
            pVoice->m_pSound = pSound;
            pVoice->m_fPitch = 1.0f;
            TINT iNumTracks = pSound->m_iNumTracks;
            pVoice->m_oLoops.Clear();
            for (TINT i = 0; i < iNumTracks; i++)
                pVoice->m_oLoops.PushBack(pSound->m_pTrackLoops[i]);
            TBOOL bOneTrack = a_iTrack >= 0 && a_iTrack < iNumTracks;
            for (TINT i = 0; i < iNumTracks; i++) {
                if (bOneTrack && i != a_iTrack)
                    continue;
                TINT iStart = 0;
                for (TINT j = 0; i > j; j++)
                    iStart += pSound->m_pTrackCounts[j];
                TINT iEnd = iStart + pSound->m_pTrackCounts[i];
                if (pSound->m_pTrackFlags[i] == 1)
                    uiFlags |= 2;
                else
                    uiFlags &= ~2;
                CreatePlaySoundEvent(pVoice, i, iStart, iEnd, uiFlags, a_fDelay, 1);
            }
            pVoice->m_iUsed = 1;
        }
    }
    return iVoice;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedFlag(TBOOL a_bFlag)
{
    return a_bFlag ? 1.0f : 0.0f;
}

TINT ASoundManager::PlayCueAtPosition(TINT a_iSound, const TVector4 &a_rcPosition, TFLOAT a_fDistanceSq, TINT a_iTrack)
{
    return PlayCueAtPositionEx(a_iSound, a_rcPosition, 1.0f, 0, 0.0f, a_fDistanceSq, a_iTrack);
}

TINT ASoundManager::PlayCueAtPositionEx(TINT a_iSound, const TVector4 &a_rcPosition, TFLOAT a_fVolume, TINT a_iPaused, TFLOAT a_fDelay,
                                TFLOAT a_fDistanceSq, TINT a_iTrack)
{
    ACamera *pCamera = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera();
    if (a_fDistanceSq != -1.0f && a_fDistanceSq < TVector4::DistanceSq(pCamera->GetMatrix().GetTranslation(), a_rcPosition))
        return -1;
    TINT iVoice = PlayCueEx(a_iSound, a_fVolume, a_iPaused, a_fDelay, -1, -2, -1, a_iTrack);
    if (iVoice == -1)
        return -1;
    if (!(m_oData.GetSound(a_iSound).m_uiFlags & 4))
        return iVoice;
    SetCuePosition(iVoice, a_rcPosition, a_fDelay);
    return iVoice;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedZero()
{
    return 0.0f;
}

void ASoundManager::StopCue(TINT a_iVoice, TFLOAT a_fTime)
{
    StopCueAsync(a_iVoice, a_fTime);
}

void ASoundManager::StopCueAsync(TINT a_iVoice, TFLOAT a_fTime)
{
    if (a_iVoice == -1)
        return;
    ASoundVoice *pVoice = GetVoice(a_iVoice);
    if (pVoice->m_fStartTime <= 0.0f)
        return;
    if (pVoice->m_oParts.Size() == 0) {
        if (a_fTime == 0.0f) {
            pVoice->Reset();
            return;
        }
    } else if (a_fTime == 0.0f) {
        StopVoice(pVoice);
        return;
    }
    // Without a step to the next part: the original never leaves this loop.
    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End();) {
        if (it->m_iChannel != -1) {
            if (pVoice->m_pSound->m_uiFlags & 0x10)
                CancelCueEvents(pVoice, 1);
            else
                CancelCueEvents(pVoice, 0);
            CreateSoundEvent(2, a_fTime, pVoice, it->m_iSample, it, 0, -1);
        }
    }
}

static TSTRIPPED TFLOAT ASoundManager_StrippedZero2()
{
    return 0.0f;
}

void ASoundManager::StopAllCues()
{
    for (TINT i = 0; i < 128; i++)
        StopVoice(GetVoice(i));
}

void ASoundManager::StopVoice(ASoundVoice *a_pVoice)
{
    ASoundDef *pSound = a_pVoice->m_pSound;
    if (a_pVoice->m_fStartTime <= 0.0f)
        return;
    for (T2DList<ASoundVoicePart>::Iterator it = a_pVoice->m_oParts.Begin(); it != a_pVoice->m_oParts.End(); ++it) {
        ASoundVoicePart *pPart = it;
        if (pPart->m_iChannel != -1)
            FSOUND_StopSound(pPart->m_iChannel);
        TINT iBank = pSound->m_pBanks[pPart->m_iSample];
        TINT iSample = pSound->m_pSamples[pPart->m_iSample];
        ASoundBank::Find(iBank)->Release(iSample);
    }
    a_pVoice->Reset();
}

void ASoundManager::SetSoundVolume(TINT a_iVoice, TFLOAT a_fVolume, TFLOAT a_fTime)
{
    SetCueVolume(a_iVoice, a_fVolume, a_fTime);
}

void ASoundManager::SetCueVolume(TINT a_iVoice, TFLOAT a_fVolume, TFLOAT a_fTime)
{
    if (a_iVoice == -1)
        return;
    a_fVolume = TMath::Max(0.0f, a_fVolume);
    ASoundVoice *pVoice = GetVoice(a_iVoice);
    ASoundDef *pSound = pVoice->m_pSound;
    if (pVoice->m_fStartTime <= 0.0f)
        return;
    if (a_fVolume > 1.0f)
        a_fVolume = 1.0f;
    pVoice->m_fVolume = a_fVolume;
    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
        ASoundVoicePart *pPart = it;
        TFLOAT fVolume = pSound->m_pVolumes[pPart->m_iSample] * m_aGroups[pSound->m_iGroup].m_fVolume;
        if (pPart->m_iChannel != -1) {
            if (a_fTime == 0.0f) {
                TUINT uiSample = pPart->m_iSample;
                UpdateChannelVolume(pVoice, uiSample, fVolume, pPart);
            } else
                CreateSoundEvent(3, a_fTime, pVoice, pPart->m_iSample, fVolume, pPart, 0, -1);
        } else {
            pPart->m_fVolume = fVolume;
        }
        if (pSound->m_uiFlags & 0x10)
            SetCommandValues(pVoice, 1, fVolume);
    }
}

void ASoundManager::UpdateChannelVolume(ASoundVoice *a_pVoice, const TINT &a_rcSample, TFLOAT a_fVolume, ASoundVoicePart *a_pPart)
{
    if (a_pVoice->m_pSound == TNULL)
        return;
    a_pPart->m_fVolume = a_fVolume * a_pVoice->m_fVolume;
    TMath::Clip(a_pPart->m_fVolume, 0.0f, 1.0f);
    TINT iVolume;
    if (m_iMute == 1)
        iVolume = 0;
    else
        iVolume = a_pPart->m_fVolume * 255.0f;
    if (a_pVoice->m_iFadingIn == 1 && a_fVolume == a_pPart->m_fVolume) {
        a_pVoice->m_iFadingIn = 0;
        a_pVoice->m_iFadingOut = 0;
    } else if (a_pVoice->m_iFadingOut == 1 && a_pPart->m_fVolume == 0.0f) {
        a_pVoice->m_iFadingOut = 0;
        a_pVoice->m_iFadingIn = 0;
    }
    FSOUND_SetVolume(a_pPart->m_iChannel, iVolume);
}

void ASoundManager::SetCategoryVolume(TINT a_iGroup, TFLOAT a_fVolume, TFLOAT a_fTime)
{
    if (a_iGroup == -1)
        return;
    ASoundGroup *pGroup = &m_aGroups[a_iGroup];
    pGroup->m_fOldVolume = pGroup->m_fVolume;
    pGroup->m_fVolume = a_fVolume;
    T2DList<ASoundVoice> &rVoices = pGroup->m_oVoices;
    for (T2DList<ASoundVoice>::Iterator it = rVoices.Begin(); it != rVoices.End(); ++it) {
        ASoundVoice *pVoices = m_oVoices.m_aVoices;
        SetCueVolume(it - pVoices, 1.0f, a_fTime);
    }
}

static TSTRIPPED TFLOAT ASoundManager_StrippedZero3()
{
    return 0.0f;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedScale(TINT a_iIndex)
{
    if (a_iIndex < 0)
        return 0.0f;
    if (a_iIndex == 1)
        return 2.0f;
    return 3.0f;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedScale2(TINT a_iIndex)
{
    if (a_iIndex < 0)
        return 0.0f;
    if (a_iIndex == 1)
        return 2.0f;
    if (a_iIndex == 2)
        return 1.0f;
    return 3.0f;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedZero4()
{
    return 0.0f;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedZero5()
{
    return 0.0f;
}

TFLOAT ASoundManager::GetCategoryVolume(TINT a_iGroup)
{
    TFLOAT fVolume = 0.0f;
    if (a_iGroup != -1)
        fVolume = m_aGroups[a_iGroup].m_fVolume;
    return fVolume;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedZero6()
{
    return 0.0f;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedToFloat(TINT a_iValue)
{
    if (a_iValue == 0)
        return 1.0f;
    return (TFLOAT)a_iValue;
}

void ASoundManager::UpdateChannelFrequency(ASoundVoice *a_pVoice, TFLOAT a_fPitch, ASoundVoicePart *a_pPart)
{
    if (a_pVoice->m_pSound == TNULL)
        return;
    a_pPart->m_iFrequency = (TFLOAT)GetSampleFrequency(a_pVoice->m_pSound, a_pPart) * a_fPitch * a_pVoice->m_fPitch;
    FSOUND_GetFrequency(a_pPart->m_iChannel);
    FSOUND_SetFrequency(a_pPart->m_iChannel, a_pPart->m_iFrequency);
}

static TSTRIPPED TFLOAT ASoundManager_StrippedZero7()
{
    return 0.0f;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedFlag2(TBOOL a_bFlag)
{
    return a_bFlag ? 1.0f : 0.0f;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedOne2()
{
    return 1.0f;
}

void ASoundManager::SetSoundPosition(TINT a_iVoice, const TVector4 &a_rcPosition, TFLOAT a_fTime)
{
    SetCuePosition(a_iVoice, a_rcPosition, a_fTime);
}

void ASoundManager::SetCuePosition(TINT a_iVoice, const TVector4 &a_rcPosition, TFLOAT a_fTime)
{
    if (a_iVoice == -1)
        return;
    ASoundVoice *pVoice = GetVoice(a_iVoice);
    if (pVoice->m_fStartTime <= 0.0f)
        return;
    pVoice->m_vPosition = a_rcPosition;
    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
        ASoundVoicePart *pPart = it;
        if (pPart->m_iChannel != -1) {
            TVector3 vPosition(a_rcPosition.x, a_rcPosition.y, -a_rcPosition.z);
            if (a_fTime == 0.0f)
                UpdateChannelPosition(pVoice, vPosition, pPart);
            else
                CreateSoundEvent(6, a_fTime, pVoice, pPart->m_iSample, vPosition, pPart, 0, -1);
        }
    }
}

void ASoundManager::UpdateChannelPosition(ASoundVoice *a_pVoice, const TVector3 &a_rcPosition, ASoundVoicePart *a_pPart)
{
    if (a_pVoice->m_pSound == TNULL)
        return;
    FSOUND_3D_SetAttributes(a_pPart->m_iChannel, &a_rcPosition.x, TNULL);
}

static TSTRIPPED TFLOAT ASoundManager_StrippedZero8()
{
    return 0.0f;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedZero9()
{
    return 0.0f;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedToFloat2(TINT a_iValue)
{
    if (a_iValue < 0)
        return 0.0f;
    TFLOAT fValue = (TFLOAT)a_iValue;
    if (fValue > 1.0f)
        return 1.0f;
    return fValue;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedToFloat3(TINT a_iValue)
{
    if (a_iValue < 0)
        return 0.0f;
    TFLOAT fValue = (TFLOAT)a_iValue;
    if (fValue > 1.0f)
        return 1.0f;
    return fValue;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedZero10()
{
    return 0.0f;
}

void ASoundManager::PauseCue(TINT a_iVoice, TINT a_bPause)
{
    if (a_iVoice == -1)
        return;
    if (a_bPause == IsCuePaused(a_iVoice))
        return;
    ASoundVoice *pVoice = GetVoice(a_iVoice);
    if (pVoice->m_fStartTime <= 0.0f)
        return;
    ASoundDef *pSound = pVoice->m_pSound;
    if (a_bPause == TTRUE) {
        if (pVoice->m_fPauseTime >= 0.0f)
            return;
        pVoice->m_fPauseTime = GetTime();
        if (pVoice->m_oCommands.IsLinked() == TTRUE)
            pVoice->m_oCommands.Remove();
        for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
            ASoundVoicePart *pPart = it;
            pPart->m_iFlags |= 1;
            FSOUND_SetPaused(pPart->m_iChannel, 1);
            if ((pSound->m_uiFlags & 0x10) && pPart->m_iChannel != -1) {
                TINT iBank = pSound->m_pBanks[pPart->m_iSample];
                TINT iSample = pSound->m_pSamples[pPart->m_iSample];
                TINT iHandle = ASoundBank::Find(iBank)->LoadHandle(iSample, 0);
                GetVoice(a_iVoice)->m_iStreamTime = FSOUND_Stream_GetTime(iHandle);
            }
        }
    } else {
        if (pVoice->m_fPauseTime <= 0.0f)
            return;
        ASoundVoiceBuffer *pBuffer = &pVoice->m_oCommands;
        TFLOAT fPaused = GetTime() - pVoice->m_fPauseTime;
        pVoice->m_fPauseTime = -1.0f;
        pVoice->m_fStartTime += fPaused;
        DelayCommands(pVoice, fPaused);
        if (!pBuffer->IsLinked() && !pBuffer->m_pCommands->IsEmpty())
            m_oCommandVoices.Push(pBuffer);
        for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
            ASoundVoicePart *pPart = it;
            pPart->m_iFlags &= ~1;
            FSOUND_SetPaused(pPart->m_iChannel, 0);
        }
    }
}

void ASoundManager::PauseCategory(TINT a_iGroup, TINT a_bPause)
{
    if (a_iGroup != -1) {
        T2DList<ASoundVoice> *pVoices = &m_aGroups[a_iGroup].m_oVoices;
        for (T2DList<ASoundVoice>::Iterator it = pVoices->Begin(); it != pVoices->End(); ++it) {
            ASoundVoice *pAll = m_oVoices.m_aVoices;
            PauseCue(it - pAll, a_bPause);
        }
    }
}

void ASoundManager::PauseAllCues(TINT a_bPause)
{
    if (a_bPause == 1) {
        if (ms_iPauseCount == 0) {
            for (TINT i = 0; i < 128; i++) {
                ASoundVoice *pVoice = GetVoice(i);
                if (pVoice->m_pSound && m_aGroups[pVoice->m_pSound->m_iGroup].m_iPauses == 1) {
                    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it)
                        FSOUND_SetPaused(it->m_iChannel, 1);
                }
            }
        }
        ms_iPauseCount++;
    } else if (ms_iPauseCount > 0) {
        if (--ms_iPauseCount == 0) {
            for (TINT i = 0; i < 128; i++) {
                ASoundVoice *pVoice = GetVoice(i);
                if (pVoice->m_pSound) {
                    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
                        if (!(it->m_iFlags & 1))
                            FSOUND_SetPaused(it->m_iChannel, 0);
                    }
                }
            }
            GetTime();
        }
    }
}

TBOOL ASoundManager::IsCuePaused(TINT a_iVoice)
{
    TINT iResult = 0;
    if (a_iVoice != -1) {
        ASoundVoice *pVoice = GetVoice(a_iVoice);
        if (pVoice->m_pSound != 0)
            iResult = pVoice->m_fPauseTime > 0.0f;
    }
    return iResult;
}

TINT ASoundManager::IsCueUsed(TINT a_iVoice)
{
    if (a_iVoice == -1)
        return 0;
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    return pVoices[a_iVoice].m_iUsed;
}

TBOOL ASoundManager::IsCuePlaying(TINT a_iVoice)
{
    TBOOL bResult = TFALSE;
    if (a_iVoice == -1)
        return TFALSE;
    ASoundVoice *pVoice = GetVoice(a_iVoice);
    if (pVoice->m_fPauseTime > 0.0f || !pVoice->m_oCommands.m_pCommands->IsEmpty()) {
        bResult = TTRUE;
    } else if (pVoice->m_fStartTime > 0.0f && pVoice->m_pSound != TNULL) {
        if (pVoice->m_pSound->m_uiFlags & 0x10) {
            for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
                TBOOL bPlaying = FSOUND_IsPlaying(it->m_iChannel);
                if (!(it->m_iFlags & 0x20) || bPlaying == TTRUE) {
                    bResult = TTRUE;
                    break;
                }
            }
        } else {
            for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
                if (FSOUND_IsPlaying(it->m_iChannel) == TTRUE) {
                    bResult = TTRUE;
                    break;
                }
            }
        }
    }
    return bResult;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedZero11()
{
    return 0.0f;
}

const TCHAR *GetFMODErrorName(TINT a_iError)
{
    switch (a_iError) {
    case FMOD_ERR_NONE:
        return "FMOD_ERR_NONE";
    case FMOD_ERR_BUSY:
        return "FMOD_ERR_BUSY";
    case FMOD_ERR_UNINITIALIZED:
        return "FMOD_ERR_UNINITIALIZED";
    case FMOD_ERR_INIT:
        return "FMOD_ERR_INIT";
    case FMOD_ERR_ALLOCATED:
        return "FMOD_ERR_ALLOCATED";
    case FMOD_ERR_PLAY:
        return "FMOD_ERR_PLAY";
    case FMOD_ERR_OUTPUT_FORMAT:
        return "FMOD_ERR_OUTPUT_FORMAT";
    case FMOD_ERR_COOPERATIVELEVEL:
        return "FMOD_ERR_COOPERATIVELEVEL";
    case FMOD_ERR_CREATEBUFFER:
        return "FMOD_ERR_CREATEBUFFER";
    case FMOD_ERR_FILE_NOTFOUND:
        return "FMOD_ERR_FILE_NOTFOUND";
    case FMOD_ERR_FILE_FORMAT:
        return "FMOD_ERR_FILE_FORMAT";
    case FMOD_ERR_FILE_BAD:
        return "FMOD_ERR_FILE_BAD";
    case FMOD_ERR_MEMORY:
        return "FMOD_ERR_MEMORY";
    case FMOD_ERR_VERSION:
        return "FMOD_ERR_VERSION";
    case FMOD_ERR_INVALID_PARAM:
        return "FMOD_ERR_INVALID_PARAM";
    case FMOD_ERR_NO_EAX:
        return "FMOD_ERR_NO_EAX";
    case FMOD_ERR_CHANNEL_ALLOC:
        return "FMOD_ERR_CHANNEL_ALLOC";
    case FMOD_ERR_RECORD:
        return "FMOD_ERR_RECORD";
    case FMOD_ERR_MEDIAPLAYER:
        return "FMOD_ERR_MEDIAPLAYER";
    case FMOD_ERR_CDDEVICE:
        return "FMOD_ERR_CDDEVICE";
    default:
        return "Unknown FMOD Error";
    }
}

ASoundCommand *ASoundManager::CreateSoundEvent(TINT a_iType, TFLOAT a_fTime, ASoundVoice *a_pVoice, const TINT &a_rcSample,
                                          ASoundVoicePart *a_pPart, TINT a_iFlags, TINT a_iTrack)
{
    ASoundCommand *pCommand = TNULL;
    if (m_oCommandPool.HasFreeObjects()) {
        pCommand = m_oCommandPool.New<ASoundCommand>();
        pCommand->m_iType = a_iType;
        pCommand->m_pVoice = a_pVoice;
        pCommand->m_iSample = a_rcSample;
        pCommand->m_pPart = a_pPart;
        pCommand->m_iFlags = a_iFlags;
        pCommand->m_fEndTime = GetTime() + a_fTime;
        pCommand->m_iTrack = a_iTrack;
        AddEventToCue(a_pVoice, pCommand);
    }
    return pCommand;
}

ASoundCommand *ASoundManager::CreateSoundEvent(TINT a_iType, TFLOAT a_fTime, ASoundVoice *a_pVoice, const TINT &a_rcSample,
                                          TFLOAT a_fValue, ASoundVoicePart *a_pPart, TINT a_iFlags, TINT a_iTrack)
{
    ASoundCommand *pCommand = TNULL;
    if (m_oCommandPool.HasFreeObjects()) {
        pCommand = m_oCommandPool.New<ASoundCommand>();
        pCommand->m_iType = a_iType;
        pCommand->m_pVoice = a_pVoice;
        pCommand->m_iSample = a_rcSample;
        pCommand->m_pPart = a_pPart;
        pCommand->m_iFlags = a_iFlags;
        pCommand->m_vValue.x = a_fValue;
        pCommand->m_fEndTime = GetTime() + a_fTime;
        pCommand->m_iTrack = a_iTrack;
        AddEventToCue(a_pVoice, pCommand);
    }
    return pCommand;
}

ASoundCommand *ASoundManager::CreateSoundEvent(TINT a_iType, TFLOAT a_fTime, ASoundVoice *a_pVoice, const TINT &a_rcSample,
                                          const TVector3 &a_rcValue, ASoundVoicePart *a_pPart, TINT a_iFlags, TINT a_iTrack)
{
    ASoundCommand *pCommand = TNULL;
    if (m_oCommandPool.HasFreeObjects()) {
        pCommand = m_oCommandPool.New<ASoundCommand>();
        pCommand->m_iType = a_iType;
        pCommand->m_pVoice = a_pVoice;
        pCommand->m_iSample = a_rcSample;
        pCommand->m_pPart = a_pPart;
        pCommand->m_iFlags = a_iFlags;
        pCommand->m_vValue.x = a_rcValue.x;
        pCommand->m_vValue.y = a_rcValue.y;
        pCommand->m_vValue.z = a_rcValue.z;
        pCommand->m_fEndTime = GetTime() + a_fTime;
        pCommand->m_iTrack = a_iTrack;
        AddEventToCue(a_pVoice, pCommand);
    }
    return pCommand;
}

// Adds a_pCommand to a_pVoice's commands in time order and, when the first
// command changes, sorts the voice into the manager's list again.
void ASoundManager::AddEventToCue(ASoundVoice *a_pVoice, ASoundCommand *a_pCommand)
{
    ASoundCommand *pFirst = TNULL;
    if (!a_pVoice->m_oCommands.m_pCommands->IsEmpty())
        pFirst = a_pVoice->m_oCommands.m_pCommands->Front();
    a_pVoice->m_oCommands.m_pCommands->Push(a_pCommand);
    if (pFirst != a_pVoice->m_oCommands.m_pCommands->Front()) {
        if (a_pVoice->m_oCommands.IsLinked() == TTRUE)
            a_pVoice->m_oCommands.Remove();
        m_oCommandVoices.Push(&a_pVoice->m_oCommands);
    }
}

// Starts a stream once FMOD has opened it, on channel a_iChannel (-1: the
// voice's reserved channel, any free one, or one taken from another voice).
// Then queues the next sample of each of the sound's tracks that loops.
TINT ASoundManager::UpdateStreamCue(ASoundStream *a_pStream, TINT a_iChannel)
{
    ASoundVoice *pVoice = a_pStream->m_pVoice;
    TINT iResult = 1;
    ASoundDef *pSound = pVoice->m_pSound;
    if (pSound) {
        ASoundVoicePart *pPart = a_pStream->m_pPart;
        TINT iBank = pSound->m_pBanks[pPart->m_iSample];
        TINT iSample = pSound->m_pSamples[pPart->m_iSample];
        TINT iStream = ASoundBank::Find(iBank)->LoadHandle(iSample, 0);
        if (!(pSound->m_uiFlags & 0x40)) {
            FSOUND_Stream_GetNumSubStreams(iStream);
            FSOUND_Stream_SetSubStream(iStream, ASoundBank::Find(iBank)->GetIndex(iSample));
            pSound->m_uiFlags |= 0x40;
        }
        TINT iState = FSOUND_Stream_GetOpenState(iStream);
        TLoadingCallback::ms_pInstance->InvokeCallback();
        if (iState == -1) {
            pSound->m_uiFlags &= ~0x40;
            pVoice->Reset();
        } else if (iState == -2) {
            iResult = 0;
        } else if (iState == -3) {
            pSound->m_uiFlags &= ~0x40;
            pVoice->Reset();
        } else if (iState == 0) {
            pSound->m_uiFlags &= ~0x40;
            if (a_iChannel == -1) {
                if (pVoice->m_iReservedChannel != -1) {
                    if (FSOUND_IsPlaying(pVoice->m_iReservedChannel) && !FSOUND_StopSound(pVoice->m_iReservedChannel))
                        FSOUND_GetError();
                    pPart->m_iChannel = FSOUND_Stream_PlayEx(pVoice->m_iReservedChannel, iStream, TNULL, TTRUE);
                    if (pPart->m_iChannel == -1)
                        FSOUND_GetError();
                } else {
                    pPart->m_iChannel = FSOUND_Stream_PlayEx(-1, iStream, TNULL, TTRUE);
                }
                if (pPart->m_iChannel == -1)
                    pPart->m_iChannel = FSOUND_Stream_PlayEx(StealChannel(), iStream, TNULL, TTRUE);
            } else {
                pPart->m_iChannel = FSOUND_Stream_PlayEx(a_iChannel, iStream, TNULL, TTRUE);
            }
            if (pPart->m_iChannel != -1) {
                FSOUND_SetPriority(pPart->m_iChannel, 0xFF);
                pPart->m_iFlags |= 0x20;
                pSound->m_uiFlags |= 0x20;
                TUINT uiFlags = pPart->m_iFlags;
                TINT iVolume;
                if (m_iMute == 1)
                    iVolume = 0;
                else
                    iVolume = pPart->m_fVolume * 255.0f;
                FSOUND_SetVolume(pPart->m_iChannel, iVolume);
                FSOUND_SetFrequency(pPart->m_iChannel, pPart->m_iFrequency);
                FSOUND_SetPriority(pPart->m_iChannel, 0xFF);
                FSOUND_SetPan(pPart->m_iChannel, 0x80);
                TUINT uiMode = (uiFlags & 2) ? 2 : 1;
                if (!(uiFlags & 4))
                    uiMode |= 0x2000;
                FSOUND_Stream_SetMode(iStream, uiMode);
                if (uiFlags & 4) {
                    TVector3 vPosition;
                    ToFMODVector(vPosition, pVoice->m_vPosition);
                    FSOUND_3D_SetMinMaxDistance(pPart->m_iChannel, pSound->m_fMinDistance, 10000.0f);
                    FSOUND_3D_SetAttributes(pPart->m_iChannel, &vPosition.x, TNULL);
                }
                if (pPart->m_iFlags & 1) {
                    if (pVoice->m_oCommands.IsLinked() == TTRUE)
                        pVoice->m_oCommands.Remove();
                } else {
                    TINT iPaused = FSOUND_SetPaused(pPart->m_iChannel, 0);
                    if (pPart->m_iChannel == pVoice->m_iReservedChannel && iPaused == 0)
                        FSOUND_GetError();
                }
                if (pVoice->m_iStartTime != -1) {
                    FSOUND_Stream_SetTime(iStream, pVoice->m_iStartTime);
                    pVoice->m_iStartTime = -1;
                    pVoice->m_iStartSample = -2;
                }
                pVoice->m_iReservedChannel = -1;
                for (T2DList<ASoundCallback>::Iterator it = pVoice->m_aCallbacks[0].Begin(); it != pVoice->m_aCallbacks[0].End(); ++it)
                    it->m_pfnCallback(TNULL, pVoice - m_oVoices.m_aVoices, it->m_pData);
                for (TINT i = 0; i < pSound->m_iNumTracks; i++) {
                    TINT *aLoops = pVoice->m_oLoops.m_aItems;
                    if (aLoops[i] == -1) {
                        TINT iStart = 0;
                        for (TINT j = 0; i > j; j++)
                            iStart += pSound->m_pTrackCounts[j];
                        TINT iEnd = iStart + pSound->m_pTrackCounts[i];
                        for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
                            if (!FSOUND_IsPlaying(it->m_iChannel)) {
                                ASoundVoicePart *pDone = it;
                                T2DList<ASoundVoicePart>::Iterator itErase(pDone);
                                it = pVoice->m_oParts.Erase(itErase);
                                m_oPartPool.Delete(pDone);
                            }
                        }
                        CreatePlaySoundEvent(pVoice, i, iStart, iEnd, 0x10, 0.1f, 0);
                    } else if (aLoops[i] > 0) {
                        aLoops[i]--;
                        TINT iStart = 0;
                        for (TINT j = 0; i > j; j++)
                            iStart += pSound->m_pTrackCounts[j];
                        CreatePlaySoundEvent(pVoice, i, iStart, iStart + pSound->m_pTrackCounts[i], 0x10, -1.0f, 0);
                    }
                }
            }
        }
    }
    return iResult;
}

// Frees a channel: stops every part of the voice whose channel has the lowest
// priority (the whole voice when it has no parts) and returns that channel.
TINT ASoundManager::StealChannel()
{
    TINT iChannel = -1;
    ASoundVoice *pBest = TNULL;
    TINT iBestPriority = g_iMaxInt;
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    for (TINT i = 0; i < 128; i++) {
        for (T2DList<ASoundVoicePart>::Iterator it = pVoices[i].m_oParts.Begin(); it != pVoices[i].m_oParts.End(); ++it) {
            if (it->m_iChannel != -1 && pVoices[i].m_fStartTime > 0.0f) {
                TINT iPriority = FSOUND_GetPriority(it->m_iChannel);
                if (iPriority <= iBestPriority) {
                    iBestPriority = iPriority;
                    pBest = &pVoices[i];
                    iChannel = it->m_iChannel;
                }
            }
        }
    }
    if (pBest->m_oParts.Size() == 0) {
        pBest->Reset();
    } else {
        for (T2DList<ASoundVoicePart>::Iterator it = pBest->m_oParts.Begin(); it != pBest->m_oParts.End(); ++it) {
            if (it->m_iChannel != -1) {
                if (pBest->m_pSound->m_uiFlags & 0x10)
                    CancelCueEvents(pBest, 1);
                else
                    CancelCueEvents(pBest, 0);
                CancelCueEvents(pBest, 2);
                CancelCueEvents(pBest, 3);
                CancelCueEvents(pBest, 4);
                CancelCueEvents(pBest, 6);
                CancelCueEvents(pBest, 7);
                StopVoicePart(pBest, it);
            }
        }
    }
    return iChannel;
}

// The voice number after the last one is the first.
static inline TINT WrapVoice(TINT &a_riVoice)
{
    if (a_riVoice == 128)
        a_riVoice = 0;
    return a_riVoice;
}

TINT ASoundManager::GetAvailableCueIndex()
{
    TINT iLast = m_iLastVoice;
    TINT i;
    for (i = iLast + 1; WrapVoice(i) != iLast; i++) {
        if (GetVoice(i)->m_fStartTime <= 0.0f && IsCueUsed(i) != 1)
            goto found;
    }
    i = -1;
found:
    if (i != -1)
        m_iLastVoice = i;
    return i;
}

// Plays a sample on a new part; a track's last sample queues the track's next
// one.
void ASoundManager::EventHandler_PlaySound(ASoundCommand *a_pCommand)
{
    ASoundVoice *pVoice = a_pCommand->m_pVoice;
    ASoundDef *pSound = pVoice->m_pSound;
    if (pSound && m_oPartPool.HasFreeObjects()) {
        ASoundVoicePart *pPart = m_oPartPool.New<ASoundVoicePart>();
        pVoice->m_iNumSamples++;
        pVoice->m_oParts.PushBack(pPart);
        pPart->m_iSample = a_pCommand->m_iSample;
        pPart->m_fVolume = a_pCommand->m_vValue.x * pVoice->m_fVolume;
        TMath::Clip(pPart->m_fVolume, 0.0f, 1.0f);
        pPart->m_iFlags = a_pCommand->m_iFlags;
        TINT iBank = pSound->m_pBanks[pPart->m_iSample];
        TINT iSample = pSound->m_pSamples[pPart->m_iSample];
        pPart->m_iFrequency = (TFLOAT)GetSampleFrequency(pSound, pPart) * a_pCommand->m_vValue.y;
        TINT iHandle = ASoundBank::Find(iBank)->GetRawHandle(iSample);
        TUINT uiMode = FSOUND_Sample_GetMode(iHandle);
        CheckFMODError();
        if (pPart->m_iFlags & 2) {
            uiMode |= 2;
            uiMode &= ~1;
        } else {
            uiMode |= 1;
            uiMode &= ~2;
        }
        if (pPart->m_iFlags & 4)
            uiMode |= 0x1000;
        else
            uiMode |= 0x80000;
        FSOUND_Sample_SetMode(iHandle, uiMode);
        CheckFMODError();
        pPart->m_iChannel = FSOUND_PlaySoundEx(-1, iHandle, TNULL, TTRUE);
        CheckFMODError();
        if (pPart->m_iChannel != -1) {
            TINT iVolume;
            if (m_iMute == 1)
                iVolume = 0;
            else
                iVolume = pPart->m_fVolume * 255.0f;
            FSOUND_SetVolume(pPart->m_iChannel, iVolume);
            FSOUND_SetFrequency(pPart->m_iChannel, pPart->m_iFrequency);
            TUINT8 uiPriority = pSound->m_iPriority > 128 ? 128 : pSound->m_iPriority;
            FSOUND_SetPriority(pPart->m_iChannel, uiPriority);
            if (pPart->m_iFlags & 4) {
                TVector3 vPosition;
                ToFMODVector(vPosition, pVoice->m_vPosition);
                FSOUND_3D_SetMinMaxDistance(pPart->m_iChannel, pSound->m_fMinDistance, 10000.0f);
                FSOUND_3D_SetAttributes(pPart->m_iChannel, &vPosition.x, TNULL);
            }
            if (pPart->m_iFlags & 1) {
                if (pVoice->m_oCommands.IsLinked() == TTRUE)
                    pVoice->m_oCommands.Remove();
            } else {
                FSOUND_SetPaused(pPart->m_iChannel, TFALSE);
            }
            for (T2DList<ASoundCallback>::Iterator it = pVoice->m_aCallbacks[0].Begin(); it != pVoice->m_aCallbacks[0].End(); ++it)
                it->m_pfnCallback(TNULL, pVoice - m_oVoices.m_aVoices, it->m_pData);
            if (a_pCommand->m_iTrack != -1) {
                TINT *pLoops = pVoice->m_oLoops.m_aItems;
                TINT iLoops = pLoops[a_pCommand->m_iTrack];
                if (iLoops == -1) {
                    TINT iFirst = 0;
                    for (TINT i = 0; a_pCommand->m_iTrack > i; i++)
                        iFirst += pSound->m_pTrackCounts[i];
                    TINT iEnd = iFirst + pSound->m_pTrackCounts[a_pCommand->m_iTrack];
                    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
                        if (!FSOUND_IsPlaying(it->m_iChannel)) {
                            ASoundVoicePart *pDone = it;
                            T2DList<ASoundVoicePart>::Iterator itErase(pDone);
                            it = pVoice->m_oParts.Erase(itErase);
                            m_oPartPool.Delete(pDone);
                        }
                    }
                    CreatePlaySoundEvent(pVoice, a_pCommand->m_iTrack, iFirst, iEnd, a_pCommand->m_iFlags, 0.1f, 0);
                } else if (iLoops > 0) {
                    pLoops[a_pCommand->m_iTrack] = iLoops - 1;
                    TINT iFirst = 0;
                    for (TINT i = 0; a_pCommand->m_iTrack > i; i++)
                        iFirst += pSound->m_pTrackCounts[i];
                    CreatePlaySoundEvent(pVoice, a_pCommand->m_iTrack, iFirst, iFirst + pSound->m_pTrackCounts[a_pCommand->m_iTrack], a_pCommand->m_iFlags, -1.0f, 0);
                }
            }
        } else {
            pVoice->Reset();
        }
    }
}

// Starts a streamed part of the command's voice: the stream is opened later.
void ASoundManager::EventHandler_PlayStream(ASoundCommand *a_pCommand)
{
    ASoundVoice *pVoice = a_pCommand->m_pVoice;
    ASoundDef *pSound = pVoice->m_pSound;
    if (pSound && m_oPartPool.HasFreeObjects()) {
        ASoundVoicePart *pPart = m_oPartPool.New<ASoundVoicePart>();
        pVoice->m_iNumSamples++;
        pVoice->m_oParts.PushBack(pPart);
        pPart->m_iSample = a_pCommand->m_iSample;
        pPart->m_fVolume = a_pCommand->m_vValue.x * pVoice->m_fVolume;
        TMath::Clip(pPart->m_fVolume, 0.0f, 1.0f);
        pPart->m_iFrequency = GetSampleFrequency(pSound, pPart);
        pPart->m_iFlags = a_pCommand->m_iFlags & ~0x20;
        if (m_oStreamPool.HasFreeObjects()) {
            ASoundStream *pStream = m_oStreamPool.New<ASoundStream>();
            pPart->m_iChannel = -1;
            pStream->m_pPart = pPart;
            pStream->m_pVoice = pVoice;
            m_oStreams.PushBack(pStream);
        }
    }
}

void ASoundManager::EventHandler_StopAudio(ASoundCommand *a_pCommand)
{
    StopVoicePart(a_pCommand->m_pVoice, a_pCommand->m_pPart);
}

void ASoundManager::StopVoicePart(ASoundVoice *a_pVoice, ASoundVoicePart *a_pPart)
{
    ASoundDef *pSound = a_pVoice->m_pSound;
    if (pSound == TNULL)
        return;
    FSOUND_StopSound(a_pPart->m_iChannel);
    TINT iBank = pSound->m_pBanks[a_pPart->m_iSample];
    TINT iSample = pSound->m_pSamples[a_pPart->m_iSample];
    ASoundBank::Find(iBank)->Release(iSample);
    a_pVoice->m_iNumSamples--;
    a_pPart->Remove();
    m_oPartPool.Delete(a_pPart);
}

void ASoundManager::EventHandler_UpdateChannelVolume(ASoundCommand *a_pCommand)
{
    ASoundVoice *pVoice = a_pCommand->m_pVoice;
    if (pVoice->m_pSound == TNULL)
        return;
    ASoundVoicePart *pPart = a_pCommand->m_pPart;
    UpdateChannelVolume(pVoice, pPart->GetSample(), a_pCommand->m_vValue.x, pPart);
}

void ASoundManager::EventHandler_UpdateChannelFrequency(ASoundCommand *a_pCommand)
{
    ASoundVoice *pVoice = a_pCommand->m_pVoice;
    if (pVoice->m_pSound == TNULL)
        return;
    UpdateChannelFrequency(pVoice, a_pCommand->m_vValue.x, a_pCommand->m_pPart);
}

void ASoundManager::EventHandler_UpdatePosition(ASoundCommand *a_pCommand)
{
    if (a_pCommand->m_pVoice->m_pSound == TNULL)
        return;
    UpdateChannelPosition(a_pCommand->m_pVoice, a_pCommand->m_vValue, a_pCommand->m_pPart);
}

// FMOD's file functions, over the SDK's DVD library.
struct ASoundFile {
    DVDFileInfo m_oInfo; // 0x0
    TUINT m_uiPosition;  // 0x3C
};

#define SOUND_FILE "Z:/Nicktoons06/Source/Sound/ASoundManager.cpp"

// A buffer for the last block of a file.
extern void *g_pSoundFileBuffer;

// Reads a_iSize bytes from the file's position.
extern "C" TINT FMOD_ReadDisc(ASoundFile *a_pFile, void *a_pBuffer, TINT a_iSize, TINT a_iPosition) __asm__("fn_7F1AB5C8");

void *SoundFileOpen(const TCHAR *a_szName, const TCHAR *a_szMode) ;
TINT SoundFileClose(void *a_pFile) ;
TINT SoundFileRead(void *a_pBuffer, TINT a_iSize, TINT a_iCount, void *a_pFile) ;
TINT SoundFileSeek(void *a_pFile, TINT a_iOffset, TINT a_iOrigin) ;
TINT SoundFileTell(void *a_pFile) ;

void *SoundFileOpen(const TCHAR *a_szName, const TCHAR *a_szMode)
{
    if (g_bSoundFilesOff)
        return TNULL;
    ASoundFile *pFile = (ASoundFile *)FMOD_Calloc(TNULL, sizeof(ASoundFile), SOUND_FILE, 3276);
    if (pFile == TNULL)
        return TNULL;
    if (strchr(a_szMode, 'r') == TNULL) {
        FMOD_Free(TNULL, pFile, SOUND_FILE, 3284);
        return TNULL;
    }
    if (!DVDOpen(a_szName, &pFile->m_oInfo)) {
        printf("FMOD : ERROR - failed to open %s!\n", a_szName);
        FMOD_Free(TNULL, pFile, SOUND_FILE, 3292);
        return TNULL;
    }
    pFile->m_uiPosition = 0;
    return pFile;
}

TINT SoundFileClose(void *a_pFile)
{
    if (g_bSoundFilesOff)
        return 0;
    DVDClose(&((ASoundFile *)a_pFile)->m_oInfo);
    FMOD_Free(TNULL, a_pFile, SOUND_FILE, 3317);
    return 1;
}

TINT SoundFileRead(void *a_pBuffer, TINT a_iSize, TINT a_iCount, void *a_pFile)
{
    ASoundFile *pFile = (ASoundFile *)a_pFile;
    if (g_bSoundFilesOff)
        return 0;
    TUINT uiPosition = pFile->m_uiPosition;
    TINT iTail = 0;
    TUINT uiLength = pFile->m_oInfo.length;
    if (uiPosition >= uiLength || ((TUINT)a_pBuffer & 0x1F))
        return 0;
    TINT iSize = a_iCount * a_iSize;
    if (uiPosition + iSize > uiLength) {
        iSize = uiLength - uiPosition;
        iTail = iSize & 0x1F;
        iSize &= ~0x1F;
    }
    TINT iRead = FMOD_ReadDisc(pFile, a_pBuffer, iSize, uiPosition);
    if (iRead < 0)
        return -1;
    pFile->m_uiPosition += iRead;
    if (iTail != 0) {
        if (g_pSoundFileBuffer == TNULL) {
            g_pSoundFileBuffer = FMOD_Alloc(TNULL, 0x20, SOUND_FILE, 3379);
            if (g_pSoundFileBuffer == TNULL)
                return -1;
        }
        if (FMOD_ReadDisc(pFile, g_pSoundFileBuffer, 0x20, pFile->m_uiPosition) < 0)
            return -1;
        TCHAR *pDst = (TCHAR *)a_pBuffer + iRead;
        TCHAR *pSrc = (TCHAR *)g_pSoundFileBuffer;
        memcpy(pDst, pSrc, iTail);
        pFile->m_uiPosition += iTail;
        return iRead + iTail;
    }
    return iRead;
}

TINT SoundFileSeek(void *a_pFile, TINT a_iOffset, TINT a_iOrigin)
{
    ASoundFile *pFile = (ASoundFile *)a_pFile;
    if (g_bSoundFilesOff)
        return -1;
    TINT iPosition = 0;
    TINT iLength = pFile->m_oInfo.length;
    switch (a_iOrigin) {
    case TSEEK_SET:
        iPosition = a_iOffset;
        break;
    case TSEEK_CUR:
        iPosition = pFile->m_uiPosition + a_iOffset;
        break;
    case TSEEK_END:
        iPosition = iLength + a_iOffset;
        break;
    }
    if (iPosition >= 0)
        pFile->m_uiPosition = iPosition;
    return iPosition;
}

TINT SoundFileTell(void *a_pFile)
{
    if (g_bSoundFilesOff)
        return -1;
    return ((ASoundFile *)a_pFile)->m_uiPosition;
}

// Sets FMOD up with its buffers. The result goes through a local: with a plain
// `if (...) { ...; return TTRUE; } return TFALSE;` the scheduler puts the TFALSE
// block first.
TBOOL ASoundManager::Initialise()
{
    m_iAudioMemorySize = 0x800000;
    m_iAudioMemory = ARAlloc(0x800000);
    FMOD_SetAudioMemory(m_iAudioMemory, m_iAudioMemorySize);
    m_iFMODMemorySize = 0xCA800;
    m_pFMODMemory = TMalloc(0xCA800, TNULL, TNULL, -1);
    FSOUND_SetMemorySystem(m_pFMODMemory, m_iFMODMemorySize, 0, 0, 0);
    TINT iInit = FSOUND_Init(0x7D1C, 0, 0);
    TBOOL bResult = TFALSE;
    if (iInit != 0) {
        FMOD_SetAuxLevels(-3, 0xFF, 0xFF);
        fn_7F1B122C(0);
        FSOUND_Stream_SetBufferSize(3000);
        FSOUND_3D_SetDistanceFactor(1.0f);
        FSOUND_3D_SetRolloffFactor(1.0f);
        FSOUND_3D_SetDopplerFactor(1.0f);
        bResult = TTRUE;
    }
    return bResult;
}

void ASoundManager::SetSpeakerMode(TINT a_iMode)
{
    m_iSpeakerMode = a_iMode;
    FSOUND_SetSpeakerMode(a_iMode);
    if (a_iMode == 2)
        OSSetSoundMode(0);
    else
        OSSetSoundMode(1);
}

void ASoundManager::ShutdownFMOD()
{
    FSOUND_Close();
    TFree(m_pFMODMemory);
    ARFree(0);
}

ASoundCommand::ASoundCommand()
    : m_iType(0), m_fEndTime(0.0f), m_iFlags(0), m_pVoice(TNULL), m_pPart(TNULL), m_iTrack(-1)
{
    m_iSample = -1;
}

ASoundCommand::~ASoundCommand()
{
}

ASoundVoice::ASoundVoice()
    : m_iUsed(0), m_iFadingIn(0), m_iFadingOut(0), m_fStartTime(-1.0f), m_pSound(TNULL), m_fPauseTime(-1.0f), m_iStreamTime(-1),
      m_vPosition(TVector4::VEC_ZERO), m_fVolume(1.0f), m_fPitch(1.0f), m_iNumSamples(0)
{
}

ASoundVoice::~ASoundVoice()
{
}

void ASoundVoice::Reset()
{
    T2DList<ASoundCallback> *pEndCallbacks = &m_aCallbacks[1];
    for (T2DList<ASoundCallback>::Iterator it = pEndCallbacks->Begin(); it != pEndCallbacks->End(); ++it)
        it->m_pfnCallback((void *)1, this - ASoundManager::ms_pSingleton->m_oVoices.m_aVoices, it->m_pData);
    m_iUsed = 0;
    m_fStartTime = -1.0f;
    m_fPauseTime = -1.0f;
    m_iFadingIn = 0;
    m_iFadingOut = 0;
    for (T2DList<ASoundVoicePart>::Iterator it2 = m_oParts.Begin(); it2 != m_oParts.End(); ++it2) {
        TINT iBank = m_pSound->m_pBanks[it2->m_iSample];
        TINT iSample = m_pSound->m_pSamples[it2->m_iSample];
        ASoundBank::Find(iBank)->Release(iSample);
    }
    m_pSound = TNULL;
    m_oCommands.m_pCommands->DeleteAll(&ASoundManager::ms_pSingleton->m_oCommandPool);
    if (m_oCommands.IsLinked() == TTRUE)
        m_oCommands.Remove();
    T2DList<ASoundCallback> *pCallbacks = m_aCallbacks;
    for (TINT i = 0; i < 2; i++)
        pCallbacks[i].DeleteAll(&ASoundManager::ms_pSingleton->m_oCallbackPool);
    m_iNumSamples = 0;
    m_oParts.DeleteAll(&ASoundManager::ms_pSingleton->m_oPartPool);
    m_oPlayed.Clear();
    if (IsLinked() == TTRUE)
        Remove();
}

TBOOL ASoundManager::IsStreamCueActive(TINT a_iVoice)
{
    if (a_iVoice == -1)
        return TFALSE;
    ASoundVoice *pVoice = GetVoice(a_iVoice);
    if (!pVoice->m_iUsed || !pVoice->m_pSound)
        return TFALSE;
    if (!(pVoice->m_pSound->m_uiFlags & 0x20))
        return TFALSE;
    if (IsCueUsed(a_iVoice) == 1 || IsCueFadingIn(a_iVoice) == 1 || IsCueFadingOut(a_iVoice) == 1)
        return TTRUE;
    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
        if (it->m_iChannel != -1)
            return TTRUE;
    }
    return TFALSE;
}

TINT ASoundManager::IsCueFadingIn(TINT a_iVoice)
{
    if (a_iVoice == -1)
        return 0;
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    return pVoices[a_iVoice].m_iFadingIn;
}

TINT ASoundManager::IsCueFadingOut(TINT a_iVoice)
{
    if (a_iVoice == -1)
        return 0;
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    return pVoices[a_iVoice].m_iFadingOut;
}

void ASoundManager::CancelCueEvents(ASoundVoice *a_pVoice, TINT a_iType)
{
    T2DList<ASoundCommand>::Iterator it, itEnd;
    it = a_pVoice->m_oCommands.m_pCommands->Begin();
    itEnd = a_pVoice->m_oCommands.m_pCommands->End();
    for (T2DList<ASoundCommand>::Iterator itCur = it; itCur != itEnd;) {
        ASoundCommand *pCommand = itCur;
        if (pCommand->m_iType == a_iType) {
            T2DList<ASoundCommand>::Iterator itErase(pCommand);
            itCur = a_pVoice->m_oCommands.m_pCommands->Erase(itErase);
            m_oCommandPool.Delete(pCommand);
        } else {
            ++itCur;
        }
    }
}

void ASoundManager::SetCommandValues(ASoundVoice *a_pVoice, TINT a_iType, TFLOAT a_fValue)
{
    T2DList<ASoundCommand>::Iterator it, itEnd;
    it = a_pVoice->m_oCommands.m_pCommands->Begin();
    itEnd = a_pVoice->m_oCommands.m_pCommands->End();
    for (T2DList<ASoundCommand>::Iterator itCur = it; itCur != itEnd; ++itCur) {
        if (itCur->m_iType == a_iType)
            itCur->m_vValue.x = a_fValue;
    }
}

void ASoundManager::DelayCommands(ASoundVoice *a_pVoice, TFLOAT a_fTime)
{
    T2DList<ASoundCommand>::Iterator it, itEnd;
    it = a_pVoice->m_oCommands.m_pCommands->Begin();
    itEnd = a_pVoice->m_oCommands.m_pCommands->End();
    for (T2DList<ASoundCommand>::Iterator itCur = it; itCur != itEnd; ++itCur)
        itCur->m_fEndTime += a_fTime;
}

// Queues the samples a_iStart..a_iEnd - 1 of track a_iTrack on a_pVoice: flag 8
// picks one of them, else each plays (flag 0x10: streamed, 0x80: picked by
// weight). a_fDelay (-1: none) delays them.
void ASoundManager::CreatePlaySoundEvent(ASoundVoice *a_pVoice, TINT a_iTrack, TINT a_iStart, TINT a_iEnd, TUINT32 a_uiFlags,
                                TFLOAT a_fDelay, TINT a_iFirstTime)
{
    ASoundDef *pSound = a_pVoice->m_pSound;
    TINT iLoop = pSound->m_pTrackLoops[a_iTrack];
    if (iLoop > 0 || iLoop == -1)
        a_uiFlags &= ~2;
    TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
    if (a_uiFlags & 8) {
        TINT iSample;
        if ((a_uiFlags & 0x80) && pSound->m_pTrackCounts[a_iTrack] > 1)
            iSample = pSound->GetRandomSampleWeighted(a_iTrack, a_iStart, a_iEnd);
        else
            iSample = pRandom->GetInt(a_iEnd - a_iStart) + a_iStart;
        if ((a_uiFlags & 0x10) && a_pVoice->m_iStartTime != -1) {
            if (a_pVoice->m_iStartSample == -1)
                iSample = a_iStart;
            else
                iSample = pSound->FindSample(a_pVoice->m_iStartSample);
        }
        ASoundVoice *pVoice = GetVoice(a_pVoice - m_oVoices.m_aVoices);
        if (pVoice->m_pSound->m_pTrackModes[a_iTrack] != -1)
            iSample = pSound->GetNextSample(a_iTrack, a_uiFlags, pVoice->m_oPlayed, a_iStart, a_iEnd);
        if (iSample == -1)
            iSample = a_iStart;
        TINT iMin = iSample * 2;
        TINT iMax = iSample * 2 + 1;
        TFLOAT fVolume = pSound->m_pVolumes[iSample] *
                         pRandom->GetFloatMinMax(pSound->m_pVolumeRanges[iMin], pSound->m_pVolumeRanges[iMax]);
        TMath::Clip(fVolume, 0.0f, 1.0f);
        TFLOAT fPitch = pRandom->GetFloatMinMax(pSound->m_pPitchRanges[iMin], pSound->m_pPitchRanges[iMax]);
        TFLOAT fGroupVolume = fVolume * m_aGroups[pSound->m_iGroup].m_fVolume;
        TFLOAT fDelay = 0.0f;
        if (!(a_uiFlags & 0x10) && a_pVoice->m_iStartTime == -1) {
            TFLOAT fVarDelay = pSound->m_pVarDelays[iSample];
            fDelay = fVarDelay * pRandom->GetFloat();
        }
        TFLOAT fStart = pSound->m_pStarts[iSample] + fDelay;
        ASoundBankSoundDef oSound = m_oData.GetBank(pSound->m_pBanks[iSample]).m_pSounds[pSound->m_pSamples[iSample]];
        TINT iSampleArg = iSample;
        if (a_fDelay != -1.0f || !a_iFirstTime) {
            fStart += a_fDelay;
            if (!a_iFirstTime) {
                if (fStart < 0.0f)
                    fStart = 0.0f;
                fStart += oSound.m_fLength;
            }
        }
        TINT iStream = 0;
        if (a_uiFlags & 0x10)
            iStream = 1;
        TVector3 vParams;
        vParams.x = fGroupVolume;
        vParams.y = fPitch;
        vParams.z = 0.0f;
        CreateSoundEvent(iStream, fStart, a_pVoice, iSampleArg, vParams, TNULL, a_uiFlags, a_iTrack);
    } else {
        if (pSound->m_pTrackCounts[a_iTrack] > 1 && !(a_uiFlags & 0x10))
            return;
        ASoundVoice *pVoice = GetVoice(a_pVoice - m_oVoices.m_aVoices);
        if (pVoice->m_pSound->m_pTrackModes[a_iTrack] != -1) {
            TINT iSample = pSound->GetNextSample(a_iTrack, a_uiFlags, pVoice->m_oPlayed, a_iStart, a_iEnd);
            if (iSample == -1)
                iSample = a_iStart;
            QueueSample(a_pVoice, iSample, a_iTrack, a_iStart, a_iEnd, a_uiFlags, a_fDelay, a_iFirstTime);
        } else if (a_uiFlags & 0x10) {
            TINT iSample;
            if ((a_uiFlags & 0x80) && pSound->m_pTrackCounts[a_iTrack] > 1)
                iSample = pSound->GetRandomSampleWeighted(a_iTrack, a_iStart, a_iEnd);
            else
                iSample = pRandom->GetInt(a_iEnd - a_iStart) + a_iStart;
            QueueSample(a_pVoice, iSample, a_iTrack, a_iStart, a_iEnd, a_uiFlags, a_fDelay, a_iFirstTime);
        } else {
            for (TINT i = a_iStart; i < a_iEnd; i++)
                QueueSample(a_pVoice, i, a_iTrack, a_iStart, a_iEnd, a_uiFlags, a_fDelay, a_iFirstTime);
        }
    }
}

// Queues one sample. With a timed start (a_iUnk 0), it starts after the
// previous one in the range (streamed) or the longest one in it.
void ASoundManager::QueueSample(ASoundVoice *a_pVoice, TINT a_iSample, TINT a_iTrack, TINT a_iStart, TINT a_iEnd,
                                TUINT32 a_uiFlags, TFLOAT a_fDelay, TINT a_iFirstTime)
{
    TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
    ASoundDef *pSound = a_pVoice->m_pSound;
    TINT iMin = a_iSample * 2;
    TINT iMax = a_iSample * 2 + 1;
    TFLOAT fVolume = pSound->m_pVolumes[a_iSample] *
                     pRandom->GetFloatMinMax(pSound->m_pVolumeRanges[iMin], pSound->m_pVolumeRanges[iMax]);
    TMath::Clip(fVolume, 0.0f, 1.0f);
    TFLOAT fPitch = pRandom->GetFloatMinMax(pSound->m_pPitchRanges[iMin], pSound->m_pPitchRanges[iMax]);
    TVector3 vParams;
    vParams.x = fVolume * m_aGroups[pSound->m_iGroup].m_fVolume;
    vParams.y = fPitch;
    vParams.z = 0.0f;
    TFLOAT fVarDelay = pSound->m_pVarDelays[a_iSample];
    TFLOAT fStart = pSound->m_pStarts[a_iSample] + fVarDelay * pRandom->GetFloat();
    ASoundBankDef *pBank = &m_oData.m_pBanks->m_pBanks[pSound->m_pBanks[a_iSample]];
    TINT iSample = a_iSample;
    if (a_fDelay != -1.0f || !a_iFirstTime) {
        fStart += a_fDelay;
        if (!a_iFirstTime) {
            if (fStart < 0.0f)
                fStart = 0.0f;
            TFLOAT fLength = 0.0f;
            if (a_uiFlags & 0x10) {
                TINT iRange = a_iEnd - a_iStart;
                TINT iPrev = a_iSample - 1;
                if (iPrev < 0)
                    iPrev += iRange;
                iPrev = iPrev % iRange + a_iStart;
                ASoundBankSoundDef oSound = pBank->m_pSounds[pSound->m_pSamples[iPrev]];
                fLength = oSound.m_fLength;
            } else {
                for (TINT i = a_iStart; i < a_iEnd; i++) {
                    TFLOAT fSampleLength = pBank->m_pSounds[i].m_fLength;
                    if (fLength < fSampleLength)
                        fLength = fSampleLength;
                }
            }
            fStart += fLength;
        }
    }
    TINT iStream = 0;
    if (a_uiFlags & 0x10)
        iStream = 1;
    CreateSoundEvent(iStream, fStart, a_pVoice, iSample, vParams, TNULL, a_uiFlags, a_iTrack);
}

void ASoundManager::SetMasterVolume(TINT a_iVolume)
{
    FMOD_SetMasterVolume(a_iVolume);
}

TINT ASoundManager::PlayMusic(TINT a_iSound)
{
    if (a_iSound == -1)
        return -1;
    TSoundExtra oExtra;
    oExtra.m_iUnused0 = 1;
    oExtra.SetChannel(0x12);
    return PlayCue(a_iSound, oExtra);
}

TINT ASoundManager::PlaySpeech(TINT a_iSound)
{
    if (a_iSound == -1)
        return -1;
    TSoundExtra oExtra;
    oExtra.m_iUnused0 = 1;
    oExtra.SetChannel(0x11);
    return PlayCue(a_iSound, oExtra);
}

TINT ASoundManager::PlayMusicFrom(TINT a_iSound, TINT a_iStartTime, TINT a_iSample)
{
    if (a_iSound == -1)
        return -1;
    TSoundExtra oExtra;
    oExtra.m_iUnused0 = 1;
    oExtra.SetStartTime(a_iStartTime);
    oExtra.SetSample(a_iSample);
    return PlayCue(a_iSound, oExtra);
}

TINT ASoundManager::GetStreamCueTime(TINT a_iVoice)
{
    TINT iTime = -1;
    if (a_iVoice == -1)
        return -1;
    ASoundVoice *pVoice = GetVoice(a_iVoice);
    ASoundDef *pSound = pVoice->m_pSound;
    if (pSound == TNULL)
        return -1;
    T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin();
    T2DList<ASoundVoicePart>::Iterator itEnd = pVoice->m_oParts.End();
    for (; it != itEnd; ++it) {
        if ((pSound->m_uiFlags & 0x10) && it->m_iChannel != -1) {
            TINT iBank = pSound->m_pBanks[it->m_iSample];
            TINT iSample = pSound->m_pSamples[it->m_iSample];
            iTime = FSOUND_Stream_GetTime(ASoundBank::Find(iBank)->LoadHandle(iSample, 0));
        } else
            return -1;
    }
    return iTime;
}

TINT ASoundManager::GetStreamCueSample(TINT a_iVoice)
{
    TINT iSample = -2;
    if (a_iVoice == -1)
        return -2;
    ASoundVoice *pVoice = GetVoice(a_iVoice);
    ASoundDef *pSound = pVoice->m_pSound;
    if (pSound == TNULL)
        return -2;
    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
        if (!(pSound->m_uiFlags & 0x10))
            return -2;
        iSample = pSound->m_pSamples[it->m_iSample];
    }
    return iSample;
}

TFLOAT ASoundManager::GetTime()
{
    m_oTimer.Update();
    m_fTime += m_oTimer.GetDelta();
    return m_fTime;
}

TFLOAT ASoundManager::GetSoundLength(TINT a_iSound)
{
    return m_oData.GetLength(a_iSound);
}

TINT ASoundManager::GetSampleFrequency(ASoundDef *a_pSound, ASoundVoicePart *a_pPart)
{
    TINT iBank = a_pSound->m_pBanks[a_pPart->m_iSample];
    TINT iSample = a_pSound->m_pSamples[a_pPart->m_iSample];
    return m_oData.GetBank(iBank).m_pSounds[iSample].m_iFrequency;
}

TBOOL ASoundManager::StartLevelLoad(TINT a_iLevel)
{
    m_iLevel = a_iLevel;
    if (a_iLevel == -1)
        return TFALSE;
    m_iLoadLevel = a_iLevel;
    m_iLoadState = 1;
    m_iLoadBank = 0;
    m_bLoaded = TFALSE;
    return TTRUE;
}

TBOOL ASoundManager::UnloadLevel()
{
    return UnloadLevel(m_iLevel);
}

TBOOL ASoundManager::UnloadLevel(TINT a_iLevel)
{
    if (a_iLevel == -1)
        return TFALSE;
    ASoundLevelDef *pLevel = &m_oData.m_pLevels->m_pLevels[a_iLevel];
    for (TINT i = 0; i < pLevel->m_iNumBanks; i++) {
        ASoundBank *pBank = ASoundBank::Find(pLevel->m_pBankNames[i]);
        if (pLevel->m_pBankTypes[i] == 1)
            ASimpleVOManager::ms_pSingleton->Close(1);
        else if (pBank->UnloadSounds() != 0)
            return TFALSE;
    }
    return TTRUE;
}

void ASoundManager::SetReverb(TINT a_iOn, TINT a_iPreset)
{
    m_oReverb.SetReverb(a_iOn, a_iPreset);
}

void ASoundManager::UpdateLevelLoad()
{
    ASoundLevelDef *pLevel = &m_oData.m_pLevels->m_pLevels[m_iLoadLevel];
    ASoundBank *pBank = ASoundBank::Find(pLevel->m_pBankNames[m_iLoadBank]);
    if (pLevel->m_pBankTypes[m_iLoadBank] == 1) {
        TString8 strPath = pBank->GetPath();
        strPath.Concat(".");
        strPath.Concat(pBank->m_strExtension.GetBuffer());
        ASimpleVOManager *pSpeech = ASimpleVOManager::ms_pSingleton;
        if (m_iLoadState == 1) {
            pSpeech->Open(strPath.GetBuffer());
            m_iLoadState = 2;
        } else {
            pSpeech->Update();
            if (pSpeech->IsReady() == TTRUE) {
                m_iLoadState = 1;
                m_iLoadBank++;
            }
        }
    } else {
        if (stricmp(pLevel->m_pBankNames[m_iLoadBank], "music") != 0)
            stricmp(pLevel->m_pBankNames[m_iLoadBank], "vo");
        if (m_iLoadState == 1 && pBank->LoadSounds(TNULL) == 0)
            m_iLoadState = 2;
        pBank->UpdateLoad();
        if (pBank->m_iLoading != 1) {
            m_iLoadState = 1;
            m_iLoadBank++;
        }
    }
    if (m_iLoadBank >= pLevel->m_iNumBanks) {
        m_iLoadState = 0;
        m_bLoaded = TTRUE;
    }
}

void ASoundManager::DisableFileAccess()
{
    g_bSoundFilesOff = TTRUE;
}
