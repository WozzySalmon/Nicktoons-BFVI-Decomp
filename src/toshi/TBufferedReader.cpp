// Unit 0x7F192BF0-0x7F192FC0: TBufferedReader (include/toshi/TBufferedReader.h), a
// buffered reader.

#include <new>
#include "toshi/TFile.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "toshi/TBufferedReader.h"

// Nintendo's SDK: writes a range out of the data cache.
extern "C" void DCFlushRange(void *a_pStart, TUINT a_uiSize); // DCStoreRange or DCFlushRange

TBufferedReader::TBufferedReader(TINT a_iSize, TINT a_iAlignment)
    : m_pBuffer(TNULL), m_iBufferSize(a_iSize), m_iAlignment(a_iAlignment), m_iBufferPos(0), m_eMode(MODE_CLOSED),
      m_pUserData(TNULL), m_fnWrite(TNULL), m_fnRead(TNULL), m_fnSeek(TNULL)
{
    m_pBuffer = TMemalign(a_iAlignment, a_iSize, TNULL);
}

TBufferedReader::~TBufferedReader()
{
    TFree(m_pBuffer);
}

void TBufferedReader::Open(TINT a_eMode, TINT a_iFileSize, void *a_pUserData)
{
    m_pUserData = a_pUserData;
    m_eMode = a_eMode;
    m_iBufferPos = (a_eMode == MODE_READ) ? m_iBufferSize : 0;
    m_iFileSize = a_iFileSize;
    m_iFilePos = 0;
    m_iPosition = 0;
}

void TBufferedReader::Close()
{
    if (m_eMode == MODE_WRITE && m_iBufferPos > 0)
        m_fnWrite(m_pBuffer, m_iBufferPos, m_pUserData);
    m_eMode = MODE_CLOSED;
    m_pUserData = TNULL;
}

TINT TBufferedReader::Read(void *a_pBuffer, TINT a_iSize)
{
    TUINT8 *pDst = (TUINT8 *)a_pBuffer;
    if (Tell() + a_iSize > m_iFileSize)
        a_iSize = m_iFileSize - Tell();
    if (a_iSize == 0)
        return 0;

    if (m_iBufferPos + a_iSize <= m_iBufferSize) {
        TUtil::MemCopy(pDst, (TUINT8 *)m_pBuffer + m_iBufferPos, a_iSize);
        DCFlushRange(pDst, a_iSize);
        m_iBufferPos += a_iSize;
    } else {
        TINT iCount = m_iBufferSize - m_iBufferPos;
        if (iCount > 0) {
            TUtil::MemCopy(pDst, (TUINT8 *)m_pBuffer + m_iBufferPos, iCount);
            DCFlushRange(pDst, iCount);
            pDst += iCount;
        }
        iCount = a_iSize - iCount;
        if (iCount >= m_iBufferSize) {
            for (;;) {
                m_iFilePos += m_fnRead(m_pBuffer, m_iBufferSize, m_pUserData);
                if (iCount > m_iBufferSize) {
                    TUtil::MemCopy(pDst, m_pBuffer, m_iBufferSize);
                    DCFlushRange(pDst, m_iBufferSize);
                    pDst += m_iBufferSize;
                    iCount -= m_iBufferSize;
                } else {
                    TUtil::MemCopy(pDst, m_pBuffer, iCount);
                    DCFlushRange(pDst, iCount);
                    m_iBufferPos = iCount;
                    break;
                }
            }
        } else {
            m_iFilePos += m_fnRead(m_pBuffer, m_iBufferSize, m_pUserData);
            TUtil::MemCopy(pDst, m_pBuffer, iCount);
            DCFlushRange(pDst, iCount);
            m_iBufferPos = iCount;
        }
    }
    m_iPosition += a_iSize;
    return a_iSize;
}

TINT TBufferedReader::Tell()
{
    return m_iPosition;
}

void TBufferedReader::Seek(TINT a_iOrigin, TINT a_iOffset)
{
    TINT iBlock = 0;
    TINT iPosition = 0;
    switch (a_iOrigin) {
    case TSEEK_SET:
        iPosition = a_iOffset;
        break;
    case TSEEK_CUR:
        iPosition = Tell() + a_iOffset;
        break;
    case TSEEK_END: // from the end: not supported
        break;
    }

    if (iPosition / m_iBufferSize * m_iBufferSize == m_iPosition / m_iBufferSize * m_iBufferSize) {
        m_iBufferPos += iPosition - m_iPosition;
        m_iPosition = iPosition;
    } else {
        iBlock = iPosition / m_iBufferSize * m_iBufferSize;
        m_iFilePos = iBlock;
        m_fnSeek(0, iBlock, m_pUserData);
        m_iBufferPos = iPosition - m_iFilePos;
        m_iPosition = m_iFilePos + m_iBufferPos;
        m_iFilePos += m_fnRead(m_pBuffer, m_iBufferSize, m_pUserData);
    }
}
