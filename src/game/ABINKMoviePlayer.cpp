// The Bink movie player (OpenBarnyard's and Unite's ABINKMoviePlayer). The
// Bink functions are RAD's library, called by address. A movie goes straight
// into the picture that is shown next, or onto a texture that Render draws.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ABINKMoviePlayer.h"
#include "game/GXDraw.h"
#include "game/PoolBlocks.h"
#include "game/TUnk7F0703CC.h"
#include "game/TUnk7F0AED7C.h"
#include "game/TUnk7F1869B0.h"
#include "game/TUnk7F28E5DC.h"
#include "game/TUnk800AD4F0.h"
#include "game/TUnk80135224.h"
#include "game/TUnk80196104.h"
#include "toshi/TFile.h"
#include "toshi/TString8.h"
#include "toshi/TUtil.h"
#include "string.h"

extern "C" {
// RAD's Bink library.
void BinkSetMemory(void *(*a_pAlloc)(TUINT), void (*a_pFree)(void *)) __asm__("fn_7F19744C");
TINT BinkSoundUseAX(void *a_pCallbacks) __asm__("fn_7F1942D8");
TINT BinkSetSoundSystem(TINT (*a_pOpen)(void *), void *a_pParam) __asm__("fn_7F1943A0");
HBINK BinkOpen(const TCHAR *a_szName, TUINT32 a_uiFlags) __asm__("fn_7F194B9C");
const TCHAR *BinkGetError() __asm__("fn_7F194394");
void BinkSetIOSize(TUINT32 a_uiSize) __asm__("fn_7F194950");
void BinkSetSoundTrack(TUINT32 a_uiTotalTracks, TUINT32 *a_puiTrackIDs) __asm__("fn_7F19495C");
void BinkClose(HBINK a_hBink) __asm__("fn_7F196D54");
TINT BinkDoFrame(HBINK a_hBink) __asm__("fn_7F196204");
TINT BinkCopyToBuffer(HBINK a_hBink, void *a_pDest, TINT a_iDestPitch, TUINT32 a_uiDestHeight, TUINT32 a_uiDestX,
                      TUINT32 a_uiDestY, TUINT32 a_uiFlags) __asm__("fn_7F195A80");
TINT BinkCopyToBufferRect(HBINK a_hBink, void *a_pDest, TINT a_iDestPitch, TUINT32 a_uiDestHeight, TUINT32 a_uiDestX,
                          TUINT32 a_uiDestY, TUINT32 a_uiSrcX, TUINT32 a_uiSrcY, TUINT32 a_uiSrcW, TUINT32 a_uiSrcH,
                          TUINT32 a_uiFlags) __asm__("fn_7F195AC0");
void BinkNextFrame(HBINK a_hBink) __asm__("fn_7F19680C");
TINT BinkWait(HBINK a_hBink) __asm__("fn_7F196F64");
TINT BinkPause(HBINK a_hBink, TINT a_iPause) __asm__("fn_7F197124");
void BinkGoto(HBINK a_hBink, TUINT32 a_uiFrame, TINT a_iFlags) __asm__("fn_7F196B18");
void BinkSetVolume(HBINK a_hBink, TUINT32 a_uiTrackID, TINT a_iVolume) __asm__("fn_7F197254");
void BinkSetSoundOnOff(HBINK a_hBink, TINT a_iOnOff) __asm__("fn_7F1972D8");

TINT fn_80007FF0(TCHAR *a_szBuffer, const TCHAR *a_szFormat, ...); // sprintf

// Nintendo's SDK. Bink's sound memory; then the data cache, GX and the
// matrices.
void *fn_80028568(TUINT a_uiSize);
void fn_800285D0(TUINT *a_puiLength);
void fn_80013F64(void *a_pData, TUINT a_uiSize);
void fn_8003D488();
void fn_8003BCD4(TUINT16 a_uiX, TUINT16 a_uiY, TUINT16 a_uiWidth, TUINT16 a_uiHeight);
void fn_8003BD50(TUINT16 a_uiWidth, TUINT16 a_uiHeight);
void fn_8003EDC4(TFLOAT a_f0, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4, TFLOAT a_f5);
void fn_8001F160(TFLOAT (*a_pMatrix)[4], TFLOAT a_fTop, TFLOAT a_fBottom, TFLOAT a_fLeft, TFLOAT a_fRight, TFLOAT a_fNear, TFLOAT a_fFar);
void fn_8003E9DC(TFLOAT (*a_pMatrix)[4], TINT a_iType);
void fn_8001EFE0(TUnk30 *a_pMatrix);
void fn_8003EBA4(const TUnk30 *a_pMatrix, TINT a_iIndex);
void fn_8003E880(TINT a_i0, TINT a_i1);
void fn_8003ADBC();
}

extern TUnk7F1869B0 *lbl_80135748 __asm__("lbl_80135748");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");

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
    m_pElement = new (g_apPoolBlocks[0]) TUnk7F0703CC();
    m_pElement->Unk7F18DC94(640.0f, 480.0f);
    m_pElement->SetColour(0xFF);
    m_pElement->SetUnk50(0x10);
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
        TINT iHeight = lbl_801354F8->HasSubtitles() ? MOVIE_HEIGHT_SUBTITLES : MOVIE_HEIGHT;
        BinkCopyToBufferRect(m_hBink, lbl_800AD4F0.m_pFrameBuffer, MOVIE_WIDTH * 2, MOVIE_HEIGHT, 0, 0, 0, 0, MOVIE_WIDTH, iHeight, 0x8000000D);
        fn_80013F64(lbl_800AD4F0.m_pFrameBuffer, ((lbl_800AD4F0.m_oMode.m_uiWidth + 15) & 0xFFF0) * iHeight * 2);
    } else {
        TUINT32 uiColour = 0xFFFFFFFF;
        void *pPixels = m_pTexture->Unk7F186904();
        BinkCopyToBuffer(m_hBink, pPixels, m_pTexture->m_auiSize98[0] * 4, m_pTexture->m_auiSize98[1], 0, 0, 0x80000005);
        fn_80013F64(pPixels, m_pTexture->m_auiSize98[0] * m_pTexture->m_auiSize98[1] * 4);
        fn_8003D488();
        m_pTexture->Unk7F18694C();

        TFLOAT fZero = 0.0f;
        TUINT uiWidth = m_pTexture->m_auiSize98[0];
        TUINT uiHeight = m_pTexture->m_auiSize98[1];
        TFLOAT fU = (TFLOAT)m_hBink->Width / (TFLOAT)uiWidth;
        TFLOAT fV = (TFLOAT)m_hBink->Height / (TFLOAT)uiHeight;

        fn_8003BAF4(0);
        fn_8003E0A0(7, 0, 1, 7, 0);
        fn_8003E718(0, 7, 0);
        fn_8003C96C(0, 0, 1, 1, 0, 0, 2);
        fn_8003C96C(2, 0, 1, 1, 0, 0, 2);
        fn_8003EDC4(1.0f, 1.0f, 640.0f, 448.0f, fZero, 1.0f);

        TFLOAT aProjection[4][4];
        fn_8001F160(aProjection, fZero, 448.0f, fZero, 640.0f, fZero, -16777215.0f);
        fn_8003E9DC(aProjection, 1);
        TUnk30 oModelView;
        fn_8001EFE0(&oModelView);
        fn_8003EBA4(&oModelView, 0);
        fn_8003EB54(&oModelView, 0);
        fn_8003EBF4(0);

        fn_8003A594(1, 9, 1, 4, 0);
        fn_8003A594(1, 13, 1, 4, 0);
        fn_8003A594(1, 11, 1, 5, 0);
        m_pTexture->Unk7F185DE8(0, 0);
        fn_8003B04C(1);
        fn_8003ADCC(0, 1, 4, 0x3C, 0, 0x7D);
        fn_8003C930(1);
        fn_8003E30C(1);
        fn_8003DCDC(0, 3);
        fn_8003E170(0, 0, 0, 0xFF);
        fn_8003E66C(0, 1, 0, 15);
        fn_8003E880(1, 0);
        fn_8003A55C();
        fn_80039CD4(9, 1);
        fn_80039CD4(11, 1);
        fn_80039CD4(13, 1);
        fn_8003ADBC();
        fn_8003B8D4(0x80, 1, 4);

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

        fn_8003E718(1, 3, 1);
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
    fn_80007FF0(szFileName, "Data/Movies/%s.bik", m_szMovieName);
    TUnk7F28E5DC::ms_pInstance->Unk7F18EDCC();
    TUnk80196104::GetSingleton()->Unk7F1794D0(1);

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
    TUnk80196104::GetSingleton()->Unk7F1794D0(0);

    if (m_hBink == TNULL) {
        BinkGetError();
        return TFALSE;
    }

    if (a_eFlags & PLAYFLAGS_TEXTURE) {
        m_pTexture = lbl_80135748->Unk7F186B18(6, 2, NextPowerOfTwo(m_hBink->Width), NextPowerOfTwo(m_hBink->Height), 8, 0, TNULL, TNULL, TNULL);
        m_bToTexture = TTRUE;
    }

    m_fVolume = a_fVolume;
    BinkSetVolume(m_hBink, 0, (TINT)(a_fVolume * 65536.0f));
    m_bLoop = a_eFlags & PLAYFLAGS_LOOP;
    m_bIsPlaying = TTRUE;
    m_bIsHidden = TFALSE;
    m_bIsPaused = TFALSE;

    if (!m_bToTexture) {
        if (lbl_801354F8->HasSubtitles() == TTRUE) {
            fn_8003BCD4(0, MOVIE_HEIGHT_SUBTITLES, lbl_800AD4F0.m_oMode.m_uiWidth, lbl_800AD4F0.m_oMode.m_uiHeight - MOVIE_HEIGHT_SUBTITLES);
            fn_8003BD50(lbl_800AD4F0.m_oMode.m_uiWidth, lbl_800AD4F0.m_oMode.m_uiHeight - MOVIE_HEIGHT_SUBTITLES);
            lbl_800AD4F0.m_iUnk50 = ((lbl_800AD4F0.m_oMode.m_uiWidth + 15) & 0xFFF0) * MOVIE_HEIGHT_SUBTITLES * 2;
        } else {
            lbl_800AD4F0.m_bUnk54 = TFALSE;
        }
        lbl_80135224->Unk7F0676B4()->AddChildTail(m_pElement);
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

void ABINKMoviePlayer::Unk7F010C60()
{
    fn_8003BCD4(0, 0, lbl_800AD4F0.m_oMode.m_uiWidth, lbl_800AD4F0.m_oMode.m_uiHeight);
    fn_8003BD50(lbl_800AD4F0.m_oMode.m_uiWidth, lbl_800AD4F0.m_oMode.m_uiHeight);
    lbl_800AD4F0.m_iUnk50 = 0;
    lbl_800AD4F0.m_bUnk54 = TTRUE;
}

void ABINKMoviePlayer::CloseMovie()
{
    if (m_hBink) {
        BinkClose(m_hBink);
        m_hBink = TNULL;
    }
    Unk7F010C60();
    m_pElement->RemoveSelf();
    if (m_bToTexture == TTRUE) {
        m_pTexture->Unk7F1857D8();
        m_pTexture = TNULL;
        m_bToTexture = TFALSE;
    }
    m_bIsPlaying = TFALSE;
    m_bIsPaused = TFALSE;
    m_bIsHidden = TTRUE;
    m_iStartFrame = -1;
}

void ABINKMoviePlayer::Mute(TBOOL a_bMute)
{
    if (a_bMute == TTRUE) {
        for (TINT i = 0; i < m_hBink->NumTracks; i++)
            BinkSetVolume(m_hBink, m_hBink->TrackIDs[i], 0);
    } else {
        for (TINT i = 0; i < m_hBink->NumTracks; i++)
            BinkSetVolume(m_hBink, m_hBink->TrackIDs[i], (TINT)(m_fVolume * 65536.0f));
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
    return fn_80028568(a_uiSize);
}

void BinkSoundFree(void *a_pMem)
{
    fn_800285D0(TNULL);
}

TBOOL ABINKMoviePlayer::IsMoviePlaying() { return m_bIsPlaying; }
TBOOL ABINKMoviePlayer::IsMoviePaused() { return m_bIsPaused; }
TBOOL ABINKMoviePlayer::IsLooping() { return m_bLoop; }
