// Unit 0x7F1906D8-0x7F191AE0: TISOFileSystem and TISOFile
// (include/toshi/TISOFile.h).

#include <new>
#include "toshi/TMemory.h"
#include "toshi/TISOFile.h"
#include "toshi/TDebug.h"
#include "toshi/TMath.h"
#include "toshi/TUtil.h"
#include <string.h>

TISOFileSystem *TISOFileSystem::ISO9660Directory::m_pFileSys = TNULL;
TISOFileSystem *TISOFileSystem::ISO9660PVD::m_pFileSys = TNULL;

static TMemory::MemBlock *s_pMemBlock = TNULL;
static TINT s_iNumUsers = 0;

// Warns when two threads are in the file system at once.
class TISOFileUser {
public:
    TISOFileUser()
    {
        if (s_iNumUsers > 0)
            TDebug_FinalPrintf("File system is not thread safe\n");
        s_iNumUsers++;
    }
    ~TISOFileUser() { s_iNumUsers--; }
};

TISOFileSystem::ISO9660Directory *TISOFileSystem::ISO9660Directory::GetSubDir(const TString8 &a_rcName)
{
    for (TINT i = 0; i < m_uiNumSubDirs; i++) {
        if (a_rcName.CompareNoCase(m_pSubDirs[i].GetName()) == 0)
            return &m_pSubDirs[i];
    }
    return TNULL;
}

TISOFileSystem::ISO9660File *TISOFileSystem::ISO9660Directory::GetFile(const TString8 &a_rcName)
{
    if (m_iNumFiles < 0)
        ReadFileList();

    TINT iHigh = m_iNumFiles;
    TINT iLow = 0;
    TINT iMiddle = iHigh >> 1;
    while (iLow <= iMiddle && iMiddle < iHigh) {
        TINT iResult = a_rcName.CompareNoCase(m_pFiles[iMiddle].GetName());
        if (iResult == 0)
            return &m_pFiles[iMiddle];
        if (iResult < 0)
            iHigh = iMiddle;
        else
            iLow = iMiddle + 1;
        iMiddle = ((iHigh - iLow) >> 1) + iLow;
    }
    return TNULL;
}

void TISOFileSystem::ISO9660Directory::ReadFileList()
{
    m_iNumFiles = 0;

    TFile *pFile = m_pFileSys->GetISOFile();
    pFile->Seek(m_pFileSys->GetBytePos(m_uiLocation), TSEEK_SET);

    // The first record is the directory's own, with its size.
    TUINT8 *pBuffer = (TUINT8 *)TMemalign(0x40, 0x800);
    pFile->Read(pBuffer, 0x800);

    ISO9660Number oLength;
    memcpy(&oLength, pBuffer + 0xA, sizeof(oLength));
    if (oLength.m_auiValues[0] > 0x800) {
        TUINT8 *pOldBuffer = pBuffer;
        pBuffer = (TUINT8 *)TMemalign(0x40, (oLength.m_auiValues[0] + 0x7FF) & ~0x7FF);
        TUtil::MemCopy(pBuffer, pOldBuffer, 0x800);
        pFile->Read(pBuffer + 0x800, oLength.m_auiValues[0] - 0x800);
        TFree(pOldBuffer);
    }

    TUINT uiLeft = oLength.m_auiValues[0];
    TINT iNumFiles = 0;
    TUINT8 *pRecord = pBuffer;
    TUINT8 uiSize;
    while (uiLeft != 0) {
        uiSize = *pRecord;
        if (uiSize == 0) {
            uiLeft--;
            pRecord++;
        } else {
            TUINT8 uiFlags = pRecord[0x19];
            uiLeft -= uiSize;
            pRecord += uiSize;
            if (!(uiFlags & 2))
                iNumFiles++;
        }
    }

    m_iNumFiles = iNumFiles;
    m_pFiles = new (s_pMemBlock) ISO9660File[iNumFiles];

    uiLeft = oLength.m_auiValues[0];
    TINT iFile = 0;
    pRecord = pBuffer;
    while (uiLeft != 0) {
        uiSize = *pRecord;
        if (uiSize == 0) {
            uiLeft--;
            pRecord++;
        } else {
            uiLeft -= uiSize;
            if (pRecord[0x19] & 2) {
                pRecord += uiSize;
            } else {
                m_pFiles[iFile++].ReadFromBuffer(pRecord, uiSize);
                pRecord += uiSize;
            }
        }
    }

    TString8 strName;
    for (TINT i = 0; i < iFile - 1; i++) {
        strName = m_pFiles[i].GetName();
        for (TINT k = i + 1; k < iFile; k++) {
            if (strName.CompareNoCase(m_pFiles[k].GetName()) > 0) {
                ISO9660File::Swap(m_pFiles[i], m_pFiles[k]);
                strName = m_pFiles[i].GetName();
            }
        }
    }

    TFree(pBuffer);
}

void TISOFileSystem::ISO9660File::Swap(ISO9660File &a_rFile1, ISO9660File &a_rFile2)
{
    TCHAR szName[0x23];
    TUINT32 auiLocation[2];
    TUINT32 auiLength[2];
    TINT i;

    for (i = 0; i < 2; i++) {
        auiLocation[i] = a_rFile1.m_Location.m_auiValues[i];
        auiLength[i] = a_rFile1.m_Length.m_auiValues[i];
    }
    for (i = 0; i < 0x23; i++)
        szName[i] = a_rFile1.m_szName[i];

    for (i = 0; i < 2; i++) {
        a_rFile1.m_Location.m_auiValues[i] = a_rFile2.m_Location.m_auiValues[i];
        a_rFile1.m_Length.m_auiValues[i] = a_rFile2.m_Length.m_auiValues[i];
        a_rFile2.m_Location.m_auiValues[i] = auiLocation[i];
        a_rFile2.m_Length.m_auiValues[i] = auiLength[i];
    }
    for (i = 0; i < 0x23; i++) {
        a_rFile1.m_szName[i] = a_rFile2.m_szName[i];
        a_rFile2.m_szName[i] = szName[i];
    }
}

// Toshi's TBREAK: an instruction that isn't one stops the console.
#define TBREAK() __asm__ __volatile__(".long 1")

void TISOFileSystem::ISO9660File::ReadFromBuffer(TUINT8 *a_pBuffer, TUINT8 a_uiSize)
{
    TUINT8 uiNameLength = a_pBuffer[0x20];
    if (uiNameLength >= sizeof(m_szName)) {
        TDebug_FinalPrintf("!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
        TDebug_FinalPrintf("FATAL ERROR: File name too long:%s len:%d\n", a_pBuffer + 0x21, uiNameLength);
        TDebug_FinalPrintf("!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
        TBREAK();
    }

    memcpy(&m_Location, a_pBuffer + 0x2, sizeof(m_Location));
    memcpy(&m_Length, a_pBuffer + 0xA, sizeof(m_Length));
    memcpy(m_szName, a_pBuffer + 0x21, uiNameLength);

    // The name ends with a version (";1").
    for (TUINT8 i = 0; i < uiNameLength; i++) {
        if (m_szName[i] == ';') {
            m_szName[i] = '\0';
            return;
        }
    }
}

// The linker left this out; only the string is left of it.
TISOFileSystem::TISOFileSystem(const TCHAR *a_szName, const TString8 &a_rcFileName)
    : TFileSystem(a_szName)
{
    s_pMemBlock = TMemory::GetSingleton()->CreateMemBlock(0x10000, "ISOFileSystem", TNULL, 0);
}

TISOFileSystem::~TISOFileSystem()
{
    TFileManager::GetSingleton()->UnmountFileSystem(this);
    if (m_pFile)
        TFile::Destroy(m_pFile);
    delete[] m_pDirectories;
    TMemory::GetSingleton()->DestroyMemBlock(s_pMemBlock);
    s_pMemBlock = TNULL;
}

TFile *TISOFileSystem::CreateFile(const TString8 &a_rcFileName, TFILEMODE a_eFileMode)
{
    if ((a_eFileMode & TFILEMODE_READ) != TFILEMODE_READ)
        return TNULL;

    TISOFile *pFile = new TISOFile(this);
    if (pFile == TNULL)
        return TNULL;

    if (!pFile->Open(a_rcFileName, a_eFileMode)) {
        delete pFile;
        return TNULL;
    }
    return pFile;
}

void TISOFileSystem::DestroyFile(TFile *a_pFile)
{
    if (a_pFile) {
        static_cast<TISOFile *>(a_pFile)->Close();
        delete a_pFile;
    }
}

TString8 TISOFileSystem::MakeInternalPath(const TString8 &a_rcPath)
{
    TString8 strInternal(m_Prefix);
    TINT iLength = strInternal.Length();
    if (iLength > 0) {
        iLength--;
        TCHAR cLast = strInternal[iLength];
        if (cLast == '/' || cLast == '\\')
            strInternal.Truncate(iLength);
    }

    TString8 strPath = TFileManager::GetSingleton()->MakeAbsolutePath(a_rcPath);
    iLength = strPath.Length();
    for (TINT i = 0; i < iLength; i++) {
        if (strPath[i] == '/')
            strPath[i] = '\\';
    }
    strInternal += strPath;
    return strInternal;
}

TBOOL TISOFileSystem::GetSubISOFile(TISOFile *a_pFile, const TString8 &a_rcPath)
{
    TINT aiSlashes[16];
    TINT iNumSlashes = 0;
    for (TINT i = 0; i < a_rcPath.Length(); i++) {
        if (a_rcPath[i] == '\\')
            aiSlashes[iNumSlashes++] = i;
    }

    TINT iDirLength = 0;
    TINT iDirStart = 0;
    TINT iNameStart;
    if (iNumSlashes == 0 || iNumSlashes == 1) {
        iNameStart = 1;
    } else {
        iDirStart = aiSlashes[iNumSlashes - 2] + 1;
        iNameStart = aiSlashes[iNumSlashes - 1] + 1;
        iDirLength = aiSlashes[iNumSlashes - 1] - iDirStart;
    }

    TINT iDepth = 0;
    TString8 strName(a_rcPath.GetString(iNameStart));
    TString8 strDir;
    strDir.Copy(a_rcPath.GetString(iDirStart), iDirLength);

    ISO9660Directory *pDirectory = m_pDirectories;
    TString8 strSubDir;
    while (pDirectory != TNULL) {
        if (iDepth >= iNumSlashes - 1) {
            ISO9660File *pFile = pDirectory->GetFile(strName);
            if (pFile == TNULL)
                return TFALSE;
            a_pFile->SetSubISOFile(m_PVD.GetBytePos(pFile->GetLocation()), pFile->GetLength());
            return TTRUE;
        }
        strSubDir.Copy(TString8(a_rcPath.GetString(aiSlashes[iDepth] + 1)), aiSlashes[iDepth + 1] - aiSlashes[iDepth] - 1);
        iDepth++;
        pDirectory = pDirectory->GetSubDir(strSubDir);
    }
    return TFALSE;
}

TISOFile::TISOFile(TISOFileSystem *a_pFileSystem) : TFile(a_pFileSystem)
{
    m_uiStart = 0;
    m_uiLength = 0;
    m_iPosition = 0;
    m_iImagePosition = -1;
    m_iBufferSize = 0;
    m_iBufferPosition = -1;
    m_pBuffer = TNULL;
}

TISOFile::~TISOFile()
{
}

TBOOL TISOFile::Open(const TString8 &a_rcFileName, TFILEMODE a_eMode)
{
    TISOFileUser oUser;
    TISOFileSystem *pFileSystem = GetFileSystem();
    TString8 strPath = pFileSystem->MakeInternalPath(a_rcFileName);

    TUINT uiFlags = 0;
    if (a_eMode & 0x10)
        uiFlags = 0x10;
    if (a_eMode & 0x20)
        uiFlags |= 0x20;
    m_uiFlags = uiFlags;

    TBOOL bFound = pFileSystem->GetSubISOFile(this, strPath);
    if (!bFound)
        return TFALSE;

    if (!(m_uiFlags & 0x10))
        m_pBuffer = (TUINT8 *)TMemalign(0x40, BUFFER_SIZE);
    return bFound;
}

void TISOFile::Close()
{
    m_uiStart = 0;
    m_uiLength = 0;
    m_iPosition = 0;
    m_iImagePosition = -1;
    m_iBufferSize = 0;
    m_iBufferPosition = -1;
    if (m_pBuffer) {
        TFree(m_pBuffer);
        m_pBuffer = TNULL;
    }
}

TINT TISOFile::ReadUnbuffered(void *a_pDst, TINT a_iSize)
{
    if (m_iPosition + a_iSize > m_uiLength)
        a_iSize = m_uiLength - m_iPosition;

    if (m_iImagePosition != m_iPosition) {
        if (GetFileSystem()->GetISOFile()->Seek(m_uiStart + m_iPosition, TSEEK_SET) != TTRUE)
            return 0;
        m_iImagePosition = m_iPosition;
    }

    if (GetFileSystem()->GetISOFile()->Tell() != m_uiStart + m_iPosition)
        GetFileSystem()->GetISOFile()->Seek(m_uiStart + m_iPosition, TSEEK_SET);

    TINT iRead = GetFileSystem()->GetISOFile()->Read(a_pDst, a_iSize);
    if (iRead < 0)
        return 0;

    m_iImagePosition += iRead;
    m_iPosition = m_iImagePosition;
    return iRead;
}

TBOOL TISOFile::LoadBuffer(TINT a_iPosition)
{
    if (m_iBufferPosition != a_iPosition) {
        if (m_iImagePosition != a_iPosition) {
            if (GetFileSystem()->GetISOFile()->Seek(m_uiStart + a_iPosition, TSEEK_SET) != TTRUE)
                return TFALSE;
            m_iImagePosition = a_iPosition;
        }

        if (GetFileSystem()->GetISOFile()->Tell() != m_uiStart + a_iPosition)
            GetFileSystem()->GetISOFile()->Seek(m_uiStart + a_iPosition, TSEEK_SET);

        // Whole blocks of the image.
        TUINT uiLeft = m_uiLength - m_iImagePosition;
        TINT iSize = uiLeft < BUFFER_SIZE ? (uiLeft + 0x7FF) & ~0x7FF : BUFFER_SIZE;
        TINT iRead = GetFileSystem()->GetISOFile()->Read(m_pBuffer, iSize);
        if (iRead < 0)
            return TFALSE;

        m_iBufferPosition = a_iPosition;
        m_iBufferSize = iRead;
        m_iImagePosition += iRead;
    }
    return TTRUE;
}

TUINT TISOFile::Read(void *a_pDst, TUINT a_uiSize)
{
    TISOFileUser oUser;
    if (m_iPosition >= m_uiLength)
        return 0;
    if (m_iPosition + a_uiSize > m_uiLength)
        a_uiSize = m_uiLength - m_iPosition;
    if (m_pBuffer == TNULL)
        return ReadUnbuffered(a_pDst, a_uiSize);

    TINT iTotal = 0;
    TINT iCount;
    TINT iOffset;
    TINT iLastBlock = (m_iPosition + a_uiSize) & ~(BUFFER_SIZE - 1);
    TINT iBlock = m_iPosition & ~(BUFFER_SIZE - 1);
    if (((TUINT)a_pDst & 0xF) || (m_iPosition & 0xF)) {
        while (iBlock < iLastBlock) {
            if (!LoadBuffer(iBlock))
                return iTotal;
            iOffset = m_iPosition - iBlock;
            iCount = BUFFER_SIZE - (m_iPosition & (BUFFER_SIZE - 1));
            memcpy(a_pDst, m_pBuffer + iOffset, iCount);
            a_pDst = (TUINT8 *)a_pDst + iCount;
            iTotal += iCount;
            m_iPosition += iCount;
            iBlock += BUFFER_SIZE;
        }
        if (iTotal < (TINT)a_uiSize) {
            if (!LoadBuffer(iBlock))
                return iTotal;
            iOffset = m_iPosition - iBlock;
            iCount = TMath::Min((TINT)a_uiSize - iTotal, m_iBufferSize - iOffset);
            if (iCount > 0) {
                memcpy(a_pDst, m_pBuffer + iOffset, iCount);
                iTotal += iCount;
                m_iPosition += iCount;
            }
        }
    } else {
        // Whole blocks go straight to the destination.
        if (iBlock != iLastBlock) {
            if (iBlock == m_iBufferPosition) {
                iOffset = m_iPosition - iBlock;
                iCount = m_iBufferSize - iOffset;
                if (iCount > 0) {
                    memcpy(a_pDst, m_pBuffer + iOffset, iCount);
                    a_pDst = (TUINT8 *)a_pDst + iCount;
                    m_iPosition += iCount;
                    iTotal += iCount;
                }
            }
            iCount = iLastBlock - m_iPosition;
            if (iCount > 0) {
                TINT iRead = ReadUnbuffered(a_pDst, iCount);
                a_pDst = (TUINT8 *)a_pDst + iRead;
                iTotal += iRead;
                if (iRead != iCount)
                    return iTotal;
            }
            iBlock = iLastBlock;
        }
        if (iTotal != a_uiSize) {
            if (!LoadBuffer(iBlock))
                return iTotal;
            iOffset = m_iPosition - iBlock;
            iCount = TMath::Min((TINT)a_uiSize - iTotal, m_iBufferSize - iOffset);
            if (iCount > 0) {
                memcpy(a_pDst, m_pBuffer + iOffset, iCount);
                iTotal += iCount;
                m_iPosition += iCount;
            }
        }
    }
    return iTotal;
}

TUINT TISOFile::Write(const void *a_pSrc, TUINT a_uiSize)
{
    return 0;
}

TBOOL TISOFile::Seek(TINT a_iOffset, TSEEK a_eOrigin)
{
    TISOFileUser oUser;
    switch (a_eOrigin) {
    case TSEEK_SET:
        m_iPosition = a_iOffset;
        break;
    case TSEEK_CUR:
        m_iPosition += a_iOffset;
        break;
    case TSEEK_END:
        m_iPosition = m_uiLength - a_iOffset;
        break;
    }
    return TTRUE;
}

TINT TISOFile::GetSize()
{
    return m_uiLength;
}

TINT TISOFile::GetCChar()
{
    TUINT8 uiChar;
    if (Read(&uiChar, 1) != 1)
        return -1;
    return uiChar;
}

TINT TISOFile::GetWChar()
{
    TWCHAR wcChar;
    if (Read(&wcChar, 2) != 2)
        return -1;
    return wcChar;
}

TINT TISOFile::PutCChar(TCHAR a_cChar)
{
    return 0;
}

TINT TISOFile::PutWChar(TWCHAR a_wcChar)
{
    return 0;
}

TUINT TISOFile::Tell()
{
    return m_iPosition;
}

TINT TISOFile::VCPrintf(const TCHAR *a_szFormat, va_list a_vArgs)
{
    return 0;
}

TINT TISOFile::VWPrintf(const TWCHAR *a_wszFormat, va_list a_vArgs)
{
    return 0;
}

TBOOL TISOFileSystem::ToNative(const TString8 &a_rcPath, TNativeFileInfo &a_rOutInfo)
{
    TISOFile oFile(this);
    TString8 strPath = MakeInternalPath(a_rcPath);
    if (GetSubISOFile(&oFile, strPath)) {
        a_rOutInfo.InternalPath = m_oNativeInfo.InternalPath;
        a_rOutInfo.Offset = m_oNativeInfo.Offset + oFile.m_uiStart;
        a_rOutInfo.Length = oFile.m_uiLength;
        return TTRUE;
    }
    return TFALSE;
}
