// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFrontEndMovieState: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"

class AGameState {
public:
    static TClass ms_oClass;
};

class AFrontEndMovieState {
    TDECLARE_CLASS();

public:
    AFrontEndMovieState() __asm__("fn_7F04D43C");

    TUINT8 m_aUnk[0x154];
};

TClass *AFrontEndMovieState::GetClass() const { return &ms_oClass; }
TObject *AFrontEndMovieState::CreateTObject() { return (TObject *)new AFrontEndMovieState(); }
TObject *AFrontEndMovieState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AFrontEndMovieState(); }
void AFrontEndMovieState::InitialiseClass() {}
void AFrontEndMovieState::DeinitialiseClass() {}
TClass AFrontEndMovieState::ms_oClass("AFrontEndMovieState", &AGameState::ms_oClass, AFrontEndMovieState::CreateTObject, AFrontEndMovieState::CreateTObjectInPlace,
                       AFrontEndMovieState::InitialiseClass, AFrontEndMovieState::DeinitialiseClass, 0x10000,
                       sizeof(AFrontEndMovieState), 4);
