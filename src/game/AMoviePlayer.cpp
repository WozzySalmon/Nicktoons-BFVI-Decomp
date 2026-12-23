// The base of the movie player (OpenBarnyard's AMoviePlayer).
#include <new>
#include "game/AMoviePlayer.h"
#include "toshi/TMemory.h"

AMoviePlayer::AMoviePlayer() : m_SomeEmitter(this)
{
    m_bCreated = TFALSE;
    m_bIsFullscreen = TTRUE;
    m_bIsMuted = TFALSE;
    m_bIsHidden = TTRUE;
}

AMoviePlayer::~AMoviePlayer()
{
}

void AMoviePlayer::OnCreate() { m_bCreated = TTRUE; }

void AMoviePlayer::OnDestroy() { m_bCreated = TFALSE; }

void AMoviePlayer::OnActivate() {}

void AMoviePlayer::OnDeactivate() {}

TBOOL AMoviePlayer::OnUpdate(TFLOAT a_fDeltaTime) { return TTRUE; }

void AMoviePlayer::ThrowEvent(TBOOL a_bEvent) { m_SomeEmitter.Throw(a_bEvent); }

void AMoviePlayer::Mute(TBOOL a_bMute) { m_bIsMuted = a_bMute; }

TBOOL AMoviePlayer::IsFullScreen() { return m_bIsFullscreen; }

TINT AMoviePlayer::Unk1() { return 0; }

TINT AMoviePlayer::Unk2() { return 0; }

TINT AMoviePlayer::Unk3() { return 0; }

void AMoviePlayer::SetHideMovie(TBOOL a_bHide) { m_bIsHidden = a_bHide; }

void AMoviePlayer::SetFullScreen(TBOOL a_bFullscreen) { m_bIsFullscreen = a_bFullscreen; }
