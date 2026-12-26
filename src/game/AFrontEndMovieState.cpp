// AFrontEndMovieState, the legal text and the logos when the game starts
// (OpenToshi's).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AInputMap.h"
#include "game/AEntityData.h"
#include "game/AFrontEndMovieState.h"
#include "game/AMoviePlayer.h"
#include "game/ASplashScreenState.h"
#include "game/AApplication.h"
#include "toshi/T2Locale.h"
#include "game/ALocaleManager.h"
#include "game/ACharacterStreamer.h"
#include "game/AInputManager2.h"
#include "toshi/T2GUI.h"
#include "game/AGameStateController.h"


TDEFINE_CLASS(AFrontEndMovieState, AGameState, 0x10000, 4);

const TCHAR *AFrontEndMovieState::scm_szAssetName[NUM_STATES] = {
    "bkg_Legal_NTU_NTSC_ENG", "Nick", "THQ", "Bluetongue", "bkg_Bink_NTSC", "bkg_FMOD_NTSC",
};

AFrontEndMovieState::AFrontEndMovieState()
    : m_fBackgroundLeftTime(5.0f), m_eState(STATE_LEGAL), m_bSkipMovie(TFALSE), m_bSkipAllMovies(TFALSE)
{
    m_bEntityDataLoaded = TFALSE;
}

AFrontEndMovieState::~AFrontEndMovieState() {}

void AFrontEndMovieState::OnInsertion()
{
    if (m_oBackground.GetState() == 0)
        m_oBackground.SetPicture(scm_szAssetName[m_eState], 0);
    AGameState::OnInsertion();
}

void AFrontEndMovieState::OnRemoval()
{
    AGameStateController::ms_pSingleton->PushState(new ASplashScreenState());
    AGameState::OnRemoval();
}

TBOOL AFrontEndMovieState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_oInput.Update(a_fDeltaTime);
    UpdateInput();
    if (m_bSkipAllMovies == TTRUE) {
        StopMovieIfPlaying();
        return TTRUE;
    }

    AGameState::OnUpdate(a_fDeltaTime);
    if (IsShowing() == TTRUE)
        m_fBackgroundLeftTime -= a_fDeltaTime;

    switch (m_eState) {
    case STATE_LEGAL:
        if (!m_bEntityDataLoaded) {
            new AEntityData();
            AEntityData::ms_pSingleton->Load("data/entities/eDataMap.trb");
            m_bEntityDataLoaded = TTRUE;
            new ACharacterStreamer(1);
            g_pCommonStreamer->ReadFileList("data/Common");
            g_pCommonStreamer->StartLoading();
        } else if (!g_pCommonStreamer->UpdateLoading(a_fDeltaTime)) {
            if (HasBackgroundStoppedShowing() == TTRUE)
                GoToNextMovie(STATE_NICK);
        }
        break;
    case STATE_NICK:
        if (HasMovieStopped() == TTRUE)
            GoToNextMovie(STATE_THQ);
        break;
    case STATE_THQ:
        if (HasMovieStopped() == TTRUE)
            GoToNextMovie(STATE_BLUETONGUE);
        break;
    case STATE_BLUETONGUE:
        if (HasMovieStopped() == TTRUE)
            GoToNextBackground(STATE_BINK);
        break;
    case STATE_BINK:
        if (HasBackgroundStoppedShowing() == TTRUE)
            GoToNextBackground(STATE_FMOD);
        break;
    case STATE_FMOD:
        if (HasBackgroundStoppedShowing() == TTRUE) {
            StopMovieIfPlaying();
            m_bSkipMovie = TFALSE;
            return TTRUE;
        }
        break;
    }
    return TFALSE;
}

TBOOL AFrontEndMovieState::HasBackgroundStoppedShowing()
{
    if (IsSkipped() != TTRUE)
        return m_fBackgroundLeftTime <= 0.0f;
    return TTRUE;
}

TBOOL AFrontEndMovieState::HasMovieStopped()
{
    if (IsSkipped() == TTRUE)
        return TTRUE;
    return AMoviePlayer::GetSingleton()->IsMoviePlaying() == TFALSE;
}

void AFrontEndMovieState::GoToNextMovie(STATE a_eState)
{
    InitState(a_eState);
    m_oBackground.Hide();
    static const TFLOAT s_fVolume = 1.0f;
    AMoviePlayer::GetSingleton()->PlayMovie(scm_szAssetName[a_eState], ALocaleManager::GetSingleton()->GetMovieLanguage(), s_fVolume, 0);
}

void AFrontEndMovieState::GoToNextBackground(STATE a_eState)
{
    InitState(a_eState);
    m_oBackground.SetPicture(scm_szAssetName[a_eState], 0);
    m_oBackground.Show();
}

void AFrontEndMovieState::InitState(STATE a_eState)
{
    if (AMoviePlayer::GetSingleton()->IsMoviePlaying())
        AMoviePlayer::GetSingleton()->StopMovie();
    m_fBackgroundLeftTime = 5.0f;
    m_eState = a_eState;
    m_bSkipMovie = TFALSE;
}

void AFrontEndMovieState::OnActivate()
{
    AGameState::OnActivate();
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_FrontEndMovie);
    m_oInput.AddMapping(AInputMap::ACTION_SkipFrontEndMovie, 0, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_SkipFrontEndMovieStart, 0, -1.0f);
    T2GUIElement *pRoot = g_pGUI->GetRootElement();
    pRoot->AddChildHead(&m_oBackground);
    TFLOAT fWidth;
    TFLOAT fHeight;
    pRoot->GetDimensions(fWidth, fHeight);
    m_oBackground.SetDimensions(fWidth, fHeight);
    g_oTheApp.SetRenderWorld(TFALSE);
}

void AFrontEndMovieState::OnDeactivate()
{
    AGameState::OnDeactivate();
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_Menu);
    if (AMoviePlayer::GetSingleton()->IsMoviePlaying())
        AMoviePlayer::GetSingleton()->StopMovie();
    m_oBackground.RemoveSelf();
    g_oTheApp.SetRenderWorld(TTRUE);
}

void AFrontEndMovieState::UpdateInput()
{
    // The skip buttons work once the legal screen is over.
    if (m_eState != STATE_LEGAL) {
        if (m_oInput.IsJustDown(0x27) == TTRUE)
            m_bSkipMovie = TTRUE;
        if (m_oInput.IsJustDown(0x28) == TTRUE)
            m_bSkipAllMovies = TTRUE;
    }
}

void AFrontEndMovieState::StopMovieIfPlaying()
{
    if (AMoviePlayer::GetSingleton()->IsMoviePlaying())
        AMoviePlayer::GetSingleton()->StopMovie();
}

TBOOL AFrontEndMovieState::IsSkipped()
{
    switch (m_eState) {
    case STATE_LEGAL:
        return TFALSE;
    case STATE_NICK:
        return m_bSkipMovie;
    case STATE_THQ:
        return m_bSkipMovie;
    case STATE_BLUETONGUE:
        return m_bSkipMovie;
    case STATE_BINK:
        return m_bSkipMovie;
    case STATE_FMOD:
        return m_bSkipMovie;
    }
    return TFALSE;
}

TBOOL AFrontEndMovieState::IsShowing()
{
    switch (m_eState) {
    case STATE_LEGAL:
    case STATE_BINK:
    case STATE_FMOD:
        return m_oBackground.GetState() == 0;
    case STATE_NICK:
    case STATE_THQ:
    case STATE_BLUETONGUE:
        return AMoviePlayer::GetSingleton()->IsMoviePlaying();
    }
    return TFALSE;
}
