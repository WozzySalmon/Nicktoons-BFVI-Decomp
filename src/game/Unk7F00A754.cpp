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
#include "game/ABINKMoviePlayer.h"
#include "toshi/T2Map.h"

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

void AMoviePlayer::SetFullScreen(TBOOL a_bFullscreen) { m_bIsFullscreen = a_bFullscreen; }
void AMoviePlayer::OnCreate() { m_bCreated = TTRUE; }
void AMoviePlayer::OnDestroy() { m_bCreated = TFALSE; }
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

TBOOL ABINKMoviePlayer::IsMoviePlaying() { return m_bIsPlaying; }
TBOOL ABINKMoviePlayer::IsMoviePaused() { return m_bIsPaused; }
TBOOL ABINKMoviePlayer::IsLooping() { return m_bLoop; }

void TUnk80135098::Unk7F00A9EC(TINT *a_pOut1, TINT *a_pOut2)
{
    *a_pOut2 = 0;
    *a_pOut1 = 0;
}

TUnk80135098Slot *TUnk80135098::Unk7F00A9FC(TINT a_iIndex)
{
    return &m_aUnk4[a_iIndex];
}

// The manager instance stored in lbl_8013509C; only this method's field is
// declared so far.
class TUnk7F00A754 {
public:
    void Unk7F00D81C();

    TUINT8 m_aUnk0[4];
    TINT m_iUnk4;
};

void TUnk7F00A754::Unk7F00D81C()
{
    m_iUnk4 = 0;
}

// Iterator End() of a T2Map used by the manager in this unit.
struct TUnkMapKey {
    TINT m_iKey;
};

struct TUnkMapValue {
    TINT m_iValue;
};

struct TUnkMapComparator {
    static TINT Compare(const TUnkMapKey &a, const TUnkMapKey &b) { return a.m_iKey - b.m_iKey; }
};

typedef T2Map<TUnkMapKey, TUnkMapValue, TUnkMapComparator> TUnkMap;

template <>
TUnkMap::Iterator TUnkMap::End()
{
    return Tree::End();
}
