// Updates the effects that play at characters.
#include <new>
#include "game/TUnk7F090230.h"
#include "game/TUnk7F090D4C.h"

TUnk7F090230 *lbl_8013530C = TNULL;

static inline TBOOL IsCreated(void *a_pObject) { return a_pObject ? TTRUE : TFALSE; }

TUnk7F090230::TUnk7F090230()
{
    lbl_8013530C = this;
    new TUnk7F090D4C;
}

TUnk7F090230::~TUnk7F090230()
{
    if (IsCreated(TUnk7F090D4C::GetSingleton()) == TTRUE)
        delete TUnk7F090D4C::GetSingleton();
    lbl_8013530C = TNULL;
}

void TUnk7F090230::Unk7F090230(TFLOAT a_fDelta)
{
    TUnk7F090D4C::GetSingleton()->Unk7F091590(a_fDelta);
}

void TUnk7F090230::Unk7F090254()
{
    delete TUnk7F090D4C::GetSingleton();
}
