// Unit 0x7F18FCB0-0x7F1901C0: TCompress (include/toshi/TCompress.h), Toshi's
// unpacking, as in OpenBarnyard.

#include <new>
#include "toshi/TCompress.h"
#include "toshi/TFile.h"
#include "toshi/TMath.h"
#include <string.h>

#define READBUFFERSIZE 0x400

// The file is read through a small buffer on Decompress's stack.
static TUINT8 *s_pReadPos = TNULL;
static TUINT8 *s_pReadBuffer = TNULL;
static TUINT8 *s_pReadEnd = TNULL;
static TINT s_iFileLeft = 0; // compressed bytes not yet in the buffer

// Copies the rest of the buffer to a_pDst, fills the buffer again and copies
// more of it, a_iSize bytes together. Returns the number of bytes copied.
TINT RefillAndRead(TFile *a_pFile, void *a_pDst, TINT a_iSize) __asm__("fn_7F18FCB0");
TINT RefillAndRead(TFile *a_pFile, void *a_pDst, TINT a_iSize)
{
    TINT iBuffered = s_pReadEnd - s_pReadPos;
    TINT iTotal = iBuffered;
    if (iBuffered > 0) {
        memcpy(a_pDst, s_pReadPos, iBuffered);
        a_pDst = (TUINT8 *)a_pDst + iBuffered;
    }

    TINT iToRead = TMath::Min(s_iFileLeft, READBUFFERSIZE);
    TINT iRead = a_pFile->Read(s_pReadBuffer, iToRead);
    s_pReadPos = s_pReadBuffer;
    s_pReadEnd = s_pReadBuffer + iRead;
    s_iFileLeft -= iToRead;

    iBuffered = a_iSize - iBuffered;
    iBuffered = TMath::Min(iBuffered, iRead);
    iTotal += iBuffered;
    memcpy(a_pDst, s_pReadPos, iBuffered);
    s_pReadPos = s_pReadBuffer + iBuffered;
    return iTotal;
}

TINT ReadBuffered(TFile *a_pFile, void *a_pDst, TINT a_iSize) __asm__("fn_7F18FDC4");
TINT ReadBuffered(TFile *a_pFile, void *a_pDst, TINT a_iSize)
{
    if (a_iSize > s_pReadEnd - s_pReadPos)
        return RefillAndRead(a_pFile, a_pDst, a_iSize);

    memcpy(a_pDst, s_pReadPos, a_iSize);
    s_pReadPos += a_iSize;
    return a_iSize;
}

TINT ReadByte(TFile *a_pFile, TUINT8 *a_pDst) __asm__("fn_7F18FE28");
TINT ReadByte(TFile *a_pFile, TUINT8 *a_pDst)
{
    if (s_pReadPos >= s_pReadEnd)
        return RefillAndRead(a_pFile, a_pDst, 1);

    *a_pDst = *s_pReadPos;
    s_pReadPos++;
    return 1;
}

TINT TCompress::GetHeader(TFile *a_pFile, Header &a_rHeader)
{
    TUINT uiPosition = a_pFile->Tell();
    if (a_pFile->Read(&a_rHeader, sizeof(Header)) != sizeof(Header)) {
        a_pFile->Seek(uiPosition, TSEEK_SET);
        return ERROR_WRONG_HEADERSIZE;
    }
    if (a_rHeader.m_uiMagic != 0x43455442) {
        a_pFile->Seek(uiPosition, TSEEK_SET);
        return ERROR_WRONG_MAGIC;
    }
    return ERROR_OK;
}

// Copies a_iSize bytes from a_iOffset bytes back in the output. Returns the
// bytes read from the file: none.
TINT CopyFromOutput(TUINT8 *&a_rpDst, TINT a_iSize, TINT a_iOffset) __asm__("fn_7F190148");
// The same from the file.
TINT CopyFromFile(TFile *a_pFile, TUINT8 *&a_rpDst, TINT a_iSize) __asm__("fn_7F190180");

TINT TCompress::Decompress(TFile *a_pFile, Header *a_pHeader, TUINT8 *a_pBuffer, TUINT32 a_uiSize)
{
    TUINT8 aBuffer[READBUFFERSIZE + 16];
    s_pReadEnd = s_pReadBuffer = s_pReadPos = (TUINT8 *)(((TUINT)aBuffer + 15) & ~15);
    s_iFileLeft = a_pHeader->m_uiCompressedSize;
    TUINT8 *pDst = a_pBuffer;

    if (a_pHeader->m_uiMagic != 0x43455442)
        return ERROR_WRONG_MAGIC;
    if (a_pHeader->m_uiVersion != 0x10002)
        return ERROR_WRONG_VERSION;
    if ((TINT)a_pHeader->m_uiSize > (TINT)a_uiSize)
        return ERROR_WRONG_SIZE;

    TINT iLeft = a_pHeader->m_uiCompressedSize;
    while (iLeft != 0) {
        TBOOL bNoOffset;
        TINT iSize;
        TINT iOffset;
        iLeft -= GetCommand(a_pFile, bNoOffset, iSize, iOffset);
        if (!bNoOffset)
            iLeft -= CopyFromOutput(pDst, iSize, iOffset);
        else
            iLeft -= CopyFromFile(a_pFile, pDst, iSize);
    }
    return pDst - a_pBuffer;
}

TINT TCompress::GetCommand(TFile *a_pFile, TBOOL &a_rbNoOffset, TINT &a_riSize, TINT &a_riOffset)
{
    TUINT8 auiBytes[2];
    TINT iRead = ReadByte(a_pFile, &auiBytes[0]);
    if (auiBytes[0] & 0x80)
        a_rbNoOffset = TTRUE;
    else
        a_rbNoOffset = TFALSE;
    if (auiBytes[0] & 0x40) {
        iRead += ReadByte(a_pFile, &auiBytes[1]);
        a_riSize = (((auiBytes[0] & 0x3F) << 8) | auiBytes[1]) + 1;
    } else {
        a_riSize = (auiBytes[0] & 0x3F) + 1;
    }

    if (!a_rbNoOffset) {
        iRead += ReadByte(a_pFile, &auiBytes[0]);
        if (auiBytes[0] & 0x80) {
            iRead += ReadByte(a_pFile, &auiBytes[1]);
            a_riOffset = (((auiBytes[0] & 0x7F) << 8) | auiBytes[1]) + 1;
        } else {
            a_riOffset = (auiBytes[0] & 0x7F) + 1;
        }
    } else {
        a_riOffset = 0;
    }
    return iRead;
}

TINT CopyFromOutput(TUINT8 *&a_rpDst, TINT a_iSize, TINT a_iOffset)
{
    TUINT8 *pSrc = a_rpDst - a_iOffset;
    for (TINT i = 0; i < a_iSize; i++)
        *a_rpDst++ = *pSrc++;
    return 0;
}

TINT CopyFromFile(TFile *a_pFile, TUINT8 *&a_rpDst, TINT a_iSize)
{
    TINT iRead = ReadBuffered(a_pFile, a_rpDst, a_iSize);
    a_rpDst += iRead;
    return iRead;
}
