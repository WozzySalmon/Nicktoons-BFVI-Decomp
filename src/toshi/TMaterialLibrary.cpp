// TMaterialLibrary: the settings of a material.
#include <new>
#include "toshi/TEmptyName.h"
#include "toshi/TMaterialLibrary.h"

const TCHAR *TMaterialLibrary::GetTextureName(TINT a_iIndex)
{
    return m_pEntries[a_iIndex].m_szTexture;
}

TMaterialTableEntry &TMaterialLibrary::GetEntry(TINT a_iIndex)
{
    return m_pEntries[a_iIndex];
}
