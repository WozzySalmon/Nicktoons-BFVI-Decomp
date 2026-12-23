// TUnk7F031BE0: a holder of two buffers.
#include <new>
#include "game/TUnk7F031BE0.h"
#include "toshi/TMemory.h"

TUnk7F031BE0::~TUnk7F031BE0()
{
    TFree(m_pUnk18);
    TFree(m_pUnk1C);
}
