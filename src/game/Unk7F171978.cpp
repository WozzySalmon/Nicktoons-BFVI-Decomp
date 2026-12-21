// Unit 0x7F171978-0x7F171FAC: TUtil (include/toshi/TUtil.h) and TVector2
// (include/toshi/TVector2.h), ported from Nicktoons Unite.

#include <new>
#include "toshi/TUtil.h"
#include "toshi/TLogFile.h"
#include "toshi/TFile.h"
#include "toshi/TFreeList.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "toshi/TVector2.h"
#include <string.h>

extern "C" {
void *memmove(void *a_pDst, const void *a_pSrc, unsigned int a_uiSize);
void *memset(void *a_pDst, int a_iValue, unsigned int a_uiSize);
int memcmp(const void *a_pA, const void *a_pB, unsigned int a_uiSize);
TFLOAT fn_7F1E897C(TFLOAT a_fValue); // sqrtf
}

class TKernelInterface {
public:
    static TBOOL Create();
    static void Destroy();
};

class TUnk80135688 {
public:
    static TBOOL Create() __asm__("fn_7F16FA74");
    static void Destroy();
};

class TMath {
public:
    static void SinCos(TFLOAT a_fAngle, TFLOAT &a_rfSin, TFLOAT &a_rfCos) __asm__("fn_7F16A050");
};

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

TBOOL TUtil::ToshiCreate(const TCHAR *a_szCommandLine, TUINT a_uiHeapSize, TUINT a_uiReservedSize)
{
    TMemory::Initialise(a_uiHeapSize, a_uiReservedSize);
    TKernelInterface::Create();
    TFileManager::Create();
    TUnk80135688::Create();
    Create();
    return TTRUE;
}

void TUtil::ToshiDestroy()
{
    TFreeList::DeinitialiseAll();
    Destroy();
    TUnk80135688::Destroy();
    TFileManager::Destroy();
    TKernelInterface::Destroy();
    TMemory::Deinitialise();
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

void TUtil::LogUninitialise()
{
    if (GetCurrentLogFile())
        GetCurrentLogFile()->Close();

    if (m_pDefaultLogFile) {
        delete m_pDefaultLogFile;
        m_pDefaultLogFile = TNULL;
    }

    m_pCurrentLogFile = TNULL;
}

TLogFile *TUtil::GetCurrentLogFile()
{
    return ms_pSingleton->m_pCurrentLogFile;
}

void TUtil::Log(const TCHAR *a_szFormat, ...)
{
    if (ms_pSingleton->m_pCurrentLogFile) {
        TCHAR szString[0x800];
        va_list vArgs;
        va_start(vArgs, a_szFormat);
        TStringManager::String8FormatV(szString, sizeof(szString), a_szFormat, vArgs);
        va_end(vArgs);

        GetCurrentLogFile()->Log(LogType_Info, "Toshi", "Kernel", szString);
        LogEvent oEvent;
        oEvent.m_pFile = GetCurrentLogFile();
        oEvent.m_eType = LogType_Info;
        oEvent.m_szString = szString;
        ms_pSingleton->m_LogEmitter.Throw(&oEvent);
    }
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

// TVector2 (originally TVector2.cpp, merged into this split)

const TVector2 TVector2::VEC_ZERO(0, 0);
const TVector2 TVector2::VEC_POSX(1, 0);
const TVector2 TVector2::VEC_POSY(0, 1);
const TVector2 TVector2::VEC_NEGX(-1, 0);
const TVector2 TVector2::VEC_NEGY(0, -1);

TFLOAT TVector2::Magnitude() const
{
    return fn_7F1E897C(x * x + y * y);
}

TFLOAT TVector2::NormalizeMag()
{
    TFLOAT fMagSq = x * x + y * y;
    TFLOAT fMag = 0.0f;
    if (fMagSq == 0.0f) {
        Set(1.0f, 0.0f);
    } else {
        TFLOAT fOneOverMag = 1.0f / fn_7F1E897C(fMagSq);
        fMag = 1.0f / fOneOverMag;
        Set(x * fOneOverMag, y * fOneOverMag);
    }
    return fMag;
}

void TVector2::Rotate(TFLOAT a_fAngle)
{
    TFLOAT fSin, fCos;
    TMath::SinCos(a_fAngle, fSin, fCos);
    TFLOAT fNewX = x * fCos + y * fSin;
    y = y * fCos - x * fSin;
    x = fNewX;
}
