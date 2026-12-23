// Unit 0x7F0A8F68-0x7F0A9044: reads the pictures of a TPL file
// (include/game/TUnk7F0A8F68.h).
#include "game/TUnk7F0A8F68.h"

void *TUnk7F0A8F68::GetImageHeader(TINT a_iImage)
{
    return Resolve((const TINT *)GetImageEntry(a_iImage));
}

void *TUnk7F0A8F68::GetBase()
{
    return m_pFile;
}

void *TUnk7F0A8F68::GetImageTable()
{
    return (TUINT8 *)m_pFile + *(TINT *)((TUINT8 *)GetBase() + 8);
}

void *TUnk7F0A8F68::GetImageEntry(TINT a_iImage)
{
    return (TUINT8 *)GetImageTable() + a_iImage * 8;
}

void *TUnk7F0A8F68::Resolve(const TINT *a_pOffset)
{
    TINT iOffset = *a_pOffset;
    return iOffset != 0 ? (TUINT8 *)m_pFile + iOffset : TNULL;
}

void *TUnk7F0A8F68::GetImageData(const void *a_pImageHeader)
{
    return (TUINT8 *)m_pFile + *(TINT *)((const TUINT8 *)a_pImageHeader + 8);
}
