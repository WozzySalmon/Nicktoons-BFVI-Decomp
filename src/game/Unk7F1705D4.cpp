// Unit 0x7F1705D4-0x7F171978: TMutexLock, TTRB, TTSFI, ported from Nicktoons Unite.

#include <new>
#include "toshi/TMutex.h"
#include "toshi/TTRB.h"
#include "toshi/TTSF.h"
#include "toshi/TFile.h"
#include "toshi/TCompress.h"
#include "toshi/TString8.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "game/TUnk800CFEA0.h"

extern "C" {
void *memset(void *a_pDst, int a_iValue, unsigned int a_uiSize);
int memcmp(const void *a_pA, const void *a_pB, unsigned int a_uiSize);
void fn_80013F34(void *a_pData, TUINT a_uiSize);
}

// --- TMutexLock ---

void TMutexLock::Create(TMutex *a_pMutex)
{
    m_pMutex = a_pMutex;
    m_pMutex->Lock();
}

void TMutexLock::Destroy()
{
    if (m_pMutex) {
        m_pMutex->Unlock();
        m_pMutex = TNULL;
    }
}

// --- TTRB ---

static inline const TINT &MinRef(const TINT &a_rA, const TINT &a_rB)
{
    return a_rA > a_rB ? a_rB : a_rA;
}

void *TTRB_DefAllocator(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData) __asm__("fn_7F170FEC");
void TTRB_DefDeallocator(TTRB::AllocType a_eType, void *a_pMem, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData) __asm__("fn_7F171014");

TTRB::t_MemoryFuncAlloc TTRB::s_cbDefAllocator = TTRB_DefAllocator;
TTRB::t_MemoryFuncDealloc TTRB::s_cbDefDeallocator = TTRB_DefDeallocator;
void *TTRB::s_pDefAllocatorUserData = TNULL;

TTRB::TTRB()
{
    m_pHeader = TNULL;
    m_pSYMB = TNULL;
    SetMemoryFunctions(s_cbDefAllocator, s_cbDefDeallocator, s_pDefAllocatorUserData);
}

TTRB::~TTRB()
{
    Close();
}

TTRB::ERROR TTRB::Load(const TCHAR *a_szFilePath, TUINT32 a_uiUnknown)
{
    if (m_oTTSFI.Open(a_szFilePath) != ERROR_OK)
        return ERROR_NO_HEADER;

    TFORM *pForm = (TFORM *)&m_oTTSFI.m_uiMagic;
    if (m_oTTSFI.m_uiMagic != TFOURCC('T', 'R', 'B', 'F')) {
        m_oTTSFI.Close();
        return ERROR_NOT_TRBF;
    }

    m_uiUnk = a_uiUnknown;

    if (!ProcessForm(m_oTTSFI, pForm)) {
        m_oTTSFI.Close();
        return ERROR_PARSE_ERROR;
    }

    m_oTTSFI.Close();
    return ERROR_OK;
}

void TTRB::Close()
{
    if (m_pHeader != TNULL) {
        for (TINT i = 0; i < m_pHeader->m_iSectionCount; i++) {
            if (GetSectionInfo(i)->m_pData != TNULL)
                m_fnMemDeallocator(AllocType_Data, GetSectionInfo(i)->m_pData, 0, 0, m_pMemUserData);
        }

        m_fnMemDeallocator(AllocType_Header, m_pHeader, 0, 0, m_pMemUserData);
        m_pHeader = TNULL;
    }

    DeleteSymbolTable();
    m_oTTSFI.Close();
}

TBOOL TTRB::ProcessForm(TTSFI &a_rTTSF, TFORM *a_pForm)
{
    RELCEntry aRelcEntries[512];
    const TTSF::Hunk *pHunk = &a_rTTSF.GetCurrentHunk();
    TINT iLeftSize = pHunk->m_uiSize - 4;

    a_rTTSF.PushForm();

    while (iLeftSize > 0) {
        if (a_rTTSF.ReadHunk() != ERROR_OK)
            return TFALSE;

        const TTSF::Hunk &rHunk = a_rTTSF.GetCurrentHunk();
        TUINT32 uiName = a_rTTSF.m_oCurrentHunk.m_uiName;
        TUINT32 uiSize = rHunk.m_uiSize;

        iLeftSize -= ((uiSize + 3) & ~3) + sizeof(TTSF::Hunk);

        switch (uiName) {
        case TFOURCC('F', 'O', 'R', 'M'): {
            TFORM oForm;
            a_rTTSF.ReadFORM(&oForm);
            if (!ProcessForm(a_rTTSF, &oForm))
                return TFALSE;
            break;
        }
        case TFOURCC('H', 'E', 'A', 'D'): {
            m_pHeader = (Header *)m_fnMemAllocator(AllocType_Header, sizeof(Header) + sizeof(SecInfo) * ((uiSize - 4) / 0xC), 0, 0, m_pMemUserData);
            m_pHeader->m_uiVersion = 0;
            a_rTTSF.ReadRaw(&m_pHeader->m_iSectionCount, sizeof(m_pHeader->m_iSectionCount));

            SecInfo *pSect = (SecInfo *)(m_pHeader + 1);
            for (TINT i = 0; i < m_pHeader->m_iSectionCount; i++, pSect++) {
                a_rTTSF.ReadRaw(pSect, 0xC);
                pSect->m_uiUnk2 = 0;
            }

            pSect = (SecInfo *)(m_pHeader + 1);
            for (TINT i = 0; i < m_pHeader->m_iSectionCount; i++, pSect++) {
                if (pSect->m_iAlignment == 0)
                    pSect->m_iAlignment = 32;
                pSect->m_pData = m_fnMemAllocator(AllocType_Data, pSect->m_uiSize, pSect->m_iAlignment, pSect->m_uiUnk2, m_pMemUserData);
            }

            a_rTTSF.SkipHunk();
            break;
        }
        case TFOURCC('H', 'D', 'R', 'X'): {
            m_pHeader = (Header *)m_fnMemAllocator(AllocType_Header, uiSize, 0, 0, m_pMemUserData);
            SecInfo *pSect = (SecInfo *)(m_pHeader + 1);
            a_rTTSF.ReadHunkData(m_pHeader);

            for (TINT i = 0; i < m_pHeader->m_iSectionCount; i++, pSect++) {
                if (pSect->m_iAlignment == 0)
                    pSect->m_iAlignment = 32;
                pSect->m_pData = m_fnMemAllocator(AllocType_Data, pSect->m_uiSize, pSect->m_iAlignment, pSect->m_uiUnk2, m_pMemUserData);
            }
            break;
        }
        case TFOURCC('S', 'E', 'C', 'T'): {
            SecInfo *pSect = (SecInfo *)(m_pHeader + 1);
            for (TINT i = 0; i < m_pHeader->m_iSectionCount; i++, pSect++) {
                if (pSect->m_pData != TNULL)
                    a_rTTSF.ReadRaw(pSect->m_pData, pSect->m_uiSize);
            }
            a_rTTSF.SkipHunk();
            break;
        }
        case TFOURCC('S', 'E', 'C', 'C'): {
            SecInfo *pSect = (SecInfo *)(m_pHeader + 1);
            for (TINT i = 0; i < m_pHeader->m_iSectionCount; i++, pSect++) {
                if (pSect->m_pData != TNULL)
                    a_rTTSF.ReadCompressed(pSect->m_pData, pSect->m_uiSize);
            }
            a_rTTSF.SkipHunk();
            break;
        }
        case TFOURCC('R', 'E', 'L', 'C'): {
            SecInfo *pSections = (SecInfo *)(m_pHeader + 1);
            TINT iRelocCount;
            TINT iRead = 0;
            a_rTTSF.ReadRaw(&iRelocCount, sizeof(iRelocCount));

            while (iRead < iRelocCount) {
                TINT iLeft = iRelocCount - iRead;
                TINT iMax = 512;
                TINT iCount = MinRef(iLeft, iMax);
                iRead += iCount;
                a_rTTSF.ReadRaw(aRelcEntries, iCount * sizeof(RELCEntry));

                for (TINT i = 0; i < iCount; i++) {
                    SecInfo *pHDRX1 = &pSections[aRelcEntries[i].m_iHDRX1];
                    SecInfo *pHDRX2;
                    if (m_pHeader->m_uiVersion <= 0x10000)
                        pHDRX2 = pHDRX1;
                    else
                        pHDRX2 = &pSections[aRelcEntries[i].m_iHDRX2];
                    *(TUINT *)((TUINT)pHDRX1->m_pData + aRelcEntries[i].m_uiOffset) += (TUINT)pHDRX2->m_pData;
                }
            }
            a_rTTSF.SkipHunk();
            break;
        }
        case TFOURCC('S', 'Y', 'M', 'B'):
            m_pSYMB = (SYMB *)m_fnMemAllocator(AllocType_Symbols, uiSize, 0, 0, m_pMemUserData);
            a_rTTSF.ReadHunkData(m_pSYMB);
            break;
        default:
            a_rTTSF.SkipHunk();
            break;
        }
    }

    SecInfo *pSect = (SecInfo *)(m_pHeader + 1);
    for (TINT i = 0; i < m_pHeader->m_iSectionCount; i++, pSect++) {
        if (pSect->m_pData != TNULL)
            fn_80013F34(pSect->m_pData, pSect->m_uiSize);
    }

    a_rTTSF.PopForm();
    return TTRUE;
}

void TTRB::DeleteSymbolTable()
{
    if (m_pSYMB != TNULL) {
        m_fnMemDeallocator(AllocType_Symbols, m_pSYMB, 0, 0, m_pMemUserData);
        m_pSYMB = TNULL;
    }
}

TUINT16 TTRB::HashString(const TCHAR *a_szString)
{
    TUINT16 uiHash = 0;
    while (*a_szString != '\0') {
        uiHash = *a_szString + uiHash * 31;
        a_szString++;
    }
    return uiHash;
}

TTRB::SecInfo *TTRB::GetSectionInfoList() const
{
    return (SecInfo *)(m_pHeader + 1);
}

TTRB::SecInfo *TTRB::GetSectionInfo(TINT a_iIndex) const
{
    return GetSectionInfoList() + a_iIndex;
}

TTRB::TTRBSymbol *TTRB::GetSymbol(TINT a_iIndex) const
{
    if (m_pSYMB == TNULL)
        return TNULL;
    if (a_iIndex < m_pSYMB->m_iSymbCount)
        return (TTRBSymbol *)(m_pSYMB + 1) + a_iIndex;
    return TNULL;
}

TINT TTRB::GetSymbolIndex(const TCHAR *a_szSymbolName)
{
    TINT iResult = -1;
    if (m_pSYMB != TNULL) {
        TINT i = 0;
        TUINT16 uiHash = HashString(a_szSymbolName);
        TTRBSymbol *pSymbol = GetSymbol(0);
        for (; i < m_pSYMB->m_iSymbCount; i++, pSymbol++) {
            if (pSymbol->m_uiNameHash == uiHash) {
                if (TStringManager::String8Compare(a_szSymbolName, GetSymbolName(pSymbol), -1) == 0) {
                    iResult = i;
                    goto done;
                }
            }
        }
        iResult = -1;
    }
done:
    return iResult;
}

TTRB::TTRBSymbol *TTRB::GetSymbol(const TCHAR *a_szSymbolName)
{
    TINT iIndex = GetSymbolIndex(a_szSymbolName);
    if (iIndex == -1)
        return TNULL;
    return GetSymbol(iIndex);
}

const TCHAR *TTRB::GetSymbolName(TTRBSymbol *a_pSymbol) const
{
    if (m_pSYMB == TNULL)
        return TNULL;
    return (const TCHAR *)m_pSYMB + (m_pSYMB->m_iSymbCount * sizeof(TTRBSymbol) + sizeof(SYMB)) + a_pSymbol->m_iNameOffset;
}

void *TTRB::GetSymbolAddress(TTRBSymbol &a_rSymbol)
{
    return (void *)(a_rSymbol.m_uiDataOffset + (TUINT)GetSectionInfo(a_rSymbol.m_iHDRX)->m_pData);
}

void *TTRB::GetSymbolAddress(const TCHAR *a_szSymbolName)
{
    TTRBSymbol *pSymbol = GetSymbol(a_szSymbolName);
    if (pSymbol == TNULL)
        return TNULL;
    return GetSymbolAddress(*pSymbol);
}

void TTRB::SetMemoryFunctions(t_MemoryFuncAlloc a_fnAlloc, t_MemoryFuncDealloc a_fnDealloc, void *a_pUserData)
{
    m_fnMemAllocator = a_fnAlloc;
    m_fnMemDeallocator = a_fnDealloc;
    m_pMemUserData = a_pUserData;
}

void *TTRB_DefAllocator(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData)
{
    return TMemalign(a_iAlignment, a_uiSize, TNULL);
}

void TTRB_DefDeallocator(TTRB::AllocType a_eType, void *a_pMem, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData)
{
    TFree(a_pMem);
}

TUINT32 TTRB::GetHeaderSize(TUINT32 a_uiCount)
{
    return sizeof(SecInfo) * a_uiCount + sizeof(Header);
}

TUINT32 TTRB::GetSymbolTableSize(TUINT32 a_uiCount)
{
    return sizeof(TTRBSymbol) * a_uiCount + sizeof(SYMB);
}

// --- TTSFI ---

extern const TCHAR lbl_80136CFC[4] = { 'T', 'S', 'F', 'L' };
extern const TCHAR lbl_80136D00[4] = { 'T', 'S', 'F', 'B' };
TCHAR lbl_80135698[4] = { 0, 0, 0, 0 };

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

    if (memcmp(&m_oHeader, lbl_80136CFC, 4) == 0) {
        m_eEndianess = Endianess_Little;
        m_oHeader.m_uiMagic = TFOURCC('T', 'S', 'F', 'L');
    } else {
        if (memcmp(&m_oHeader, lbl_80136D00, 4) != 0)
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
        m_uiReadPos += m_pFile->Read(lbl_80135698, uiPad);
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

// --- TUnk800CFEA0 ---

TUnk800CFEA0::TUnk800CFEA0()
{
    m_iUnk00 = 0;
    TUtil::MemSet(m_aUnk04, 0, sizeof(m_aUnk04));
}

TUnk800CFEA0::~TUnk800CFEA0()
{
}

TUnk800CFEA0 lbl_800CFEA0;
