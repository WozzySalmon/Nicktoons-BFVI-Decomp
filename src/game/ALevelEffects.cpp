// Updates the effects that play at characters.
#include <new>
#include "game/ALevelEffects.h"
#include "game/ACharacterEffects.h"

ALevelEffects *lbl_8013530C = TNULL;

static inline TBOOL IsCreated(void *a_pObject) { return a_pObject ? TTRUE : TFALSE; }

ALevelEffects::ALevelEffects()
{
    lbl_8013530C = this;
    new ACharacterEffects;
}

ALevelEffects::~ALevelEffects()
{
    if (IsCreated(ACharacterEffects::GetSingleton()) == TTRUE)
        delete ACharacterEffects::GetSingleton();
    lbl_8013530C = TNULL;
}

void ALevelEffects::Update(TFLOAT a_fDelta)
{
    ACharacterEffects::GetSingleton()->Update(a_fDelta);
}

void ALevelEffects::DestroyEffects()
{
    delete ACharacterEffects::GetSingleton();
}
