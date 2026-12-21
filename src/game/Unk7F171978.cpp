// Unit 0x7F171978: TUtil (include/toshi/TUtil.h), ported from Nicktoons Unite.
// Remaining functions in this unit are still original bytes until matched.

#include <new>
#include "toshi/TUtil.h"
#include "toshi/TLogFile.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include <string.h>

extern "C" {
void *memmove(void *a_pDst, const void *a_pSrc, unsigned int a_uiSize);
void *memset(void *a_pDst, int a_iValue, unsigned int a_uiSize);
int memcmp(const void *a_pA, const void *a_pB, unsigned int a_uiSize);
}

TUINT32 TUtil::s_aiCRC32LUT[256];

TBOOL TUtil::Create()
{
    new TUtil;
    ms_pSingleton->LogInitialise();
    ms_pSingleton->CRCInitialise();
    return TTRUE;
}

void TUtil::Destroy()
{
    ms_pSingleton->LogUninitialise();
    if (ms_pSingleton)
        delete ms_pSingleton;
}

TUtil::TUtil()
    : m_pDefaultLogFile(TNULL), m_pCurrentLogFile(TNULL), m_LogEmitter(this)
{
}

TUtil::~TUtil()
{
}

void *TUtil::MemCopy(void *a_pDst, const void *a_pSrc, TUINT a_uiSize)
{
    return memcpy(a_pDst, a_pSrc, a_uiSize);
}

void *TUtil::MemMove(void *a_pDst, const void *a_pSrc, TUINT a_uiSize)
{
    return memmove(a_pDst, a_pSrc, a_uiSize);
}

void *TUtil::MemSet(void *a_pDst, TINT a_iValue, TUINT a_uiSize)
{
    return memset(a_pDst, a_iValue, a_uiSize);
}

void *TUtil::MemClear(void *a_pDst, TUINT a_uiSize)
{
    return memset(a_pDst, 0, a_uiSize);
}

TINT TUtil::MemCompare(const void *a_pA, const void *a_pB, TUINT a_uiSize)
{
    return memcmp(a_pA, a_pB, a_uiSize);
}

TBOOL TUtil::LogInitialise()
{
    m_pDefaultLogFile = TNULL;
    m_pCurrentLogFile = TNULL;
    return TFALSE;
}

TLogFile *TUtil::GetCurrentLogFile()
{
    return ms_pSingleton->m_pCurrentLogFile;
}

void TUtil::CRCInitialise()
{
    TUINT32 uiCRC;
    TUINT32 uiPoly = 0xEDB88320;
    for (TINT i = 0; i < 256; i++) {
        uiCRC = i;
        for (TINT j = 8; j > 0; j--) {
            if (uiCRC & 1)
                uiCRC = (uiCRC >> 1) ^ uiPoly;
            else
                uiCRC >>= 1;
        }
        s_aiCRC32LUT[i] = uiCRC;
    }
}

TUINT32 TUtil::CRC32(void *a_pBuffer, TUINT32 a_uiLength)
{
    TUINT8 *pBytes = (TUINT8 *)a_pBuffer;
    TUINT32 uiCRC = 0;
    for (TUINT32 i = 0; i < a_uiLength; i++) {
        TUINT8 c = *pBytes++;
        uiCRC = (uiCRC >> 8) ^ s_aiCRC32LUT[c ^ (uiCRC & 0xff)];
    }
    return ~uiCRC;
}
