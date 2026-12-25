// Updates the effects that play at characters.
#include <new>
#include "game/ALevelEffects.h"
#include "game/ACharacterEffects.h"

ALevelEffects *g_pLevelEffects = TNULL;

static inline TBOOL IsCreated(void *a_pObject) { return a_pObject ? TTRUE : TFALSE; }

ALevelEffects::ALevelEffects()
{
    g_pLevelEffects = this;
    new ACharacterEffects;
}

ALevelEffects::~ALevelEffects()
{
    if (IsCreated(ACharacterEffects::GetSingleton()) == TTRUE)
        delete ACharacterEffects::GetSingleton();
    g_pLevelEffects = TNULL;
}

void ALevelEffects::Update(TFLOAT a_fDelta)
{
    ACharacterEffects::GetSingleton()->Update(a_fDelta);
}

void ALevelEffects::DestroyEffects()
{
    delete ACharacterEffects::GetSingleton();
}
