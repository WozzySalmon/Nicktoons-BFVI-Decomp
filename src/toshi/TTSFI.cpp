// Unit 0x7F171050-0x7F171860: TTSFI, as in Nicktoons Unite!.

#include <new>
#include "toshi/TTSF.h"
#include "toshi/TFile.h"
#include "toshi/TCompress.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"

extern "C" {
void *memset(void *a_pDst, int a_iValue, unsigned int a_uiSize);
int memcmp(const void *a_pA, const void *a_pB, unsigned int a_uiSize);
void DCFlushRange(void *a_pData, TUINT a_uiSize);
}

extern const TCHAR g_acMagicTSFL[4] = { 'T', 'S', 'F', 'L' };

extern const TCHAR g_acMagicTSFB[4] = { 'T', 'S', 'F', 'B' };

TCHAR g_acTSFIPad[4] = { 0, 0, 0, 0 };

TTSFI::TTSFI()
{
    m_pFile = TNULL;
    m_uiFileInfoCount = 0;
    m_bExternalFile = TFALSE;
    m_uiReadPos = 0;
    memset(m_aFileInfo, 0, sizeof(m_aFileInfo));
    memset(&m_uiMagic, 0, sizeof(m_uiMagic));
    memset(&m_oCurrentHunk, 0, sizeof(m_oCurrentHunk));
}

TTSFI::~TTSFI()
{
    Close();
}

TUINT32 TTSFI::Open(const TCHAR *a_szFilePath)
{
    TUINT32 uiResult = Open(TFile::Create(a_szFilePath, 1));
    m_bExternalFile = TFALSE;
    return uiResult;
}

TUINT32 TTSFI::Open(TFile *a_pFile)
{
    m_pFile = a_pFile;
    m_uiFileInfoCount = 0;
    m_bExternalFile = TFALSE;

    if (a_pFile == TNULL)
        return 6;

    m_bExternalFile = TTRUE;
    m_pFile->Read(&m_oHeader, sizeof(m_oHeader));
    m_uiReadPos = 0;

    if (memcmp(&m_oHeader, g_acMagicTSFL, 4) == 0) {
        m_eEndianess = Endianess_Little;
        m_oHeader.m_uiMagic = TFOURCC('T', 'S', 'F', 'L');
    } else {
        if (memcmp(&m_oHeader, g_acMagicTSFB, 4) != 0)
            return 7;
        m_eEndianess = Endianess_Big;
        m_oHeader.m_uiMagic = TFOURCC('T', 'S', 'F', 'B');
    }

    m_oHeader.m_uiFileSize = ConvertEndian32(m_oHeader.m_uiFileSize);

    m_uiReadPos += m_pFile->Read(&m_uiMagic, 4);

    m_uiMagic = ConvertEndian32(m_uiMagic);

    m_oCurrentHunk = *(Hunk *)&m_oHeader;
    PushForm();
    return 0;
}

void TTSFI::Close()
{
    PopForm();
    if (m_pFile != TNULL && !m_bExternalFile)
        m_pFile->Destroy();

    m_pFile = TNULL;
    m_uiFileInfoCount = 0;
    m_bExternalFile = TFALSE;
}

TUINT8 TTSFI::ReadHunk()
{
    m_pFile->Read(&m_oCurrentHunk, sizeof(m_oCurrentHunk));

    m_oCurrentHunk.m_uiName = ConvertEndian32(m_oCurrentHunk.m_uiName);
    m_oCurrentHunk.m_uiSize = ConvertEndian32(m_oCurrentHunk.m_uiSize);

    m_uiReadPos = 0;
    return 0;
}

TUINT8 TTSFI::ReadFORM(TFORM *a_pForm)
{
    if (IsCurrentHunk(TFOURCC('F', 'O', 'R', 'M')) == TFALSE)
        return 4;

    m_uiReadPos += m_pFile->Read(a_pForm, sizeof(TFORM));
    return 0;
}

TUINT8 TTSFI::ReadHunkData(void *a_pDst)
{
    if (IsCurrentHunk(TFOURCC('F', 'O', 'R', 'M')) == TTRUE)
        return 5;

    m_uiReadPos += m_pFile->Read(a_pDst, m_oCurrentHunk.m_uiSize);
    ReadAlignmentPad();
    return 0;
}

TUINT32 TTSFI::ReadAlignmentPad()
{
    TUINT32 uiPad = m_pFile->Tell() & 3;
    if (uiPad != 0) {
        uiPad = 4 - uiPad;
        m_uiReadPos += m_pFile->Read(g_acTSFIPad, uiPad);
    }
    return uiPad;
}

TUINT32 TTSFI::ReadRaw(void *a_pDst, TUINT32 a_uiSize)
{
    TUINT32 uiRead = m_pFile->Read(a_pDst, a_uiSize);
    m_uiReadPos += uiRead;
    return uiRead;
}

TINT TTSFI::ReadCompressed(void *a_pBuffer, TUINT32 a_uiSize)
{
    TCompress::Header oHeader;

    if (TCompress::GetHeader(m_pFile, oHeader) != 0)
        return 0;

    TINT iResult = TCompress::Decompress(m_pFile, &oHeader, (TUINT8 *)a_pBuffer, a_uiSize);
    m_uiReadPos += oHeader.m_uiCompressedSize + sizeof(TCompress::Header);
    return iResult;
}

TUINT8 TTSFI::SkipHunk()
{
    Hunk &rHunk = m_oCurrentHunk;
    m_pFile->Seek(((rHunk.m_uiSize + 3) & ~3) - m_uiReadPos, TSEEK_CUR);
    m_uiReadPos = (rHunk.m_uiSize + 3) & ~3;
    return 0;
}

TUINT32 TTSFI::PushForm()
{
    if (IsCurrentHunk(TFOURCC('F', 'O', 'R', 'M')) != TTRUE &&
        IsCurrentHunk(TFOURCC('T', 'S', 'F', 'L')) != TTRUE &&
        IsCurrentHunk(TFOURCC('T', 'S', 'F', 'B')) != TTRUE)
        return 4;

    m_aFileInfo[m_uiFileInfoCount].m_uiFileStartOffset = m_pFile->Tell() - 4;
    m_aFileInfo[m_uiFileInfoCount].m_uiFileSize = m_oCurrentHunk.m_uiSize;
    m_uiFileInfoCount++;
    return 0;
}

TUINT32 TTSFI::PopForm()
{
    if ((TINT)m_uiFileInfoCount <= 0)
        return 8;

    m_uiFileInfoCount--;
    m_oCurrentHunk.m_uiSize = m_aFileInfo[m_uiFileInfoCount].m_uiFileSize;
    m_uiReadPos = m_pFile->Tell() - m_aFileInfo[m_uiFileInfoCount].m_uiFileStartOffset;
    return SkipHunk();
}
