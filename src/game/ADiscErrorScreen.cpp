// The disc error screen (Unite's game/ADiscErrorScreen.cpp).
#include <new>
#include "toshi/TEmptyName.h"
#include "game/ADiscErrorScreen.h"
#include "game/ABINKMoviePlayer.h"
#include "game/AVibrationManager.h"
#include "toshi/TLoadingCallback.h"
#include "toshi/TGFX_GC.h"
#include "game/initvm.h"
#include "toshi/TResetMonitor.h"
#include "toshi/TMemory.h"
#include "dolphin/dvd.h"

// Nintendo's DVD library: the drive's status, and whether it is ready again.
extern "C" TINT DVDGetDriveStatus();
extern "C" TINT DVDCheckDisk();

// FMOD: FSOUND_Update, FSOUND_IsPlaying, FSOUND_GetPaused and
// FSOUND_SetPaused.
extern "C" void FSOUND_Update();
extern "C" TBOOL FSOUND_IsPlaying(TINT a_iChannel);
extern "C" signed char FSOUND_GetPaused(TINT a_iChannel);
extern "C" signed char FSOUND_SetPaused(TINT a_iChannel, signed char a_bPause);

ADiscErrorScreen *ADiscErrorScreen::ms_pSingleton = TNULL;

// Whether each sound channel was paused (or didn't play) already.
static signed char s_abChannelPaused[64];

void ADiscErrorScreen::CheckCallback()
{
    TBOOL bCreated = ms_pSingleton != TNULL;
    if (bCreated)
        ms_pSingleton->Check();
}

ADiscErrorScreen::ADiscErrorScreen()
{
    new TLoadingCallback(CheckCallback);
}

ADiscErrorScreen::~ADiscErrorScreen()
{
    if (TLoadingCallback::ms_pInstance)
        delete TLoadingCallback::ms_pInstance;
}

void ADiscErrorScreen::Check()
{
    if (IsError())
        Show();
}

TBOOL ADiscErrorScreen::IsError()
{
    switch (DVDGetDriveStatus()) {
    case DVD_STATE_FATAL_ERROR:
    case DVD_STATE_NO_DISK:
    case DVD_STATE_COVER_OPEN:
    case DVD_STATE_WRONG_DISK:
    case DVD_STATE_RETRY:
        return TTRUE;
    default:
        return TFALSE;
    }
}

void ADiscErrorScreen::Show()
{
    const TCHAR *szMessage = "Unknown Disc Error.";
    ResetLanguage();
    Pause();

    const GXRenderModeObj &rcMode = g_oVideoState.m_oMode;
    do {
        TINT iStatus = DVDGetDriveStatus();
        const TCHAR *szStatus = GetMessage(iStatus);
        if (szStatus)
            szMessage = szStatus;
        if (iStatus != DVD_STATE_FATAL_ERROR)
            TResetMonitor::GetSingleton()->ExitOnReset(1);
        FSOUND_Update();
        TGFXBeforeRender();
        DrawDiscErrorText(45, (rcMode.efbHeight >> 1) - 36, szMessage);
        TGFXDoneRender();
    } while (DVDCheckDisk() == 0);

    Resume();
}

void ADiscErrorScreen::ResetLanguage()
{
    m_iLanguage = 0;
}

const TCHAR *ADiscErrorScreen::GetMessage(TINT a_iStatus)
{
    switch (a_iStatus) {
    case DVD_STATE_COVER_OPEN:
        return g_aszDiscMessages[m_iLanguage][0];
    case DVD_STATE_NO_DISK:
        return g_aszDiscMessages[m_iLanguage][1];
    case DVD_STATE_WRONG_DISK:
        return g_aszDiscMessages[m_iLanguage][2];
    case DVD_STATE_RETRY:
        return g_aszDiscMessages[m_iLanguage][3];
    case DVD_STATE_FATAL_ERROR:
        return g_aszDiscMessages[m_iLanguage][4];
    default:
        return TNULL;
    }
}

void ADiscErrorScreen::Pause()
{
    TGFXBeginText();
    InitDiscErrorText();

    for (TINT i = 0; i < 64; i++) {
        s_abChannelPaused[i] = 1;
        if (FSOUND_IsPlaying(i)) {
            s_abChannelPaused[i] = FSOUND_GetPaused(i);
            if (!s_abChannelPaused[i])
                FSOUND_SetPaused(i, 1);
        }
    }
    FSOUND_Update();

    ABINKMoviePlayer *pPlayer = (ABINKMoviePlayer *)AMoviePlayer::GetSingleton();
    TBOOL bPlayer = pPlayer != TNULL;
    if (bPlayer) {
        pPlayer->SoundOff();
        m_bMoviePlaying = pPlayer->IsMoviePlaying();
        m_uiMovieFrame = pPlayer->m_iFrame;
        pPlayer->ResetDisplayCopy();
    } else {
        m_bMoviePlaying = TFALSE;
    }

    TBOOL bVibration = AVibrationManager::ms_pSingleton != TNULL;
    if (bVibration) {
        m_bWasPaused = AVibrationManager::ms_pSingleton->IsFlagged(AVibrationManager::FLAG_PAUSED);
        AVibrationManager::ms_pSingleton->Pause();
    }
}

void ADiscErrorScreen::Resume()
{
    TGFXEndText();

    for (TINT i = 0; i < 64; i++) {
        if (!s_abChannelPaused[i])
            FSOUND_SetPaused(i, 0);
    }
    FSOUND_Update();

    ABINKMoviePlayer *pPlayer = (ABINKMoviePlayer *)AMoviePlayer::GetSingleton();
    TBOOL bPlayer = pPlayer != TNULL;
    if (bPlayer) {
        pPlayer->SoundOn();
        if (m_bMoviePlaying) {
            pPlayer->StopMovie();
            pPlayer->GoToFrame(m_uiMovieFrame);
        }
    }

    TBOOL bVibration = AVibrationManager::ms_pSingleton != TNULL;
    if (bVibration) {
        if (m_bWasPaused)
            AVibrationManager::ms_pSingleton->m_uiFlags |= AVibrationManager::FLAG_PAUSED;
        else
            AVibrationManager::ms_pSingleton->m_uiFlags &= ~AVibrationManager::FLAG_PAUSED;
    }
}
