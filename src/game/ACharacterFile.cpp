// The names of the files that TUnk7F00661C loads.
#include <new>
#include "game/ACharacterFile.h"
#include "toshi/TMemory.h"

ACharacterFile::ACharacterFile() : m_szName(TNULL), m_bLoading(TFALSE)
{
}

ACharacterFile::~ACharacterFile()
{
    if (m_szName)
        TFree(m_szName);
}
