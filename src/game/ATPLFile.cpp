// Unit 0x7F0A8F68-0x7F0A9044: reads the pictures of a TPL file
// (include/game/ATPLFile.h).
#include "game/ATPLFile.h"

void *ATPLFile::GetImageHeader(TINT a_iImage)
{
    return Resolve((const TINT *)GetImageEntry(a_iImage));
}

void *ATPLFile::GetBase()
{
    return m_pFile;
}

void *ATPLFile::GetImageTable()
{
    return (TUINT8 *)m_pFile + *(TINT *)((TUINT8 *)GetBase() + 8);
}

void *ATPLFile::GetImageEntry(TINT a_iImage)
{
    return (TUINT8 *)GetImageTable() + a_iImage * 8;
}

void *ATPLFile::Resolve(const TINT *a_pOffset)
{
    TINT iOffset = *a_pOffset;
    return iOffset != 0 ? (TUINT8 *)m_pFile + iOffset : TNULL;
}

void *ATPLFile::GetImageData(const void *a_pImageHeader)
{
    return (TUINT8 *)m_pFile + *(TINT *)((const TUINT8 *)a_pImageHeader + 8);
}
