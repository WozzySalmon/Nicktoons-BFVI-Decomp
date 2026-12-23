// AFrontEndMovieState, the legal text and the logos when the game starts
// (OpenToshi's).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AEntityData.h"
#include "game/AFrontEndMovieState.h"
#include "game/AMoviePlayer.h"
#include "game/ASplashScreenState.h"
#include "game/TUnk7F004000.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk80135090.h"
#include "game/TUnk80135098.h"
#include "game/TUnk80135760.h"
#include "game/TUnkStateMgr.h"

extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");
extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk7F004000 lbl_800AD55C __asm__("lbl_800AD55C");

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
    if (m_oBackground.GetUnk74() == 0)
        m_oBackground.Unk7F065D24(scm_szAssetName[m_eState], 0);
    AGameState::OnInsertion();
}

void AFrontEndMovieState::OnRemoval()
{
    lbl_801351C8->fn_7F0460C0(new ASplashScreenState());
    AGameState::OnRemoval();
}

TBOOL AFrontEndMovieState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_oInput.Unk7F008E50(a_fDeltaTime);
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
            new TUnk80135090(1);
            lbl_80135090->Unk7F007B9C("data/Common");
            lbl_80135090->Unk7F007DF8();
        } else if (!lbl_80135090->Unk7F007FEC(a_fDeltaTime)) {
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
    AMoviePlayer::GetSingleton()->PlayMovie(scm_szAssetName[a_eState], lbl_80135774->Unk7F087A40(), s_fVolume, 0);
}

void AFrontEndMovieState::GoToNextBackground(STATE a_eState)
{
    InitState(a_eState);
    m_oBackground.Unk7F065D24(scm_szAssetName[a_eState], 0);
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
    lbl_80135098->Unk7F00A374(7);
    m_oInput.Unk7F00976C(0x27, 0, -1.0f);
    m_oInput.Unk7F00976C(0x28, 0, -1.0f);
    TUnk7F18BD34 *pRoot = lbl_80135760->GetRootElement();
    pRoot->AddChildHead(&m_oBackground);
    TFLOAT fWidth;
    TFLOAT fHeight;
    pRoot->GetDimensions(fWidth, fHeight);
    m_oBackground.SetDimensions(fWidth, fHeight);
    lbl_800AD55C.Unk7F004C54(TFALSE);
}

void AFrontEndMovieState::OnDeactivate()
{
    AGameState::OnDeactivate();
    lbl_80135098->Unk7F00A374(0);
    if (AMoviePlayer::GetSingleton()->IsMoviePlaying())
        AMoviePlayer::GetSingleton()->StopMovie();
    m_oBackground.RemoveSelf();
    lbl_800AD55C.Unk7F004C54(TTRUE);
}

void AFrontEndMovieState::UpdateInput()
{
    // The skip buttons work once the legal screen is over.
    if (m_eState != STATE_LEGAL) {
        if (m_oInput.Unk7F0097D0(0x27) == TTRUE)
            m_bSkipMovie = TTRUE;
        if (m_oInput.Unk7F0097D0(0x28) == TTRUE)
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
        return m_oBackground.GetUnk74() == 0;
    case STATE_NICK:
    case STATE_THQ:
    case STATE_BLUETONGUE:
        return AMoviePlayer::GetSingleton()->IsMoviePlaying();
    }
    return TFALSE;
}
