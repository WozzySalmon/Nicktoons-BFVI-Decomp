// Stub written by tools/gen_class_stubs.py: only the registration of
// class ARandom: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "game/AMoviePlayer.h"
#include "game/TUnk80135098.h"

class ARandom {
    TDECLARE_CLASS();

public:
    ARandom() __asm__("fn_7F010F44");

    TUINT8 m_aUnk[0x98];
};

TClass *ARandom::GetClass() const { return &ms_oClass; }
TObject *ARandom::CreateTObject() { return (TObject *)new ARandom(); }
TObject *ARandom::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ARandom(); }
void ARandom::InitialiseClass() {}
void ARandom::DeinitialiseClass() {}
TClass ARandom::ms_oClass("ARandom", &TObject::ms_oClass, ARandom::CreateTObject, ARandom::CreateTObjectInPlace,
                       ARandom::InitialiseClass, ARandom::DeinitialiseClass, 0x10000,
                       sizeof(ARandom), 4);

void AMoviePlayer::OnActivate() {}
void AMoviePlayer::OnDeactivate() {}
TBOOL AMoviePlayer::OnUpdate(TFLOAT a_fDeltaTime) { return TTRUE; }
void AMoviePlayer::Mute(TBOOL a_bMute) { m_bIsMuted = a_bMute; }
TBOOL AMoviePlayer::IsFullScreen() { return m_bIsFullscreen; }
TINT AMoviePlayer::Unk1() { return 0; }
TINT AMoviePlayer::Unk2() { return 0; }
TINT AMoviePlayer::Unk3() { return 0; }
void AMoviePlayer::SetHideMovie(TBOOL a_bHide) { m_bIsHidden = a_bHide; }

TBOOL TUnk80135098::Unk7F00A9E4() { return TFALSE; }
