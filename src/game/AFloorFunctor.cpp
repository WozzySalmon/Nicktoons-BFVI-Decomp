// The collision filter AFloorFunctor, and the default for ignorable objects.
#include <new>
#include "toshi/TMemory.h"
#pragma implementation "AFloorFunctor.h"
#include "game/AFloorFunctor.h"

TBOOL ACollisionFunctor::HitIgnorableObject(ACollisionObject *a_pObject) { return TFALSE; }
