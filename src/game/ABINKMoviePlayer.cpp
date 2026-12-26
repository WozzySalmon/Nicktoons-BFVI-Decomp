// The Bink movie player (OpenBarnyard's and Unite's ABINKMoviePlayer). The
// Bink functions are RAD's library, called by address. A movie goes straight
// into the picture that is shown next, or onto a texture that Render draws.
#include <new>
#include "dolphin/gxenum.h"
#include "toshi/TTextureNames.h"
#include "game/ABINKMoviePlayer.h"
#include "game/GXDraw.h"
#include "game/PoolBlocks.h"
#include "game/AGUIPicture.h"
#include "game/ASubtitleManager.h"
#include "toshi/TTextureFactoryHAL.h"
#include "toshi/TLoadingCallback.h"
#include "toshi/TGFX_GC.h"
#include "game/AGUIManager.h"
#include "toshi/TResetMonitor.h"
#include "toshi/TFile.h"
#include "toshi/TString8.h"
#include "toshi/TUtil.h"
#include "string.h"

extern "C" {
// RAD's Bink library.
void BinkSetMemory(void *(*a_pAlloc)(TUINT), void (*a_pFree)(void *)) __asm__("BinkSetMemory");
TINT BinkSoundUseAX(void *a_pCallbacks) __asm__("BinkSoundUseAX");
TINT BinkSetSoundSystem(TINT (*a_pOpen)(void *), void *a_pParam) __asm__("BinkSetSoundSystem");
HBINK BinkOpen(const TCHAR *a_szName, TUINT32 a_uiFlags) __asm__("BinkOpen");
const TCHAR *BinkGetError() __asm__("BinkGetError");
void BinkSetIOSize(TUINT32 a_uiSize) __asm__("BinkSetIOSize");
void BinkSetSoundTrack(TUINT32 a_uiTotalTracks, TUINT32 *a_puiTrackIDs) __asm__("BinkSetSoundTrack");
void BinkClose(HBINK a_hBink) __asm__("BinkClose");
TINT BinkDoFrame(HBINK a_hBink) __asm__("BinkDoFrame");
TINT BinkCopyToBuffer(HBINK a_hBink, void *a_pDest, TINT a_iDestPitch, TUINT32 a_uiDestHeight, TUINT32 a_uiDestX,
                      TUINT32 a_uiDestY, TUINT32 a_uiFlags) __asm__("BinkCopyToBuffer");
TINT BinkCopyToBufferRect(HBINK a_hBink, void *a_pDest, TINT a_iDestPitch, TUINT32 a_uiDestHeight, TUINT32 a_uiDestX,
                          TUINT32 a_uiDestY, TUINT32 a_uiSrcX, TUINT32 a_uiSrcY, TUINT32 a_uiSrcW, TUINT32 a_uiSrcH,
                          TUINT32 a_uiFlags) __asm__("BinkCopyToBufferRect");
void BinkNextFrame(HBINK a_hBink) __asm__("BinkNextFrame");
TINT BinkWait(HBINK a_hBink) __asm__("BinkWait");
TINT BinkPause(HBINK a_hBink, TINT a_iPause) __asm__("BinkPause");
void BinkGoto(HBINK a_hBink, TUINT32 a_uiFrame, TINT a_iFlags) __asm__("BinkGoto");
void BinkSetVolume(HBINK a_hBink, TUINT32 a_uiTrackID, TINT a_iVolume) __asm__("BinkSetVolume");
void BinkSetSoundOnOff(HBINK a_hBink, TINT a_iOnOff) __asm__("BinkSetSoundOnOff");

TINT sprintf(TCHAR *a_szBuffer, const TCHAR *a_szFormat, ...) __asm__("fn_80007FF0");

// Nintendo's SDK. Bink's sound memory; then the data cache, GX and the
// matrices.
void *ARAlloc(TUINT a_uiSize);
void ARFree(TUINT *a_puiLength);
void GXInvalidateTexAll();
void GXSetDispCopySrc(TUINT16 a_uiX, TUINT16 a_uiY, TUINT16 a_uiWidth, TUINT16 a_uiHeight);
void GXSetDispCopyDst(TUINT16 a_uiWidth, TUINT16 a_uiHeight);
}


void *BinkAlloc(TUINT a_uiSize);
void BinkFree(void *a_pMem);
void *BinkSoundAlloc(TUINT a_uiSize);
void BinkSoundFree(void *a_pMem);

// The height of the movie's picture: less when subtitles are shown below it.
enum { MOVIE_WIDTH = 640, MOVIE_HEIGHT = 448, MOVIE_HEIGHT_SUBTITLES = 380 };

// The first power of two that isn't smaller (by the exponent of a float).
static inline TUINT NextPowerOfTwo(TINT a_iValue)
{
    TFLOAT fValue = (TFLOAT)((a_iValue << 1) - 1);
    return 1 << ((*(TINT *)&fValue >> 23) - 127);
}

AMoviePlayer *ABINKMoviePlayer::Create()
{
    return new ABINKMoviePlayer();
}

ABINKMoviePlayer::ABINKMoviePlayer()
{
    m_bIsPlaying = TFALSE;
    m_bIsPaused = TFALSE;
    m_bLoop = TFALSE;
    m_bToTexture = TFALSE;
    m_hBink = TNULL;
    m_iFrame = 0;
    m_uiTrack = 0;
    m_eFlags = 0;
    m_fVolume = 1.0f;
    m_pMemBlock = TNULL;
    m_iStartFrame = -1;
    TUtil::MemSet(m_szMovieName, 0, sizeof(m_szMovieName));
    m_pMemBlock = TMemory::GetSingleton()->CreateMemBlock(0x15E000, "MoviePlayer", TNULL, 0);
    m_pElement = new (g_apPoolBlocks[0]) AGUIPicture();
    m_pElement->Create(640.0f, 480.0f);
    m_pElement->SetColour(0xFF);
    m_pElement->SetGroups(0x10);
}

ABINKMoviePlayer::~ABINKMoviePlayer()
{
    TMemory::GetSingleton()->DestroyMemBlock(m_pMemBlock);
    if (m_pElement)
        delete m_pElement;
}

void ABINKMoviePlayer::OnCreate()
{
    BinkSetMemory(BinkAlloc, BinkFree);
    m_apSoundFuncs[0] = (void *)BinkSoundAlloc;
    m_apSoundFuncs[1] = (void *)BinkSoundFree;
    BinkSetSoundSystem(BinkSoundUseAX, m_apSoundFuncs);
    AMoviePlayer::OnCreate();
}

void ABINKMoviePlayer::OnDestroy()
{
    if (IsMoviePlaying() == TTRUE)
        CloseMovie();
    AMoviePlayer::OnDestroy();
}

TBOOL ABINKMoviePlayer::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (IsMoviePlaying() == TTRUE && IsMoviePaused() == TFALSE) {
        if (m_bLoop == TTRUE && m_iFrame == m_hBink->Frames)
            ThrowEvent(TTRUE);

        if (m_bLoop == TFALSE && m_iFrame == m_hBink->Frames) {
            CloseMovie();
            ThrowEvent(TFALSE);
        } else if (BinkWait(m_hBink) == 0 && m_bIsHidden == TFALSE) {
            BinkDoFrame(m_hBink);
            m_iFrame++;
            if (m_bLoop == TTRUE || m_iFrame < m_hBink->Frames)
                BinkNextFrame(m_hBink);
        }
    }
    return AMoviePlayer::OnUpdate(a_fDeltaTime);
}

void ABINKMoviePlayer::Render(TFLOAT a_fDeltaTime)
{
    if (IsMoviePlaying() == TTRUE && m_bToTexture == TFALSE) {
        TINT iHeight = ASubtitleManager::ms_pSingleton->HasSubtitles() ? MOVIE_HEIGHT_SUBTITLES : MOVIE_HEIGHT;
        BinkCopyToBufferRect(m_hBink, g_oVideoState.m_pFrameBuffer, MOVIE_WIDTH * 2, MOVIE_HEIGHT, 0, 0, 0, 0, MOVIE_WIDTH, iHeight, 0x8000000D);
        DCStoreRange(g_oVideoState.m_pFrameBuffer, ((g_oVideoState.m_oMode.fbWidth + 15) & 0xFFF0) * iHeight * 2);
    } else {
        TUINT32 uiColour = 0xFFFFFFFF;
        void *pPixels = m_pTexture->Lock();
        BinkCopyToBuffer(m_hBink, pPixels, m_pTexture->m_auiSize98[0] * 4, m_pTexture->m_auiSize98[1], 0, 0, 0x80000005);
        DCStoreRange(pPixels, m_pTexture->m_auiSize98[0] * m_pTexture->m_auiSize98[1] * 4);
        GXInvalidateTexAll();
        m_pTexture->Unlock();

        TFLOAT fZero = 0.0f;
        TUINT uiWidth = m_pTexture->m_auiSize98[0];
        TUINT uiHeight = m_pTexture->m_auiSize98[1];
        TFLOAT fU = (TFLOAT)m_hBink->Width / (TFLOAT)uiWidth;
        TFLOAT fV = (TFLOAT)m_hBink->Height / (TFLOAT)uiHeight;

        GXSetCullMode(GX_CULL_NONE);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
        GXSetZMode(0, GX_ALWAYS, 0);
        GXSetChanCtrl(GX_COLOR0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
        GXSetChanCtrl(GX_ALPHA0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
        GXSetViewport(1.0f, 1.0f, 640.0f, 448.0f, fZero, 1.0f);

        GXMatrix44 oProjection;
        C_MTXOrtho(&oProjection, fZero, 448.0f, fZero, 640.0f, fZero, -16777215.0f);
        GXSetProjection(&oProjection, GX_ORTHOGRAPHIC);
        GXMatrix oModelView;
        PSMTXIdentity(&oModelView);
        GXLoadNrmMtxImm(&oModelView, GX_PNMTX0);
        GXLoadPosMtxImm(&oModelView, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);

        GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        m_pTexture->Bind(0, 0);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
        GXSetNumChans(1);
        GXSetNumTevStages(1);
        GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_SET);
        GXSetDstAlpha(1, 0);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXInvalidateVtxCache();
        GXBegin(GX_QUADS, GX_VTXFMT1, 4);

        GXPosition3f32(fZero, fZero, fZero);
        GXColor1u32(uiColour);
        GXTexCoord2f32(fZero, fZero);
        GXPosition3f32(640.0f, fZero, fZero);
        GXColor1u32(uiColour);
        GXTexCoord2f32(fU, fZero);
        GXPosition3f32(640.0f, 448.0f, fZero);
        GXColor1u32(uiColour);
        GXTexCoord2f32(fU, fV);
        GXPosition3f32(fZero, 448.0f, fZero);
        GXColor1u32(uiColour);
        GXTexCoord2f32(fZero, fV);

        GXSetZMode(1, GX_LEQUAL, 1);
    }
}

void ABINKMoviePlayer::GoToFrame(TUINT a_uiFrame)
{
    const TString8 &strName = TString8(m_szMovieName, TNULL);
    m_iStartFrame = a_uiFrame;
    PlayMovie(strName.m_pBuffer, m_uiTrack, m_fVolume, m_eFlags);
}

TBOOL ABINKMoviePlayer::PlayMovie(const TCHAR *a_szName, TUINT32 a_uiTrack, TFLOAT a_fVolume, PLAYFLAGS a_eFlags)
{
    m_uiTrack = a_uiTrack;
    m_eFlags = a_eFlags;

    if (IsMoviePlaying() == TTRUE) {
        CloseMovie();
        TUtil::MemSet(m_szMovieName, 0, sizeof(m_szMovieName));
    }

    if (a_szName == TNULL)
        return TFALSE;

    TCHAR szFileName[0x100];
    strcpy(m_szMovieName, a_szName);
    sprintf(szFileName, "Data/Movies/%s.bik", m_szMovieName);
    TLoadingCallback::ms_pInstance->InvokeCallback();
    TResetMonitor::GetSingleton()->ExitOnReset(1);

    TFile *pFile = TFile::Create(TString8(szFileName, TNULL), TFILEMODE_READ);
    if (pFile) {
        TUINT8 aHeader[8];
        pFile->Read(aHeader, sizeof(aHeader));
        TFile::Destroy(pFile);
    }

    if (a_eFlags & PLAYFLAGS_MUTE) {
        BinkSetSoundTrack(0, TNULL);
    } else {
        TUINT32 uiTrack = m_uiTrack;
        BinkSetSoundTrack(1, &uiTrack);
    }

    BinkSetIOSize(0x20000);
    m_hBink = BinkOpen(szFileName, 0x01004000);
    TResetMonitor::GetSingleton()->ExitOnReset(0);

    if (m_hBink == TNULL) {
        BinkGetError();
        return TFALSE;
    }

    if (a_eFlags & PLAYFLAGS_TEXTURE) {
        m_pTexture = g_pTextureFactory->CreateTexture(GX_TF_RGBA8, GX_TL_RGB5A3, NextPowerOfTwo(m_hBink->Width), NextPowerOfTwo(m_hBink->Height), 8, 0, TNULL, TNULL, TNULL);
        m_bToTexture = TTRUE;
    }

    m_fVolume = a_fVolume;
    BinkSetVolume(m_hBink, 0, (TINT)(a_fVolume * 65536.0f));
    m_bLoop = a_eFlags & PLAYFLAGS_LOOP;
    m_bIsPlaying = TTRUE;
    m_bIsHidden = TFALSE;
    m_bIsPaused = TFALSE;

    if (!m_bToTexture) {
        if (ASubtitleManager::ms_pSingleton->HasSubtitles() == TTRUE) {
            GXSetDispCopySrc(0, MOVIE_HEIGHT_SUBTITLES, g_oVideoState.m_oMode.fbWidth, g_oVideoState.m_oMode.efbHeight - MOVIE_HEIGHT_SUBTITLES);
            GXSetDispCopyDst(g_oVideoState.m_oMode.fbWidth, g_oVideoState.m_oMode.efbHeight - MOVIE_HEIGHT_SUBTITLES);
            g_oVideoState.m_iFrameBufferOffset = ((g_oVideoState.m_oMode.fbWidth + 15) & 0xFFF0) * MOVIE_HEIGHT_SUBTITLES * 2;
        } else {
            g_oVideoState.m_bCopiesDisplay = TFALSE;
        }
        AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(m_pElement);
    }

    if (m_iStartFrame != -1) {
        m_iFrame = m_iStartFrame;
        BinkGoto(m_hBink, m_iStartFrame, 0);
    } else {
        m_iFrame = 0;
    }

    BinkDoFrame(m_hBink);
    BinkNextFrame(m_hBink);
    m_iFrame++;
    return TTRUE;
}

void ABINKMoviePlayer::StopMovie()
{
    CloseMovie();
    ThrowEvent(2);
}

void ABINKMoviePlayer::PauseMovie(TBOOL a_bPause)
{
    if (a_bPause != m_bIsPaused) {
        HBINK hBink = m_hBink;
        TBOOL bPause;
        if (a_bPause)
            bPause = TTRUE;
        else
            bPause = TFALSE;
        BinkPause(hBink, bPause);
        m_bIsPaused = a_bPause;
    }
}

void ABINKMoviePlayer::SoundOff()
{
    if (m_hBink)
        BinkSetSoundOnOff(m_hBink, 0);
}

void ABINKMoviePlayer::SoundOn()
{
    if (m_hBink)
        BinkSetSoundOnOff(m_hBink, 1);
}

void ABINKMoviePlayer::ResetDisplayCopy()
{
    GXSetDispCopySrc(0, 0, g_oVideoState.m_oMode.fbWidth, g_oVideoState.m_oMode.efbHeight);
    GXSetDispCopyDst(g_oVideoState.m_oMode.fbWidth, g_oVideoState.m_oMode.efbHeight);
    g_oVideoState.m_iFrameBufferOffset = 0;
    g_oVideoState.m_bCopiesDisplay = TTRUE;
}

void ABINKMoviePlayer::CloseMovie()
{
    if (m_hBink) {
        BinkClose(m_hBink);
        m_hBink = TNULL;
    }
    ResetDisplayCopy();
    m_pElement->RemoveSelf();
    if (m_bToTexture == TTRUE) {
        m_pTexture->Delete();
        m_pTexture = TNULL;
        m_bToTexture = TFALSE;
    }
    m_bIsPlaying = TFALSE;
    m_bIsPaused = TFALSE;
    m_bIsHidden = TTRUE;
    m_iStartFrame = -1;
}

// BinkSetVolume wants a track's ID, but the original gives it the index.
void ABINKMoviePlayer::Mute(TBOOL a_bMute)
{
    if (a_bMute == TTRUE) {
        for (TINT i = 0; i < m_hBink->NumTracks; i++)
            BinkSetVolume(m_hBink, m_hBink->trackindexes[i], 0);
    } else {
        for (TINT i = 0; i < m_hBink->NumTracks; i++)
            BinkSetVolume(m_hBink, m_hBink->trackindexes[i], (TINT)(m_fVolume * 65536.0f));
    }
    m_bIsMuted = a_bMute;
}

void *BinkAlloc(TUINT a_uiSize)
{
    return TMalloc(a_uiSize, static_cast<ABINKMoviePlayer *>(AMoviePlayer::GetSingleton())->m_pMemBlock, TNULL, -1);
}

void BinkFree(void *a_pMem)
{
    TFree(a_pMem);
}

void *BinkSoundAlloc(TUINT a_uiSize)
{
    return ARAlloc(a_uiSize);
}

void BinkSoundFree(void *a_pMem)
{
    ARFree(TNULL);
}

TBOOL ABINKMoviePlayer::IsMoviePlaying() { return m_bIsPlaying; }
TBOOL ABINKMoviePlayer::IsMoviePaused() { return m_bIsPaused; }
TBOOL ABINKMoviePlayer::IsLooping() { return m_bLoop; }
