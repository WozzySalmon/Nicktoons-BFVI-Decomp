// Unit 0x7F190270-0x7F1906D8: TNullFileSystem and TNullFile
// (include/toshi/TNullFile.h).

#include <new>
#include "toshi/TMemory.h"
#include "toshi/TNullFile.h"
#include "toshi/TStringManager.h"

TNullFileSystem *TNullFileSystem::ms_pInstance = TNULL;

TNullFileSystem::~TNullFileSystem()
{
    TFileManager::GetSingleton()->UnmountFileSystem(this);
    ms_pInstance = TNULL;
}

TFile *TNullFileSystem::CreateFile(const TString8 &a_rcFileName, TFILEMODE a_eFileMode)
{
    TNullFile *pFile = new TNullFile(this);
    if (pFile == TNULL)
        return TNULL;

    if (!pFile->Open(a_rcFileName, a_eFileMode)) {
        delete pFile;
        return TNULL;
    }

    return pFile;
}

void TNullFileSystem::DestroyFile(TFile *a_pFile)
{
    if (a_pFile) {
        static_cast<TNullFile *>(a_pFile)->Close();
        delete a_pFile;
    }
}

TString8 TNullFileSystem::MakeInternalPath(const TString8 &a_rcPath)
{
    TString8 strPath;
    return strPath;
}

TNullFile::TNullFile(TNullFileSystem *a_pFileSystem) : TFile(a_pFileSystem)
{
    m_iWritten = 0;
}

TNullFile::~TNullFile()
{
}

TBOOL TNullFile::Open(const TString8 &a_rcFileName, TFILEMODE a_eMode)
{
    return TTRUE;
}

void TNullFile::Close()
{
}

TUINT TNullFile::Read(void *a_pDst, TUINT a_uiSize)
{
    return -1;
}

TUINT TNullFile::Write(const void *a_pSrc, TUINT a_uiSize)
{
    m_iWritten += a_uiSize;
    return a_uiSize;
}

TBOOL TNullFile::Seek(TINT a_iOffset, TSEEK a_eOrigin)
{
    return TTRUE;
}

TINT TNullFile::GetSize()
{
    return 0;
}

TINT TNullFile::GetCChar()
{
    TUINT8 uiChar;
    if (Read(&uiChar, 1) != 1)
        return -1;
    return uiChar;
}

TINT TNullFile::GetWChar()
{
    TWCHAR wcChar;
    if (Read(&wcChar, 2) != 2)
        return -1;
    return wcChar;
}

TINT TNullFile::PutCChar(TCHAR a_cChar)
{
    if (Write(&a_cChar, 1) != 1)
        return -1;
    return a_cChar;
}

TINT TNullFile::PutWChar(TWCHAR a_wcChar)
{
    if (Write(&a_wcChar, 2) != 2)
        return -1;
    return a_wcChar;
}

TUINT TNullFile::Tell()
{
    return 0;
}

TINT TNullFile::VCPrintf(const TCHAR *a_szFormat, va_list a_vArgs)
{
    TCHAR szBuffer[0x200];
    TINT iLength = TStringManager::String8FormatV(szBuffer, sizeof(szBuffer), a_szFormat, a_vArgs);
    if (iLength < 0)
        iLength = 0x200;
    return Write(szBuffer, iLength);
}

TINT TNullFile::VWPrintf(const TWCHAR *a_wszFormat, va_list a_vArgs)
{
    TWCHAR wszBuffer[0x200];
    TINT iLength = TStringManager::String16FormatV(wszBuffer, 0x200, a_wszFormat, a_vArgs);
    if (iLength < 0)
        iLength = 0x200;
    TINT iWritten = Write(wszBuffer, iLength * sizeof(TWCHAR));
    if (iWritten >= 0)
        iWritten >>= 1;
    return iWritten;
}
