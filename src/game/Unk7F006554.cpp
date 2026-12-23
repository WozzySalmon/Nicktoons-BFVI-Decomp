// The names of the files that TUnk7F00661C loads.
#include <new>
#include "game/TUnk7F006554.h"
#include "toshi/TMemory.h"

TUnk7F006554::TUnk7F006554() : m_szName(TNULL), m_bLoading(TFALSE)
{
}

TUnk7F006554::~TUnk7F006554()
{
    if (m_szName)
        TFree(m_szName);
}
