// The disc error screen (Unite's game/ADiscErrorScreen.cpp).
#include <new>
#include "toshi/TEmptyName.h"
#include "game/ADiscErrorScreen.h"
#include "game/ABINKMoviePlayer.h"
#include "game/AVibrationManager.h"
#include "game/TLoadingCallback.h"
#include "game/TVideoState.h"
#include "game/TResetMonitor.h"
#include "toshi/TMemory.h"

// Nintendo's DVD library: the drive's status, and whether it is ready again.
extern "C" TINT DVDGetDriveStatus();
extern "C" TINT DVDCheckDisk();

// The C functions that show the picture: set up, start a frame, print a text,
// end the frame and finish.
extern "C" void PrepareErrorScreen() __asm__("fn_800426E0");
extern "C" void InitialiseErrorText() __asm__("fn_8004216C");
extern "C" void BeginFrame() __asm__("fn_8004256C");
extern "C" void DrawErrorText(TINT a_iX, TINT a_iY, const TCHAR *a_szText) __asm__("fn_800421D4");
extern "C" void EndFrame() __asm__("fn_80042684");
extern "C" void RestoreAfterErrorScreen() __asm__("fn_80042848");

// FMOD: FSOUND_Update, FSOUND_IsPlaying, FSOUND_GetPaused and
// FSOUND_SetPaused.
extern "C" void FSOUND_Update();
extern "C" TBOOL FSOUND_IsPlaying(TINT a_iChannel);
extern "C" signed char FSOUND_GetPaused(TINT a_iChannel);
extern "C" signed char FSOUND_SetPaused(TINT a_iChannel, signed char a_bPause);

// The messages of each language: cover open, no disc, wrong disc, retry and
// fatal error (in main.dol).
extern "C" const TCHAR *g_aszDiscMessages[][5];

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
    case -1:
    case 4:
    case 5:
    case 6:
    case 11:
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

    const TVideoState::Mode &rcMode = g_oVideoState.m_oMode;
    do {
        TINT iStatus = DVDGetDriveStatus();
        const TCHAR *szStatus = GetMessage(iStatus);
        if (szStatus)
            szMessage = szStatus;
        if (iStatus != -1)
            TResetMonitor::GetSingleton()->ExitOnReset(1);
        FSOUND_Update();
        BeginFrame();
        DrawErrorText(45, (rcMode.m_uiHeight >> 1) - 36, szMessage);
        EndFrame();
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
    case 5:
        return g_aszDiscMessages[m_iLanguage][0];
    case 4:
        return g_aszDiscMessages[m_iLanguage][1];
    case 6:
        return g_aszDiscMessages[m_iLanguage][2];
    case 11:
        return g_aszDiscMessages[m_iLanguage][3];
    case -1:
        return g_aszDiscMessages[m_iLanguage][4];
    default:
        return TNULL;
    }
}

void ADiscErrorScreen::Pause()
{
    PrepareErrorScreen();
    InitialiseErrorText();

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
    RestoreAfterErrorScreen();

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
