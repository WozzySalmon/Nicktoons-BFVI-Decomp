// TMaterialLibrary: the settings of a material.
#include <new>
#include "toshi/TEmptyName.h"
#include "game/TMaterialLibrary.h"

void *TMaterialLibrary::Unk7F032660(TINT a_iIndex)
{
    return m_pEntries[a_iIndex].m_pUnk08;
}

TMaterialTableEntry &TMaterialLibrary::GetEntry(TINT a_iIndex)
{
    return m_pEntries[a_iIndex];
}
