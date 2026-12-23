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
#include "game/ARandom.h"
#include "game/ASoundBank.h"
#include "game/ASoundManager.h"
#include "game/TUnk7F28E5DC.h"
#include "dolphin/dvd.h"
#include <string.h>

// FMOD 3. Its names aren't in the game; these are the functions by what they
// do. FSOUND_...: SetReserved, SetPriority, GetPriority, StopSound, SetPaused,
// IsPlaying, SetVolume, SetFrequency, SetPan, GetError, Update.
extern "C" signed char fn_7F1B0364(TINT a_iChannel, signed char a_bReserved);
extern "C" signed char fn_7F1B0208(TINT a_iChannel, TINT a_iPriority);
extern "C" TINT fn_7F1B02E4(TINT a_iChannel);
extern "C" TBOOL fn_7F1AF50C(TINT a_iChannel);
extern "C" signed char fn_7F1B0070(TINT a_iChannel, signed char a_bPause);
extern "C" TBOOL fn_7F1B0780(TINT a_iChannel);
extern "C" signed char fn_7F1AF79C(TINT a_iChannel, TINT a_iVolume);
extern "C" signed char fn_7F1AF628(TINT a_iChannel, TINT a_iFrequency);
extern "C" TINT fn_7F1AF71C(TINT a_iChannel);
extern "C" signed char fn_7F1AFADC(TINT a_iChannel, TINT a_iPan);
extern "C" TINT fn_7F1AE030();
extern "C" void fn_7F1ADDA8();
// Sample_SetMode, Sample_GetMode, PlaySoundEx.
extern "C" signed char fn_7F1B28B4(TINT a_iSample, TUINT a_uiMode);
extern "C" TUINT fn_7F1B316C(TINT a_iSample);
extern "C" TINT fn_7F1AF2F8(TINT a_iChannel, TINT a_iSample, void *a_pDsp, TBOOL a_bPaused);
// Stream_GetTime, Stream_GetNumSubStreams, Stream_SetSubStream,
// Stream_GetOpenState, Stream_PlayEx, Stream_SetMode, Stream_SetLoopCount.
extern "C" TINT fn_7F1B767C(TINT a_iStream);
extern "C" TINT fn_7F1B7380(TINT a_iStream);
extern "C" signed char fn_7F1B7358(TINT a_iStream, TINT a_iIndex);
extern "C" TINT fn_7F1B7900(TINT a_iStream);
extern "C" TINT fn_7F1B64C4(TINT a_iChannel, TINT a_iStream, void *a_pDsp, TBOOL a_bPaused);
extern "C" signed char fn_7F1B77A0(TINT a_iStream, TUINT a_uiMode);
extern "C" signed char fn_7F1B6A40(TINT a_iStream, TINT a_iCount);
// 3D_SetMinMaxDistance, 3D_SetAttributes, 3D_Listener_SetAttributes.
extern "C" signed char fn_7F1B080C(TINT a_iChannel, TFLOAT a_fMin, TFLOAT a_fMax);
extern "C" signed char fn_7F1AE3A8(TINT a_iChannel, const TFLOAT *a_pPosition, const TFLOAT *a_pVelocity);
extern "C" void fn_7F1AE038(const TFLOAT *a_pPosition, const TFLOAT *a_pVelocity, TFLOAT a_fForwardX, TFLOAT a_fForwardY,
                            TFLOAT a_fForwardZ, TFLOAT a_fUpX, TFLOAT a_fUpY, TFLOAT a_fUpZ);
// Memory statistics, and the start and the end.
extern "C" void fn_7F1AAAE0(TUINT *a_pCurrent, TUINT *a_pMax);
extern "C" void fn_7F1B11F4(TINT a_iAddress, TINT a_iSize);
extern "C" void fn_7F1AA99C(void *a_pMemory, TINT a_iSize, TINT, TINT, TINT);
extern "C" TINT fn_7F1AD498(TINT a_iRate, TINT a_iChannels, TINT a_iFlags);
extern "C" void fn_7F1B1134(TINT a_iChannel, TINT, TINT);
extern "C" void fn_7F1B122C(TINT);
extern "C" void fn_7F1B7A1C(TINT);
extern "C" void fn_7F1AE28C(TFLOAT);
extern "C" void fn_7F1AE31C(TFLOAT);
extern "C" void fn_7F1AE22C(TFLOAT);
extern "C" void fn_7F1ADF20(TINT a_iMode);
extern "C" void fn_7F1ADBA4();
extern "C" void fn_7F1AD3CC(TINT);
// FMOD's memory functions, with the caller's file and line, and its disc read.
extern "C" void *fn_7F1AB08C(void *a_pPool, TINT a_iSize, const TCHAR *a_szFile, TINT a_iLine);
extern "C" void fn_7F1AAFD0(void *a_pPool, void *a_pMemory, const TCHAR *a_szFile, TINT a_iLine);
extern "C" void *fn_7F1AADE4(void *a_pPool, TINT a_iSize, const TCHAR *a_szFile, TINT a_iLine);

// The Dolphin SDK: ARAlloc, ARFree, OSSetSoundMode, printf.
extern "C" TINT fn_80028568(TINT a_iSize);
extern "C" void fn_800285D0(TINT);
extern "C" void fn_80019568(TINT a_iMode);
extern "C" void fn_80007DB0(const TCHAR *a_szFormat, ...);

extern "C" void *memset(void *a_pDst, int a_iValue, unsigned int a_uiSize, ...);

extern T2GlobalAllocator lbl_80136388;
// The largest TINT, in .sdata2.
extern const TINT lbl_80136CDC;

class ACamera;

// The camera manager.
class TUnk80135134 {
public:
    ACamera *Unk7F029DBC() __asm__("fn_7F029DBC");
};

extern TUnk80135134 *lbl_80135134;

// The camera, with only its matrix.
class ACamera {
public:
    const TMatrix44 &GetMatrix() const { return m_mMatrix; }

    TUINT8 m_aUnk00[0x10];
    TMatrix44 m_mMatrix; // 0x10
};

// The speech player.
class TUnk801350C0 {
public:
    void Unk7F013330(const TCHAR *a_szFile) __asm__("fn_7F013330");
    void Unk7F013064() __asm__("fn_7F013064");
    void Unk7F0133DC(TINT a_iUnk) __asm__("fn_7F0133DC");

    TBOOL IsReady() const { return m_iState == 6 || m_iState == 9; }

    TUINT8 m_aUnk0[8];
    TINT m_iState; // 0x8
};

extern TUnk801350C0 *lbl_801350C0;

template <> ASoundManager *TSingleton<ASoundManager>::ms_pSingleton = TNULL;
TFileSystem *ASoundManager::ms_pFileSystem = TNULL;
TINT ASoundManager::ms_iPauseCount = 0;
const TCHAR *g_szSoundFileSystem = "local";
const TCHAR *g_szSoundPath = "Data/Sound/";
// Set for good by fn_7F01B6A0: FMOD's file functions then fail.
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
const TCHAR *fn_7F01830C(TINT a_iError) __asm__("fn_7F01830C");

static inline void CheckFMODError()
{
    TINT iError = fn_7F1AE030();
    if (iError != 0 && iError != 14)
        fn_7F01830C(iError);
}

ASoundManager::ASoundManager()
    : m_oCommandPool(&lbl_80136388, 0x100), m_oStreamPool(&lbl_80136388, 0x40), m_oPartPool(&lbl_80136388, 0x80),
      m_oCallbackPool(&lbl_80136388, 0x100, sizeof(ASoundCallback)), m_iLastVoice(-1), m_fTime(0.0f), m_iMute(0),
      m_iUnk7ADC(1), m_iUnk7AE0(0x20), m_iUnk7AE4(0x20), m_iUnk7AE8(22050), m_iSpeakerMode(4), m_iUnk7B00(0),
      m_iLevel(-1), m_iLoadState(2), m_iLoadBank(-1), m_iLoadLevel(-1), m_bLoaded(TTRUE)
{
    ms_pFileSystem = TFileManager::GetSingleton()->FindFileSystem(TString8(g_szSoundFileSystem));
    m_oHandlers.Set(COMMAND_PlaySound, &ASoundManager::Unk7F0191F0);
    m_oHandlers.Set(COMMAND_PlayStream, &ASoundManager::Unk7F019748);
    m_oHandlers.Set(COMMAND_Stop, &ASoundManager::Unk7F0198E0);
    m_oHandlers.Set(COMMAND_Volume, &ASoundManager::Unk7F0199B8);
    m_oHandlers.Set(COMMAND_Frequency, &ASoundManager::Unk7F019A00);
    m_oHandlers.Set(COMMAND_Position, &ASoundManager::Unk7F019A3C);
    // FMOD channels 17 and 18 are reserved for the manager.
    fn_7F1B0364(0x11, 1);
    fn_7F1B0208(0x11, 0xFF);
    fn_7F1B0364(0x12, 1);
    fn_7F1B0208(0x12, 0xFF);
}

ASoundManager::~ASoundManager()
{
    fn_7F1B0364(0x11, 0);
    fn_7F1B0364(0x12, 0);
    Unk7F016730();
    for (TINT i = 0; i < 16; i++)
        m_aGroups[i].m_oVoices.Unk7F05EC1C();
    ASoundBank::DestroyAll();
    Unk7F019E74();
}

TBOOL ASoundManager::Unk7F016730()
{
    Unk7F0173E4();
    for (T2DList<ASoundVoiceBuffer>::Iterator it = m_oCommandVoices.Begin(); it != m_oCommandVoices.End(); ++it)
        it->m_pCommands->DeleteAll(&m_oCommandPool);
    for (TINT i = 0; i < 128; i++)
        GetVoice(i)->Unk7F01A084();
    m_oStreams.DeleteAll(&m_oStreamPool);
    m_oData.Unk7F014CA8();
    m_fTime = 0.0f;
    m_oTimer.Reset();
    return TTRUE;
}

TBOOL ASoundManager::Unk7F016814()
{
    TBOOL bResult = m_oData.Unk7F014CAC();
    TUINT uiCurrent;
    TUINT uiMax;
    fn_7F1AAAE0(&uiCurrent, &uiMax);
    return bResult;
}

void ASoundManager::Unk7F016854()
{
    Unk7F019D40();
    m_oListener.Connect(&TKernelInterface::GetSingleton()->m_oEmitter, this, Unk7F0168A0, 0);
}

TBOOL ASoundManager::Unk7F0168A0(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    static_cast<ASoundManager *>(a_pCaller)->Unk7F017F6C(*static_cast<TINT *>(a_pData));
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
TBOOL ASoundManager::Unk7F0168C8(TFLOAT a_fDeltaTime)
{
    if (ms_iPauseCount == 0) {
        TFLOAT fTime = Unk7F01B2E8();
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
            if (Unk7F0189DC(it, -1) == 1) {
                T2DList<ASoundStream>::Iterator itStream = it;
                ++it;
                itStream->Remove();
                m_oStreamPool.Delete<ASoundStream>(itStream);
            } else
                ++it;
        }
        for (TINT i = 0; i < 128; i++) {
            ASoundVoice *pVoice = GetVoice(i);
            if (pVoice->m_fUnk14 <= 0.0f || Unk7F018188(i))
                continue;
            TINT iSound = m_oData.GetSoundIndex(pVoice->m_pSound);
            if (iSound < 0x494)
                pVoice->Unk7F01A084();
        }
    }
    TBOOL bHasCamera = lbl_80135134 != TNULL;
    if (bHasCamera == TTRUE && lbl_80135134->Unk7F029DBC() != TNULL) {
        ACamera *pCamera = lbl_80135134->Unk7F029DBC();
        TVector4 &rUp = m_oCameraData.m_vUp;
        m_oCameraData.m_vPosition = pCamera->GetMatrix().AsBasisVector4(BASISVECTOR_TRANSLATION);
        CopyAxis(m_oCameraData.m_vForward, pCamera->GetMatrix().AsBasisVector4(BASISVECTOR_FORWARD));
        CopyAxis(rUp, pCamera->GetMatrix().AsBasisVector4(BASISVECTOR_UP));
        rUp.x = -rUp.x;
        rUp.y = -rUp.y;
        rUp.z = -rUp.z;
    } else {
        m_oCameraData.m_vPosition.Set(0.0f, 0.0f, 0.0f, 1.0f);
        m_oCameraData.m_vForward.Set(0.0f, 0.0f, 1.0f, 1.0f);
        m_oCameraData.m_vUp.Set(0.0f, 1.0f, 0.0f, 1.0f);
    }
    const TVector4 &rPosition = m_oCameraData.m_vPosition;
    const TVector4 &rVelocity = m_oCameraData.m_vVelocity;
    const TVector4 &rForward = m_oCameraData.m_vForward;
    const TVector4 &rUp = m_oCameraData.m_vUp;
    TFLOAT aPosition[3];
    aPosition[0] = rPosition.x;
    aPosition[1] = rPosition.y;
    aPosition[2] = -rPosition.z;
    TFLOAT aVelocity[3];
    aVelocity[0] = rVelocity.x;
    aVelocity[1] = rVelocity.y;
    aVelocity[2] = -rVelocity.z;
    fn_7F1AE038(aPosition, aVelocity, rForward.x, rForward.y, -rForward.z, rUp.x, rUp.y, -rUp.z);
    fn_7F1ADDA8();
    return TTRUE;
}

// The used size of the pools: the original has the three pools' GetUsedSize
// before their other virtual functions, so a function of this file called them
// directly, in this order.
static TSTRIPPED TUINT ASoundManager_StrippedPoolUsage(ASoundManager *a_pManager)
{
    return a_pManager->m_oCommandPool.GetUsedSize() + a_pManager->m_oStreamPool.GetUsedSize() +
           a_pManager->m_oPartPool.GetUsedSize();
}

// The linker left out some functions of this file; the constants of the
// ASoundManager_Stripped functions are left of them.
static TSTRIPPED TFLOAT ASoundManager_StrippedOne()
{
    return 1.0f;
}

TINT ASoundManager::Unk7F016DFC(TINT a_iVoice)
{
    TINT iSound = -1;
    if (a_iVoice != -1) {
        ASoundDef *pSound = GetVoice(a_iVoice)->m_pSound;
        if (pSound)
            iSound = pSound - m_oData.m_pSounds->m_pSounds;
    }
    return iSound;
}

TINT ASoundManager::Unk7F016E40(TINT a_iSound, TINT a_iTrack)
{
    return Unk7F016F1C(a_iSound, 1.0f, 0, 0.0f, -1, -2, -1, a_iTrack);
}

TINT ASoundManager::Unk7F016E84(TINT a_iSound, TSoundExtra a_oExtra)
{
    return Unk7F016EE8(a_iSound, 0, a_oExtra, 1.0f, 0.0f);
}

TINT ASoundManager::Unk7F016EE8(TINT a_iSound, TINT a_i0, TSoundExtra a_oExtra, TFLOAT a_fVolume, TFLOAT a_fDelay)
{
    return Unk7F016F1C(a_iSound, a_fVolume, a_i0, a_fDelay, a_oExtra.m_i1, a_oExtra.m_i2, a_oExtra.m_i3, -1);
}

TINT ASoundManager::Unk7F016F1C(TINT a_iSound, TFLOAT a_fVolume, TINT a_i0, TFLOAT a_fDelay, TINT a_i1, TINT a_i2,
                                TINT a_i3, TINT a_iTrack)
{
    TINT iVoice = -1;
    if (a_iSound != -1) {
        ASoundDef *pSound = &m_oData.m_pSounds->m_pSounds[a_iSound];
        if (pSound->m_iNumSamples != 0) {
            iVoice = Unk7F019154();
            if (iVoice == -1)
                return -1;
            ASoundVoice *pVoice = GetVoice(iVoice);
            pVoice->m_iUnkA4 = a_i1;
            pVoice->m_iUnkA8 = a_i2;
            pVoice->m_iUnkAC = a_i3;
            pVoice->m_fUnk14 = Unk7F01B2E8();
            m_aGroups[pSound->m_iGroup].m_oVoices.PushBack(pVoice);
            TUINT32 uiFlags = pSound->m_uiFlags;
            if (a_i0 == 1) {
                uiFlags |= 1;
                pVoice->m_fUnk1C = Unk7F01B2E8();
            }
            if (!(a_fVolume <= 1.0f))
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
                Unk7F01A654(pVoice, i, iStart, iEnd, uiFlags, a_fDelay, 1);
            }
            pVoice->m_iUnk8 = 1;
        }
    }
    return iVoice;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedFlag(TBOOL a_bFlag)
{
    return a_bFlag ? 1.0f : 0.0f;
}

TINT ASoundManager::Unk7F017134(TINT a_iSound, const TVector4 &a_rcPosition, TFLOAT a_fDistanceSq, TINT a_iTrack)
{
    return Unk7F017170(a_iSound, a_rcPosition, 1.0f, 0, 0.0f, a_fDistanceSq, a_iTrack);
}

TINT ASoundManager::Unk7F017170(TINT a_iSound, const TVector4 &a_rcPosition, TFLOAT a_fVolume, TINT a_i0, TFLOAT a_fDelay,
                                TFLOAT a_fDistanceSq, TINT a_iTrack)
{
    ACamera *pCamera = lbl_80135134->Unk7F029DBC();
    if (a_fDistanceSq != -1.0f && a_fDistanceSq < TVector4::DistanceSq(pCamera->GetMatrix().GetTranslation(), a_rcPosition))
        return -1;
    TINT iVoice = Unk7F016F1C(a_iSound, a_fVolume, a_i0, a_fDelay, -1, -2, -1, a_iTrack);
    if (iVoice == -1)
        return -1;
    ASoundDef *pSounds = m_oData.m_pSounds->m_pSounds;
    if (!(pSounds[a_iSound].m_uiFlags & 4))
        return iVoice;
    Unk7F0179AC(iVoice, a_rcPosition, a_fDelay);
    return iVoice;
}

static TSTRIPPED TFLOAT ASoundManager_StrippedZero()
{
    return 0.0f;
}

void ASoundManager::Unk7F01726C(TINT a_iVoice, TFLOAT a_fTime)
{
    Unk7F01728C(a_iVoice, a_fTime);
}

void ASoundManager::Unk7F01728C(TINT a_iVoice, TFLOAT a_fTime)
{
    if (a_iVoice == -1)
        return;
    ASoundVoice *pVoice = GetVoice(a_iVoice);
    if (pVoice->m_fUnk14 <= 0.0f)
        return;
    if (pVoice->m_oParts.Size() == 0) {
        if (a_fTime == 0.0f) {
            pVoice->Unk7F01A084();
            return;
        }
    } else if (a_fTime == 0.0f) {
        Unk7F01742C(pVoice);
        return;
    }
    // Without a step to the next part: the original never leaves this loop.
    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End();) {
        if (it->m_iChannel != -1) {
            if (pVoice->m_pSound->m_uiFlags & 0x10)
                Unk7F01A3E8(pVoice, 1);
            else
                Unk7F01A3E8(pVoice, 0);
            Unk7F0184CC(2, a_fTime, pVoice, it->m_iSample, it, 0, -1);
        }
    }
}

static TSTRIPPED TFLOAT ASoundManager_StrippedZero2()
{
    return 0.0f;
}

void ASoundManager::Unk7F0173E4()
{
    for (TINT i = 0; i < 128; i++)
        Unk7F01742C(GetVoice(i));
}

void ASoundManager::Unk7F01742C(ASoundVoice *a_pVoice)
{
    ASoundDef *pSound = a_pVoice->m_pSound;
    if (a_pVoice->m_fUnk14 <= 0.0f)
        return;
    for (T2DList<ASoundVoicePart>::Iterator it = a_pVoice->m_oParts.Begin(); it != a_pVoice->m_oParts.End(); ++it) {
        ASoundVoicePart *pPart = it;
        if (pPart->m_iChannel != -1)
            fn_7F1AF50C(pPart->m_iChannel);
        TINT iBank = pSound->m_pBanks[pPart->m_iSample];
        TINT iSample = pSound->m_pSamples[pPart->m_iSample];
        ASoundBank::Find(iBank)->Release(iSample);
    }
    a_pVoice->Unk7F01A084();
}

void ASoundManager::Unk7F01751C(TINT a_iVoice, TFLOAT a_fVolume, TFLOAT a_fTime)
{
    Unk7F01753C(a_iVoice, a_fVolume, a_fTime);
}

void ASoundManager::Unk7F01753C(TINT a_iVoice, TFLOAT a_fVolume, TFLOAT a_fTime)
{
    if (a_iVoice == -1)
        return;
    a_fVolume = TMath::Max(0.0f, a_fVolume);
    ASoundVoice *pVoice = GetVoice(a_iVoice);
    ASoundDef *pSound = pVoice->m_pSound;
    if (pVoice->m_fUnk14 <= 0.0f)
        return;
    if (!(a_fVolume <= 1.0f))
        a_fVolume = 1.0f;
    pVoice->m_fVolume = a_fVolume;
    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
        ASoundVoicePart *pPart = it;
        TFLOAT fVolume = pSound->m_pVolumes[pPart->m_iSample] * m_aGroups[pSound->m_iGroup].m_fVolume;
        if (pPart->m_iChannel != -1) {
            if (a_fTime == 0.0f) {
                Unk7F0176F8(pVoice, pPart->GetSample(), fVolume, pPart);
            } else
                Unk7F0185A8(3, a_fTime, pVoice, pPart->m_iSample, fVolume, pPart, 0, -1);
        } else {
            pPart->m_fVolume = fVolume;
        }
        if (pSound->m_uiFlags & 0x10)
            Unk7F01A4E4(pVoice, 1, fVolume);
    }
}

void ASoundManager::Unk7F0176F8(ASoundVoice *a_pVoice, const TINT &a_rcSample, TFLOAT a_fVolume, ASoundVoicePart *a_pPart)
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
    if (a_pVoice->m_iUnkC == 1 && a_fVolume == a_pPart->m_fVolume) {
        a_pVoice->m_iUnkC = 0;
        a_pVoice->m_iUnk10 = 0;
    } else if (a_pVoice->m_iUnk10 == 1 && a_pPart->m_fVolume == 0.0f) {
        a_pVoice->m_iUnk10 = 0;
        a_pVoice->m_iUnkC = 0;
    }
    fn_7F1AF79C(a_pPart->m_iChannel, iVolume);
}

void ASoundManager::Unk7F0177F0(TINT a_iGroup, TFLOAT a_fVolume, TFLOAT a_fTime)
{
    if (a_iGroup == -1)
        return;
    ASoundGroup *pGroup = &m_aGroups[a_iGroup];
    pGroup->m_fUnk10 = pGroup->m_fVolume;
    pGroup->m_fVolume = a_fVolume;
    T2DList<ASoundVoice> &rVoices = pGroup->m_oVoices;
    for (T2DList<ASoundVoice>::Iterator it = rVoices.Begin(); it != rVoices.End(); ++it) {
        ASoundVoice *pVoices = m_oVoices.m_aVoices;
        Unk7F01753C(it - pVoices, 1.0f, a_fTime);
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

TFLOAT ASoundManager::Unk7F0178C8(TINT a_iGroup)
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

void ASoundManager::Unk7F0178E8(ASoundVoice *a_pVoice, TFLOAT a_fPitch, ASoundVoicePart *a_pPart)
{
    if (a_pVoice->m_pSound == TNULL)
        return;
    a_pPart->m_iFrequency = (TFLOAT)Unk7F01B350(a_pVoice->m_pSound, a_pPart) * a_fPitch * a_pVoice->m_fPitch;
    fn_7F1AF71C(a_pPart->m_iChannel);
    fn_7F1AF628(a_pPart->m_iChannel, a_pPart->m_iFrequency);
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

void ASoundManager::Unk7F01798C(TINT a_iVoice, const TVector4 &a_rcPosition, TFLOAT a_fTime)
{
    Unk7F0179AC(a_iVoice, a_rcPosition, a_fTime);
}

void ASoundManager::Unk7F0179AC(TINT a_iVoice, const TVector4 &a_rcPosition, TFLOAT a_fTime)
{
    if (a_iVoice == -1)
        return;
    ASoundVoice *pVoice = GetVoice(a_iVoice);
    if (pVoice->m_fUnk14 <= 0.0f)
        return;
    pVoice->m_vPosition = a_rcPosition;
    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
        ASoundVoicePart *pPart = it;
        if (pPart->m_iChannel != -1) {
            TVector3 vPosition(a_rcPosition.x, a_rcPosition.y, -a_rcPosition.z);
            if (a_fTime == 0.0f)
                Unk7F017B04(pVoice, vPosition, pPart);
            else
                Unk7F018694(6, a_fTime, pVoice, pPart->m_iSample, vPosition, pPart, 0, -1);
        }
    }
}

void ASoundManager::Unk7F017B04(ASoundVoice *a_pVoice, const TVector3 &a_rcPosition, ASoundVoicePart *a_pPart)
{
    if (a_pVoice->m_pSound == TNULL)
        return;
    fn_7F1AE3A8(a_pPart->m_iChannel, &a_rcPosition.x, TNULL);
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

void ASoundManager::Unk7F017B3C(TINT a_iVoice, TINT a_bPause)
{
    if (a_iVoice == -1)
        return;
    if (a_bPause == Unk7F018124(a_iVoice))
        return;
    ASoundVoice *pVoice = GetVoice(a_iVoice);
    if (pVoice->m_fUnk14 <= 0.0f)
        return;
    ASoundDef *pSound = pVoice->m_pSound;
    if (a_bPause == TTRUE) {
        if (pVoice->m_fUnk1C >= 0.0f)
            return;
        pVoice->m_fUnk1C = Unk7F01B2E8();
        if (pVoice->m_oUnk54.IsLinked() == TTRUE)
            pVoice->m_oUnk54.Remove();
        for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
            ASoundVoicePart *pPart = it;
            pPart->m_iUnk10 |= 1;
            fn_7F1B0070(pPart->m_iChannel, 1);
            if ((pSound->m_uiFlags & 0x10) && pPart->m_iChannel != -1) {
                TINT iBank = pSound->m_pBanks[pPart->m_iSample];
                TINT iSample = pSound->m_pSamples[pPart->m_iSample];
                TINT iHandle = ASoundBank::Find(iBank)->LoadHandle(iSample, 0);
                GetVoice(a_iVoice)->m_iUnk20 = fn_7F1B767C(iHandle);
            }
        }
    } else {
        if (pVoice->m_fUnk1C <= 0.0f)
            return;
        ASoundVoiceBuffer *pBuffer = &pVoice->m_oUnk54;
        TFLOAT fPaused = Unk7F01B2E8() - pVoice->m_fUnk1C;
        pVoice->m_fUnk1C = -1.0f;
        pVoice->m_fUnk14 += fPaused;
        Unk7F01A5A0(pVoice, fPaused);
        if (!pBuffer->IsLinked() && !pBuffer->m_pCommands->IsEmpty())
            m_oCommandVoices.Push(pBuffer);
        for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
            ASoundVoicePart *pPart = it;
            pPart->m_iUnk10 &= ~1;
            fn_7F1B0070(pPart->m_iChannel, 0);
        }
    }
}

void ASoundManager::Unk7F017EB4(TINT a_iGroup, TINT a_bPause)
{
    if (a_iGroup != -1) {
        T2DList<ASoundVoice> *pVoices = &m_aGroups[a_iGroup].m_oVoices;
        for (T2DList<ASoundVoice>::Iterator it = pVoices->Begin(); it != pVoices->End(); ++it) {
            ASoundVoice *pAll = m_oVoices.m_aVoices;
            Unk7F017B3C(it - pAll, a_bPause);
        }
    }
}

void ASoundManager::Unk7F017F6C(TINT a_bPause)
{
    if (a_bPause == 1) {
        if (ms_iPauseCount == 0) {
            for (TINT i = 0; i < 128; i++) {
                ASoundVoice *pVoice = GetVoice(i);
                if (pVoice->m_pSound && m_aGroups[pVoice->m_pSound->m_iGroup].m_iUnk0 == 1) {
                    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it)
                        fn_7F1B0070(it->m_iChannel, 1);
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
                        if (!(it->m_iUnk10 & 1))
                            fn_7F1B0070(it->m_iChannel, 0);
                    }
                }
            }
            Unk7F01B2E8();
        }
    }
}

TBOOL ASoundManager::Unk7F018124(TINT a_iVoice)
{
    TINT iResult = 0;
    if (a_iVoice != -1) {
        ASoundVoice *pVoice = GetVoice(a_iVoice);
        if (pVoice->m_pSound != 0)
            iResult = pVoice->m_fUnk1C > 0.0f;
    }
    return iResult;
}

TINT ASoundManager::Unk7F018168(TINT a_iVoice)
{
    if (a_iVoice == -1)
        return 0;
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    return pVoices[a_iVoice].m_iUnk8;
}

TBOOL ASoundManager::Unk7F018188(TINT a_iVoice)
{
    TBOOL bResult = TFALSE;
    if (a_iVoice == -1)
        return TFALSE;
    ASoundVoice *pVoice = GetVoice(a_iVoice);
    if (pVoice->m_fUnk1C > 0.0f || !pVoice->m_oUnk54.m_pCommands->IsEmpty()) {
        bResult = TTRUE;
    } else if (!(pVoice->m_fUnk14 <= 0.0f) && pVoice->m_pSound != TNULL) {
        if (pVoice->m_pSound->m_uiFlags & 0x10) {
            for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
                TBOOL bPlaying = fn_7F1B0780(it->m_iChannel);
                if (!(it->m_iUnk10 & 0x20) || bPlaying == TTRUE) {
                    bResult = TTRUE;
                    break;
                }
            }
        } else {
            for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
                if (fn_7F1B0780(it->m_iChannel) == TTRUE) {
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

const TCHAR *fn_7F01830C(TINT a_iError)
{
    switch (a_iError) {
    case 0:
        return "FMOD_ERR_NONE";
    case 1:
        return "FMOD_ERR_BUSY";
    case 2:
        return "FMOD_ERR_UNINITIALIZED";
    case 3:
        return "FMOD_ERR_INIT";
    case 4:
        return "FMOD_ERR_ALLOCATED";
    case 5:
        return "FMOD_ERR_PLAY";
    case 6:
        return "FMOD_ERR_OUTPUT_FORMAT";
    case 7:
        return "FMOD_ERR_COOPERATIVELEVEL";
    case 8:
        return "FMOD_ERR_CREATEBUFFER";
    case 9:
        return "FMOD_ERR_FILE_NOTFOUND";
    case 10:
        return "FMOD_ERR_FILE_FORMAT";
    case 11:
        return "FMOD_ERR_FILE_BAD";
    case 12:
        return "FMOD_ERR_MEMORY";
    case 13:
        return "FMOD_ERR_VERSION";
    case 14:
        return "FMOD_ERR_INVALID_PARAM";
    case 15:
        return "FMOD_ERR_NO_EAX";
    case 16:
        return "FMOD_ERR_CHANNEL_ALLOC";
    case 17:
        return "FMOD_ERR_RECORD";
    case 18:
        return "FMOD_ERR_MEDIAPLAYER";
    case 19:
        return "FMOD_ERR_CDDEVICE";
    default:
        return "Unknown FMOD Error";
    }
}

ASoundCommand *ASoundManager::Unk7F0184CC(TINT a_iType, TFLOAT a_fTime, ASoundVoice *a_pVoice, const TINT &a_rcSample,
                                          ASoundVoicePart *a_pPart, TINT a_iUnk1, TINT a_iUnk2)
{
    ASoundCommand *pCommand = TNULL;
    if (m_oCommandPool.HasFreeObjects()) {
        pCommand = m_oCommandPool.New<ASoundCommand>();
        pCommand->m_iType = a_iType;
        pCommand->m_pVoice = a_pVoice;
        pCommand->m_iSample = a_rcSample;
        pCommand->m_pPart = a_pPart;
        pCommand->m_iUnk10 = a_iUnk1;
        pCommand->m_fEndTime = Unk7F01B2E8() + a_fTime;
        pCommand->m_iUnk2C = a_iUnk2;
        Unk7F01878C(a_pVoice, pCommand);
    }
    return pCommand;
}

ASoundCommand *ASoundManager::Unk7F0185A8(TINT a_iType, TFLOAT a_fTime, ASoundVoice *a_pVoice, const TINT &a_rcSample,
                                          TFLOAT a_fValue, ASoundVoicePart *a_pPart, TINT a_iUnk1, TINT a_iUnk2)
{
    ASoundCommand *pCommand = TNULL;
    if (m_oCommandPool.HasFreeObjects()) {
        pCommand = m_oCommandPool.New<ASoundCommand>();
        pCommand->m_iType = a_iType;
        pCommand->m_pVoice = a_pVoice;
        pCommand->m_iSample = a_rcSample;
        pCommand->m_pPart = a_pPart;
        pCommand->m_iUnk10 = a_iUnk1;
        pCommand->m_vValue.x = a_fValue;
        pCommand->m_fEndTime = Unk7F01B2E8() + a_fTime;
        pCommand->m_iUnk2C = a_iUnk2;
        Unk7F01878C(a_pVoice, pCommand);
    }
    return pCommand;
}

ASoundCommand *ASoundManager::Unk7F018694(TINT a_iType, TFLOAT a_fTime, ASoundVoice *a_pVoice, const TINT &a_rcSample,
                                          const TVector3 &a_rcValue, ASoundVoicePart *a_pPart, TINT a_iUnk1, TINT a_iUnk2)
{
    ASoundCommand *pCommand = TNULL;
    if (m_oCommandPool.HasFreeObjects()) {
        pCommand = m_oCommandPool.New<ASoundCommand>();
        pCommand->m_iType = a_iType;
        pCommand->m_pVoice = a_pVoice;
        pCommand->m_iSample = a_rcSample;
        pCommand->m_pPart = a_pPart;
        pCommand->m_iUnk10 = a_iUnk1;
        pCommand->m_vValue.x = a_rcValue.x;
        pCommand->m_vValue.y = a_rcValue.y;
        pCommand->m_vValue.z = a_rcValue.z;
        pCommand->m_fEndTime = Unk7F01B2E8() + a_fTime;
        pCommand->m_iUnk2C = a_iUnk2;
        Unk7F01878C(a_pVoice, pCommand);
    }
    return pCommand;
}

// Adds a_pCommand to a_pVoice's commands in time order and, when the first
// command changes, sorts the voice into the manager's list again.
void ASoundManager::Unk7F01878C(ASoundVoice *a_pVoice, ASoundCommand *a_pCommand)
{
    ASoundCommand *pFirst = TNULL;
    if (!a_pVoice->m_oUnk54.m_pCommands->IsEmpty())
        pFirst = a_pVoice->m_oUnk54.m_pCommands->Front();
    a_pVoice->m_oUnk54.m_pCommands->Push(a_pCommand);
    if (pFirst != a_pVoice->m_oUnk54.m_pCommands->Front()) {
        if (a_pVoice->m_oUnk54.IsLinked() == TTRUE)
            a_pVoice->m_oUnk54.Remove();
        m_oCommandVoices.Push(&a_pVoice->m_oUnk54);
    }
}

// Starts a stream once FMOD has opened it, on channel a_iChannel (-1: the
// voice's reserved channel, any free one, or one taken from another voice).
// Then queues the next sample of each of the sound's tracks that loops.
TINT ASoundManager::Unk7F0189DC(ASoundStream *a_pStream, TINT a_iChannel)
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
            fn_7F1B7380(iStream);
            fn_7F1B7358(iStream, ASoundBank::Find(iBank)->GetIndex(iSample));
            pSound->m_uiFlags |= 0x40;
        }
        TINT iState = fn_7F1B7900(iStream);
        TUnk7F28E5DC::ms_pInstance->Unk7F18EDCC();
        if (iState == -1) {
            pSound->m_uiFlags &= ~0x40;
            pVoice->Unk7F01A084();
        } else if (iState == -2) {
            iResult = 0;
        } else if (iState == -3) {
            pSound->m_uiFlags &= ~0x40;
            pVoice->Unk7F01A084();
        } else if (iState == 0) {
            pSound->m_uiFlags &= ~0x40;
            if (a_iChannel == -1) {
                if (pVoice->m_iUnkAC != -1) {
                    if (fn_7F1B0780(pVoice->m_iUnkAC) && !fn_7F1AF50C(pVoice->m_iUnkAC))
                        fn_7F1AE030();
                    pPart->m_iChannel = fn_7F1B64C4(pVoice->m_iUnkAC, iStream, TNULL, TTRUE);
                    if (pPart->m_iChannel == -1)
                        fn_7F1AE030();
                } else {
                    pPart->m_iChannel = fn_7F1B64C4(-1, iStream, TNULL, TTRUE);
                }
                if (pPart->m_iChannel == -1)
                    pPart->m_iChannel = fn_7F1B64C4(Unk7F018F48(), iStream, TNULL, TTRUE);
            } else {
                pPart->m_iChannel = fn_7F1B64C4(a_iChannel, iStream, TNULL, TTRUE);
            }
            if (pPart->m_iChannel != -1) {
                fn_7F1B0208(pPart->m_iChannel, 0xFF);
                pPart->m_iUnk10 |= 0x20;
                pSound->m_uiFlags |= 0x20;
                TUINT uiFlags = pPart->m_iUnk10;
                TINT iVolume;
                if (m_iMute == 1)
                    iVolume = 0;
                else
                    iVolume = pPart->m_fVolume * 255.0f;
                fn_7F1AF79C(pPart->m_iChannel, iVolume);
                fn_7F1AF628(pPart->m_iChannel, pPart->m_iFrequency);
                fn_7F1B0208(pPart->m_iChannel, 0xFF);
                fn_7F1AFADC(pPart->m_iChannel, 0x80);
                TUINT uiMode = (uiFlags & 2) ? 2 : 1;
                if (!(uiFlags & 4))
                    uiMode |= 0x2000;
                fn_7F1B77A0(iStream, uiMode);
                if (uiFlags & 4) {
                    TVector3 vPosition;
                    ToFMODVector(vPosition, pVoice->m_vPosition);
                    fn_7F1B080C(pPart->m_iChannel, pSound->m_fMinDistance, 10000.0f);
                    fn_7F1AE3A8(pPart->m_iChannel, &vPosition.x, TNULL);
                }
                if (pPart->m_iUnk10 & 1) {
                    if (pVoice->m_oUnk54.IsLinked() == TTRUE)
                        pVoice->m_oUnk54.Remove();
                } else {
                    TINT iPaused = fn_7F1B0070(pPart->m_iChannel, 0);
                    if (pPart->m_iChannel == pVoice->m_iUnkAC && iPaused == 0)
                        fn_7F1AE030();
                }
                if (pVoice->m_iUnkA4 != -1) {
                    fn_7F1B6A40(iStream, pVoice->m_iUnkA4);
                    pVoice->m_iUnkA4 = -1;
                    pVoice->m_iUnkA8 = -2;
                }
                pVoice->m_iUnkAC = -1;
                for (T2DList<ASoundCallback>::Iterator it = pVoice->m_aCallbacks[0].Begin(); it != pVoice->m_aCallbacks[0].End(); ++it)
                    it->m_pfnCallback(TNULL, pVoice - m_oVoices.m_aVoices, it->m_pData);
                for (TINT i = 0; i < pSound->m_iNumTracks; i++) {
                    TINT *aLoops = pVoice->m_oLoops.m_aItems;
                    if (aLoops[i] == -1) {
                        TINT *aCounts = pSound->m_pTrackCounts;
                        TINT iStart = 0;
                        for (TINT j = 0; i > j; j++)
                            iStart += aCounts[j];
                        TINT iEnd = iStart + aCounts[i];
                        for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
                            if (!fn_7F1B0780(it->m_iChannel)) {
                                ASoundVoicePart *pDone = it;
                                T2DList<ASoundVoicePart>::Iterator itErase(pDone);
                                it = pVoice->m_oParts.Erase(itErase);
                                m_oPartPool.Delete(pDone);
                            }
                        }
                        Unk7F01A654(pVoice, i, iStart, iEnd, 0x10, 0.1f, 0);
                    } else if (aLoops[i] > 0) {
                        aLoops[i]--;
                        TINT iStart = 0;
                        for (TINT j = 0; i > j; j++)
                            iStart += pSound->m_pTrackCounts[j];
                        Unk7F01A654(pVoice, i, iStart, iStart + pSound->m_pTrackCounts[i], 0x10, -1.0f, 0);
                    }
                }
            }
        }
    }
    return iResult;
}

// Frees a channel: stops every part of the voice whose channel has the lowest
// priority (the whole voice when it has no parts) and returns that channel.
TINT ASoundManager::Unk7F018F48()
{
    TINT iChannel = -1;
    ASoundVoice *pBest = TNULL;
    TINT iBestPriority = lbl_80136CDC;
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    for (TINT i = 0; i < 128; i++) {
        for (T2DList<ASoundVoicePart>::Iterator it = pVoices[i].m_oParts.Begin(); it != pVoices[i].m_oParts.End(); ++it) {
            if (it->m_iChannel != -1 && !(pVoices[i].m_fUnk14 <= 0.0f)) {
                TINT iPriority = fn_7F1B02E4(it->m_iChannel);
                if (iPriority <= iBestPriority) {
                    iBestPriority = iPriority;
                    pBest = &pVoices[i];
                    iChannel = it->m_iChannel;
                }
            }
        }
    }
    if (pBest->m_oParts.Size() == 0) {
        pBest->Unk7F01A084();
    } else {
        for (T2DList<ASoundVoicePart>::Iterator it = pBest->m_oParts.Begin(); it != pBest->m_oParts.End(); ++it) {
            if (it->m_iChannel != -1) {
                if (pBest->m_pSound->m_uiFlags & 0x10)
                    Unk7F01A3E8(pBest, 1);
                else
                    Unk7F01A3E8(pBest, 0);
                Unk7F01A3E8(pBest, 2);
                Unk7F01A3E8(pBest, 3);
                Unk7F01A3E8(pBest, 4);
                Unk7F01A3E8(pBest, 6);
                Unk7F01A3E8(pBest, 7);
                Unk7F019908(pBest, it);
            }
        }
    }
    return iChannel;
}

TINT ASoundManager::Unk7F019154()
{
    TINT iLast = m_iLastVoice;
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    TINT i = iLast + 1;
    while (TTRUE) {
        if (i == 128)
            i = 0;
        if (i == iLast) {
            i = -1;
            break;
        }
        if (!(pVoices[i].m_fUnk14 > 0.0f) && Unk7F018168(i) != 1)
            break;
        i++;
    }
    if (i != -1)
        m_iLastVoice = i;
    return i;
}

// Plays a sample on a new part; a track's last sample queues the track's next
// one.
void ASoundManager::Unk7F0191F0(ASoundCommand *a_pCommand)
{
    ASoundVoice *pVoice = a_pCommand->m_pVoice;
    ASoundDef *pSound = pVoice->m_pSound;
    if (pSound && m_oPartPool.HasFreeObjects()) {
        ASoundVoicePart *pPart = m_oPartPool.New<ASoundVoicePart>();
        pVoice->m_iUnk48++;
        pVoice->m_oParts.PushBack(pPart);
        pPart->m_iSample = a_pCommand->m_iSample;
        pPart->m_fVolume = a_pCommand->m_vValue.x * pVoice->m_fVolume;
        TMath::Clip(pPart->m_fVolume, 0.0f, 1.0f);
        pPart->m_iUnk10 = a_pCommand->m_iUnk10;
        TINT iBank = pSound->m_pBanks[pPart->m_iSample];
        TINT iSample = pSound->m_pSamples[pPart->m_iSample];
        pPart->m_iFrequency = (TFLOAT)Unk7F01B350(pSound, pPart) * a_pCommand->m_vValue.y;
        TINT iHandle = ASoundBank::Find(iBank)->GetRawHandle(iSample);
        TUINT uiMode = fn_7F1B316C(iHandle);
        CheckFMODError();
        if (pPart->m_iUnk10 & 2) {
            uiMode |= 2;
            uiMode &= ~1;
        } else {
            uiMode |= 1;
            uiMode &= ~2;
        }
        if (pPart->m_iUnk10 & 4)
            uiMode |= 0x1000;
        else
            uiMode |= 0x80000;
        fn_7F1B28B4(iHandle, uiMode);
        CheckFMODError();
        pPart->m_iChannel = fn_7F1AF2F8(-1, iHandle, TNULL, TTRUE);
        CheckFMODError();
        if (pPart->m_iChannel != -1) {
            TINT iVolume;
            if (m_iMute == 1)
                iVolume = 0;
            else
                iVolume = pPart->m_fVolume * 255.0f;
            fn_7F1AF79C(pPart->m_iChannel, iVolume);
            fn_7F1AF628(pPart->m_iChannel, pPart->m_iFrequency);
            TUINT8 uiPriority = pSound->m_iPriority > 128 ? 128 : pSound->m_iPriority;
            fn_7F1B0208(pPart->m_iChannel, uiPriority);
            if (pPart->m_iUnk10 & 4) {
                TVector3 vPosition;
                ToFMODVector(vPosition, pVoice->m_vPosition);
                fn_7F1B080C(pPart->m_iChannel, pSound->m_fMinDistance, 10000.0f);
                fn_7F1AE3A8(pPart->m_iChannel, &vPosition.x, TNULL);
            }
            if (pPart->m_iUnk10 & 1) {
                if (pVoice->m_oUnk54.IsLinked() == TTRUE)
                    pVoice->m_oUnk54.Remove();
            } else {
                fn_7F1B0070(pPart->m_iChannel, TFALSE);
            }
            for (T2DList<ASoundCallback>::Iterator it = pVoice->m_aCallbacks[0].Begin(); it != pVoice->m_aCallbacks[0].End(); ++it)
                it->m_pfnCallback(TNULL, pVoice - m_oVoices.m_aVoices, it->m_pData);
            if (a_pCommand->m_iUnk2C != -1) {
                TINT *pLoops = pVoice->m_oLoops.m_aItems;
                TINT iLoops = pLoops[a_pCommand->m_iUnk2C];
                if (iLoops == -1) {
                    TINT iFirst = 0;
                    for (TINT i = 0; i < a_pCommand->m_iUnk2C; i++)
                        iFirst += pSound->m_pTrackCounts[i];
                    TINT iEnd = iFirst + pSound->m_pTrackCounts[a_pCommand->m_iUnk2C];
                    for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
                        if (!fn_7F1B0780(it->m_iChannel)) {
                            ASoundVoicePart *pDone = it;
                            T2DList<ASoundVoicePart>::Iterator itErase(pDone);
                            it = pVoice->m_oParts.Erase(itErase);
                            m_oPartPool.Delete(pDone);
                        }
                    }
                    Unk7F01A654(pVoice, a_pCommand->m_iUnk2C, iFirst, iEnd, a_pCommand->m_iUnk10, 0.1f, 0);
                } else if (iLoops > 0) {
                    pLoops[a_pCommand->m_iUnk2C] = iLoops - 1;
                    TINT iFirst = 0;
                    for (TINT i = 0; i < a_pCommand->m_iUnk2C; i++)
                        iFirst += pSound->m_pTrackCounts[i];
                    Unk7F01A654(pVoice, a_pCommand->m_iUnk2C, iFirst, iFirst + pSound->m_pTrackCounts[a_pCommand->m_iUnk2C], a_pCommand->m_iUnk10, -1.0f, 0);
                }
            }
        } else {
            pVoice->Unk7F01A084();
        }
    }
}

// Starts a streamed part of the command's voice: the stream is opened later.
void ASoundManager::Unk7F019748(ASoundCommand *a_pCommand)
{
    ASoundVoice *pVoice = a_pCommand->m_pVoice;
    ASoundDef *pSound = pVoice->m_pSound;
    if (pSound && m_oPartPool.HasFreeObjects()) {
        ASoundVoicePart *pPart = m_oPartPool.New<ASoundVoicePart>();
        pVoice->m_iUnk48++;
        pVoice->m_oParts.PushBack(pPart);
        pPart->m_iSample = a_pCommand->m_iSample;
        pPart->m_fVolume = a_pCommand->m_vValue.x * pVoice->m_fVolume;
        TMath::Clip(pPart->m_fVolume, 0.0f, 1.0f);
        pPart->m_iFrequency = Unk7F01B350(pSound, pPart);
        pPart->m_iUnk10 = a_pCommand->m_iUnk10 & ~0x20;
        if (m_oStreamPool.HasFreeObjects()) {
            ASoundStream *pStream = m_oStreamPool.New<ASoundStream>();
            pPart->m_iChannel = -1;
            pStream->m_pPart = pPart;
            pStream->m_pVoice = pVoice;
            m_oStreams.PushBack(pStream);
        }
    }
}

void ASoundManager::Unk7F0198E0(ASoundCommand *a_pCommand)
{
    Unk7F019908(a_pCommand->m_pVoice, a_pCommand->m_pPart);
}

void ASoundManager::Unk7F019908(ASoundVoice *a_pVoice, ASoundVoicePart *a_pPart)
{
    ASoundDef *pSound = a_pVoice->m_pSound;
    if (pSound == TNULL)
        return;
    fn_7F1AF50C(a_pPart->m_iChannel);
    TINT iBank = pSound->m_pBanks[a_pPart->m_iSample];
    TINT iSample = pSound->m_pSamples[a_pPart->m_iSample];
    ASoundBank::Find(iBank)->Release(iSample);
    a_pVoice->m_iUnk48--;
    a_pPart->Remove();
    m_oPartPool.Delete(a_pPart);
}

void ASoundManager::Unk7F0199B8(ASoundCommand *a_pCommand)
{
    ASoundVoice *pVoice = a_pCommand->m_pVoice;
    if (pVoice->m_pSound == TNULL)
        return;
    ASoundVoicePart *pPart = a_pCommand->m_pPart;
    Unk7F0176F8(pVoice, pPart->GetSample(), a_pCommand->m_vValue.x, pPart);
}

void ASoundManager::Unk7F019A00(ASoundCommand *a_pCommand)
{
    ASoundVoice *pVoice = a_pCommand->m_pVoice;
    if (pVoice->m_pSound == TNULL)
        return;
    Unk7F0178E8(pVoice, a_pCommand->m_vValue.x, a_pCommand->m_pPart);
}

void ASoundManager::Unk7F019A3C(ASoundCommand *a_pCommand)
{
    if (a_pCommand->m_pVoice->m_pSound == TNULL)
        return;
    Unk7F017B04(a_pCommand->m_pVoice, a_pCommand->m_vValue, a_pCommand->m_pPart);
}

// FMOD's file functions, over the SDK's DVD library.
struct ASoundFile {
    DVDFileInfo m_oInfo; // 0x0
    TUINT m_uiPosition;  // 0x3C
};

#define SOUND_FILE "Z:/Nicktoons06/Source/Sound/ASoundManager.cpp"

// A buffer for the last block of a file.
extern void *lbl_801357B4;

// Reads a_iSize bytes from the file's position.
extern "C" TINT fn_7F1AB5C8(ASoundFile *a_pFile, void *a_pBuffer, TINT a_iSize, TINT a_iPosition);

void *fn_7F019A78(const TCHAR *a_szName, const TCHAR *a_szMode) __asm__("fn_7F019A78");
TINT fn_7F019B48(void *a_pFile) __asm__("fn_7F019B48");
TINT fn_7F019BA4(void *a_pBuffer, TINT a_iSize, TINT a_iCount, void *a_pFile) __asm__("fn_7F019BA4");
TINT fn_7F019CC4(void *a_pFile, TINT a_iOffset, TINT a_iOrigin) __asm__("fn_7F019CC4");
TINT fn_7F019D24(void *a_pFile) __asm__("fn_7F019D24");
void fn_7F01B6A0() __asm__("fn_7F01B6A0");

void *fn_7F019A78(const TCHAR *a_szName, const TCHAR *a_szMode)
{
    if (g_bSoundFilesOff)
        return TNULL;
    ASoundFile *pFile = (ASoundFile *)fn_7F1AB08C(TNULL, sizeof(ASoundFile), SOUND_FILE, 3276);
    if (pFile == TNULL)
        return TNULL;
    if (strchr(a_szMode, 'r') == TNULL) {
        fn_7F1AAFD0(TNULL, pFile, SOUND_FILE, 3284);
        return TNULL;
    }
    if (!DVDOpen(a_szName, &pFile->m_oInfo)) {
        fn_80007DB0("FMOD : ERROR - failed to open %s!\n", a_szName);
        fn_7F1AAFD0(TNULL, pFile, SOUND_FILE, 3292);
        return TNULL;
    }
    pFile->m_uiPosition = 0;
    return pFile;
}

TINT fn_7F019B48(void *a_pFile)
{
    if (g_bSoundFilesOff)
        return 0;
    DVDClose(&((ASoundFile *)a_pFile)->m_oInfo);
    fn_7F1AAFD0(TNULL, a_pFile, SOUND_FILE, 3317);
    return 1;
}

TINT fn_7F019BA4(void *a_pBuffer, TINT a_iSize, TINT a_iCount, void *a_pFile)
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
    TINT iRead = fn_7F1AB5C8(pFile, a_pBuffer, iSize, uiPosition);
    if (iRead < 0)
        return -1;
    pFile->m_uiPosition += iRead;
    if (iTail != 0) {
        if (lbl_801357B4 == TNULL) {
            lbl_801357B4 = fn_7F1AADE4(TNULL, 0x20, SOUND_FILE, 3379);
            if (lbl_801357B4 == TNULL)
                return -1;
        }
        if (fn_7F1AB5C8(pFile, lbl_801357B4, 0x20, pFile->m_uiPosition) < 0)
            return -1;
        memcpy((TUINT8 *)a_pBuffer + iRead, (TUINT8 *)lbl_801357B4, iTail);
        pFile->m_uiPosition += iTail;
        return iRead + iTail;
    }
    return iRead;
}

TINT fn_7F019CC4(void *a_pFile, TINT a_iOffset, TINT a_iOrigin)
{
    ASoundFile *pFile = (ASoundFile *)a_pFile;
    if (g_bSoundFilesOff)
        return -1;
    TINT iPosition = 0;
    TINT iLength = pFile->m_oInfo.length;
    switch (a_iOrigin) {
    case 0:
        iPosition = a_iOffset;
        break;
    case 1:
        iPosition = pFile->m_uiPosition + a_iOffset;
        break;
    case 2:
        iPosition = iLength + a_iOffset;
        break;
    }
    if (iPosition >= 0)
        pFile->m_uiPosition = iPosition;
    return iPosition;
}

TINT fn_7F019D24(void *a_pFile)
{
    if (g_bSoundFilesOff)
        return -1;
    return ((ASoundFile *)a_pFile)->m_uiPosition;
}

// Sets FMOD up with its buffers. The result goes through a local: with a plain
// `if (...) { ...; return TTRUE; } return TFALSE;` the scheduler puts the TFALSE
// block first.
TBOOL ASoundManager::Unk7F019D40()
{
    m_iUnk7F18 = 0x800000;
    m_iUnk7F1C = fn_80028568(0x800000);
    fn_7F1B11F4(m_iUnk7F1C, m_iUnk7F18);
    m_iUnk7F20 = 0xCA800;
    m_pUnk7F24 = TMalloc(0xCA800, TNULL, TNULL, -1);
    fn_7F1AA99C(m_pUnk7F24, m_iUnk7F20, 0, 0, 0);
    TINT iInit = fn_7F1AD498(0x7D1C, 0, 0);
    TBOOL bResult = TFALSE;
    if (iInit != 0) {
        fn_7F1B1134(-3, 0xFF, 0xFF);
        fn_7F1B122C(0);
        fn_7F1B7A1C(3000);
        fn_7F1AE28C(1.0f);
        fn_7F1AE31C(1.0f);
        fn_7F1AE22C(1.0f);
        bResult = TTRUE;
    }
    return bResult;
}

void ASoundManager::Unk7F019E24(TINT a_iMode)
{
    m_iSpeakerMode = a_iMode;
    fn_7F1ADF20(a_iMode);
    if (a_iMode == 2)
        fn_80019568(0);
    else
        fn_80019568(1);
}

void ASoundManager::Unk7F019E74()
{
    fn_7F1ADBA4();
    TFree(m_pUnk7F24);
    fn_800285D0(0);
}

ASoundCommand::ASoundCommand()
    : m_iType(0), m_fEndTime(0.0f), m_iUnk10(0), m_pVoice(TNULL), m_iSample(-1), m_pPart(TNULL), m_iUnk2C(-1)
{
}

ASoundCommand::~ASoundCommand()
{
}

ASoundVoice::ASoundVoice()
    : m_iUnk8(0), m_iUnkC(0), m_iUnk10(0), m_fUnk14(-1.0f), m_pSound(TNULL), m_fUnk1C(-1.0f), m_iUnk20(-1),
      m_vPosition(TVector4::VEC_ZERO), m_fVolume(1.0f), m_fPitch(1.0f), m_iUnk48(0)
{
}

ASoundVoice::~ASoundVoice()
{
}

void ASoundVoice::Unk7F01A084()
{
    T2DList<ASoundCallback> *pEndCallbacks = &m_aCallbacks[1];
    for (T2DList<ASoundCallback>::Iterator it = pEndCallbacks->Begin(); it != pEndCallbacks->End(); ++it)
        it->m_pfnCallback((void *)1, this - ASoundManager::ms_pSingleton->m_oVoices.m_aVoices, it->m_pData);
    m_iUnk8 = 0;
    m_fUnk14 = -1.0f;
    m_fUnk1C = -1.0f;
    m_iUnkC = 0;
    m_iUnk10 = 0;
    for (T2DList<ASoundVoicePart>::Iterator it2 = m_oParts.Begin(); it2 != m_oParts.End(); ++it2) {
        TINT iBank = m_pSound->m_pBanks[it2->m_iSample];
        TINT iSample = m_pSound->m_pSamples[it2->m_iSample];
        ASoundBank::Find(iBank)->Release(iSample);
    }
    m_pSound = TNULL;
    m_oUnk54.m_pCommands->DeleteAll(&ASoundManager::ms_pSingleton->m_oCommandPool);
    if (m_oUnk54.IsLinked() == TTRUE)
        m_oUnk54.Remove();
    T2DList<ASoundCallback> *pCallbacks = m_aCallbacks;
    for (TINT i = 0; i < 2; i++)
        pCallbacks[i].DeleteAll(&ASoundManager::ms_pSingleton->m_oCallbackPool);
    m_iUnk48 = 0;
    m_oParts.DeleteAll(&ASoundManager::ms_pSingleton->m_oPartPool);
    m_oPlayed.Clear();
    if (IsLinked() == TTRUE)
        Remove();
}

TBOOL ASoundManager::Unk7F01A298(TINT a_iVoice)
{
    if (a_iVoice != -1) {
        ASoundVoice *pVoice = GetVoice(a_iVoice);
        if (pVoice->m_iUnk8 && pVoice->m_pSound) {
            if (!(pVoice->m_pSound->m_uiFlags & 0x20))
                return TFALSE;
            if (Unk7F018168(a_iVoice) == 1 || Unk7F01A3A8(a_iVoice) == 1 || Unk7F01A3C8(a_iVoice) == 1)
                return TTRUE;
            for (T2DList<ASoundVoicePart>::Iterator it = pVoice->m_oParts.Begin(); it != pVoice->m_oParts.End(); ++it) {
                if (it->m_iChannel != -1)
                    return TTRUE;
            }
        }
    }
    return TFALSE;
}

TINT ASoundManager::Unk7F01A3A8(TINT a_iVoice)
{
    if (a_iVoice == -1)
        return 0;
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    return pVoices[a_iVoice].m_iUnkC;
}

TINT ASoundManager::Unk7F01A3C8(TINT a_iVoice)
{
    if (a_iVoice == -1)
        return 0;
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    return pVoices[a_iVoice].m_iUnk10;
}

void ASoundManager::Unk7F01A3E8(ASoundVoice *a_pVoice, TINT a_iType)
{
    T2DList<ASoundCommand>::Iterator it, itEnd;
    it = a_pVoice->m_oUnk54.m_pCommands->Begin();
    itEnd = a_pVoice->m_oUnk54.m_pCommands->End();
    for (T2DList<ASoundCommand>::Iterator itCur = it; itCur != itEnd;) {
        ASoundCommand *pCommand = itCur;
        if (pCommand->m_iType == a_iType) {
            T2DList<ASoundCommand>::Iterator itErase(pCommand);
            itCur = a_pVoice->m_oUnk54.m_pCommands->Erase(itErase);
            m_oCommandPool.Delete(pCommand);
        } else {
            ++itCur;
        }
    }
}

void ASoundManager::Unk7F01A4E4(ASoundVoice *a_pVoice, TINT a_iType, TFLOAT a_fValue)
{
    T2DList<ASoundCommand>::Iterator it, itEnd;
    it = a_pVoice->m_oUnk54.m_pCommands->Begin();
    itEnd = a_pVoice->m_oUnk54.m_pCommands->End();
    for (T2DList<ASoundCommand>::Iterator itCur = it; itCur != itEnd; ++itCur) {
        if (itCur->m_iType == a_iType)
            itCur->m_vValue.x = a_fValue;
    }
}

void ASoundManager::Unk7F01A5A0(ASoundVoice *a_pVoice, TFLOAT a_fTime)
{
    T2DList<ASoundCommand>::Iterator it, itEnd;
    it = a_pVoice->m_oUnk54.m_pCommands->Begin();
    itEnd = a_pVoice->m_oUnk54.m_pCommands->End();
    for (T2DList<ASoundCommand>::Iterator itCur = it; itCur != itEnd; ++itCur)
        itCur->m_fEndTime += a_fTime;
}

// Queues the samples a_iStart..a_iEnd - 1 of track a_iTrack on a_pVoice: flag 8
// picks one of them, else each plays (flag 0x10: streamed, 0x80: picked by
// weight). a_fDelay (-1: none) delays them.
void ASoundManager::Unk7F01A654(ASoundVoice *a_pVoice, TINT a_iTrack, TINT a_iStart, TINT a_iEnd, TUINT32 a_uiFlags,
                                TFLOAT a_fDelay, TINT a_iUnk)
{
    ASoundDef *pSound = a_pVoice->m_pSound;
    TINT iLoop = pSound->m_pTrackLoops[a_iTrack];
    if (iLoop > 0 || iLoop == -1)
        a_uiFlags &= ~2;
    TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
    if (a_uiFlags & 8) {
        TINT iSample;
        if ((a_uiFlags & 0x80) && pSound->m_pTrackCounts[a_iTrack] > 1)
            iSample = pSound->Unk7F015294(a_iTrack, a_iStart, a_iEnd);
        else
            iSample = pRandom->GetInt(a_iEnd - a_iStart) + a_iStart;
        if ((a_uiFlags & 0x10) && a_pVoice->m_iUnkA4 != -1) {
            if (a_pVoice->m_iUnkA8 == -1)
                iSample = a_iStart;
            else
                iSample = pSound->Unk7F0150A8(a_pVoice->m_iUnkA8);
        }
        ASoundVoice *pVoice = GetVoice(a_pVoice - m_oVoices.m_aVoices);
        if (pVoice->m_pSound->m_pTrackModes[a_iTrack] != -1)
            iSample = pSound->Unk7F014F0C(a_iTrack, a_uiFlags, pVoice->m_oPlayed, a_iStart, a_iEnd);
        if (iSample == -1)
            iSample = a_iStart;
        TFLOAT fVolume = pSound->m_pVolumes[iSample] *
                         pRandom->GetFloatMinMax(pSound->m_pVolumeRanges[iSample * 2], pSound->m_pVolumeRanges[iSample * 2 + 1]);
        TMath::Clip(fVolume, 0.0f, 1.0f);
        TFLOAT fPitch = pRandom->GetFloatMinMax(pSound->m_pPitchRanges[iSample * 2], pSound->m_pPitchRanges[iSample * 2 + 1]);
        TFLOAT fGroupVolume = fVolume * m_aGroups[pSound->m_iGroup].m_fVolume;
        TFLOAT fDelay = 0.0f;
        if (!(a_uiFlags & 0x10) && a_pVoice->m_iUnkA4 == -1) {
            TFLOAT fVarDelay = pSound->m_pVarDelays[iSample];
            fDelay = fVarDelay * pRandom->GetFloat();
        }
        TFLOAT fStart = pSound->m_pStarts[iSample] + fDelay;
        ASoundBankSoundDef oSound = m_oData.m_pBanks->m_pBanks[pSound->m_pBanks[iSample]].m_pSounds[pSound->m_pSamples[iSample]];
        TINT iSampleArg = iSample;
        if (a_fDelay != -1.0f || !a_iUnk) {
            fStart += a_fDelay;
            if (!a_iUnk) {
                if (!(fStart >= 0.0f))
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
        Unk7F018694(iStream, fStart, a_pVoice, iSampleArg, vParams, TNULL, a_uiFlags, a_iTrack);
    } else {
        if (pSound->m_pTrackCounts[a_iTrack] > 1 && !(a_uiFlags & 0x10))
            return;
        ASoundVoice *pVoice = GetVoice(a_pVoice - m_oVoices.m_aVoices);
        if (pVoice->m_pSound->m_pTrackModes[a_iTrack] != -1) {
            TINT iSample = pSound->Unk7F014F0C(a_iTrack, a_uiFlags, pVoice->m_oPlayed, a_iStart, a_iEnd);
            if (iSample == -1)
                iSample = a_iStart;
            Unk7F01ABD8(a_pVoice, iSample, a_iTrack, a_iStart, a_iEnd, a_uiFlags, a_fDelay, a_iUnk);
        } else if (a_uiFlags & 0x10) {
            TINT iSample;
            if ((a_uiFlags & 0x80) && pSound->m_pTrackCounts[a_iTrack] > 1)
                iSample = pSound->Unk7F015294(a_iTrack, a_iStart, a_iEnd);
            else
                iSample = pRandom->GetInt(a_iEnd - a_iStart) + a_iStart;
            Unk7F01ABD8(a_pVoice, iSample, a_iTrack, a_iStart, a_iEnd, a_uiFlags, a_fDelay, a_iUnk);
        } else {
            for (TINT i = a_iStart; i < a_iEnd; i++)
                Unk7F01ABD8(a_pVoice, i, a_iTrack, a_iStart, a_iEnd, a_uiFlags, a_fDelay, a_iUnk);
        }
    }
}

// Queues one sample. With a timed start (a_iUnk 0), it starts after the
// previous one in the range (streamed) or the longest one in it.
void ASoundManager::Unk7F01ABD8(ASoundVoice *a_pVoice, TINT a_iSample, TINT a_iTrack, TINT a_iStart, TINT a_iEnd,
                                TUINT32 a_uiFlags, TFLOAT a_fDelay, TINT a_iUnk)
{
    TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
    ASoundDef *pSound = a_pVoice->m_pSound;
    TFLOAT fVolume = pSound->m_pVolumes[a_iSample] *
                     pRandom->GetFloatMinMax(pSound->m_pVolumeRanges[a_iSample * 2], pSound->m_pVolumeRanges[a_iSample * 2 + 1]);
    TMath::Clip(fVolume, 0.0f, 1.0f);
    TFLOAT fPitch = pRandom->GetFloatMinMax(pSound->m_pPitchRanges[a_iSample * 2], pSound->m_pPitchRanges[a_iSample * 2 + 1]);
    TVector3 vParams;
    vParams.x = fVolume * m_aGroups[pSound->m_iGroup].m_fVolume;
    vParams.y = fPitch;
    vParams.z = 0.0f;
    TFLOAT fVarDelay = pSound->m_pVarDelays[a_iSample];
    TFLOAT fStart = pSound->m_pStarts[a_iSample] + fVarDelay * pRandom->GetFloat();
    ASoundBankDef *pBank = &m_oData.m_pBanks->m_pBanks[pSound->m_pBanks[a_iSample]];
    TINT iSample = a_iSample;
    if (a_fDelay != -1.0f || !a_iUnk) {
        fStart += a_fDelay;
        if (!a_iUnk) {
            if (!(fStart >= 0.0f))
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
                    if (!(fLength >= fSampleLength))
                        fLength = fSampleLength;
                }
            }
            fStart += fLength;
        }
    }
    TINT iStream = 0;
    if (a_uiFlags & 0x10)
        iStream = 1;
    Unk7F018694(iStream, fStart, a_pVoice, iSample, vParams, TNULL, a_uiFlags, a_iTrack);
}

void ASoundManager::Unk7F01AF7C(TINT a_iUnk)
{
    fn_7F1AD3CC(a_iUnk);
}

TINT ASoundManager::Unk7F01AFA0(TINT a_iSound)
{
    if (a_iSound == -1)
        return -1;
    TSoundExtra oExtra;
    oExtra.m_i0 = 1;
    oExtra.SetUnk3(0x12);
    return Unk7F016E84(a_iSound, oExtra);
}

TINT ASoundManager::Unk7F01B024(TINT a_iSound)
{
    if (a_iSound == -1)
        return -1;
    TSoundExtra oExtra;
    oExtra.m_i0 = 1;
    oExtra.SetUnk3(0x11);
    return Unk7F016E84(a_iSound, oExtra);
}

TINT ASoundManager::Unk7F01B0A8(TINT a_iSound, TINT a_i1, TINT a_i2)
{
    if (a_iSound == -1)
        return -1;
    TSoundExtra oExtra;
    oExtra.m_i0 = 1;
    oExtra.SetUnk1(a_i1);
    oExtra.SetUnk2(a_i2);
    return Unk7F016E84(a_iSound, oExtra);
}

TINT ASoundManager::Unk7F01B12C(TINT a_iVoice)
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
        if (!(pSound->m_uiFlags & 0x10) || it->m_iChannel == -1)
            return -1;
        TINT iBank = pSound->m_pBanks[it->m_iSample];
        TINT iSample = pSound->m_pSamples[it->m_iSample];
        iTime = fn_7F1B767C(ASoundBank::Find(iBank)->LoadHandle(iSample, 0));
    }
    return iTime;
}

TINT ASoundManager::Unk7F01B220(TINT a_iVoice)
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

TFLOAT ASoundManager::Unk7F01B2E8()
{
    m_oTimer.Update();
    m_fTime += m_oTimer.GetDelta();
    return m_fTime;
}

TFLOAT ASoundManager::Unk7F01B32C(TINT a_iSound)
{
    return m_oData.Unk7F014E48(a_iSound);
}

TINT ASoundManager::Unk7F01B350(ASoundDef *a_pSound, ASoundVoicePart *a_pPart)
{
    return m_oData.m_pBanks->m_pBanks[a_pSound->m_pBanks[a_pPart->m_iSample]].m_pSounds[a_pSound->m_pSamples[a_pPart->m_iSample]].m_iFrequency;
}

TBOOL ASoundManager::Unk7F01B38C(TINT a_iLevel)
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

TBOOL ASoundManager::Unk7F01B3C4()
{
    return Unk7F01B3E8(m_iLevel);
}

TBOOL ASoundManager::Unk7F01B3E8(TINT a_iLevel)
{
    if (a_iLevel == -1)
        return TFALSE;
    ASoundLevelDef *pLevel = &m_oData.m_pLevels->m_pLevels[a_iLevel];
    for (TINT i = 0; i < pLevel->m_iNumBanks; i++) {
        ASoundBank *pBank = ASoundBank::Find(pLevel->m_pBankNames[i]);
        if (pLevel->m_pBankTypes[i] == 1)
            lbl_801350C0->Unk7F0133DC(1);
        else if (pBank->UnloadSounds() != 0)
            return TFALSE;
    }
    return TTRUE;
}

void ASoundManager::Unk7F01B4A4(TINT a_iUnk1, TINT a_iUnk2)
{
    m_oReverb.Unk7F01C68C(a_iUnk1, a_iUnk2);
}

void ASoundManager::Unk7F01B4C8()
{
    ASoundLevelDef *pLevel = &m_oData.m_pLevels->m_pLevels[m_iLoadLevel];
    ASoundBank *pBank = ASoundBank::Find(pLevel->m_pBankNames[m_iLoadBank]);
    if (pLevel->m_pBankTypes[m_iLoadBank] == 1) {
        TString8 strPath = pBank->GetPath();
        strPath.Concat(".");
        strPath.Concat(pBank->m_strExtension.GetBuffer());
        TUnk801350C0 *pSpeech = lbl_801350C0;
        if (m_iLoadState == 1) {
            pSpeech->Unk7F013330(strPath.GetBuffer());
            m_iLoadState = 2;
        } else {
            pSpeech->Unk7F013064();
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
        pBank->Unk7F020064();
        if (pBank->m_iUnk00 != 1) {
            m_iLoadState = 1;
            m_iLoadBank++;
        }
    }
    if (m_iLoadBank >= pLevel->m_iNumBanks) {
        m_iLoadState = 0;
        m_bLoaded = TTRUE;
    }
}

void fn_7F01B6A0()
{
    g_bSoundFilesOff = TTRUE;
}
