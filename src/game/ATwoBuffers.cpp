// ATwoBuffers: a holder of two buffers.
#include <new>
#include "game/ATwoBuffers.h"
#include "toshi/TMemory.h"

ATwoBuffers::~ATwoBuffers()
{
    TFree(m_pBuffer1);
    TFree(m_pBuffer2);
}
