// The sound banks loaded from .fsb files, and the game's two memory pools.
#include <new>
#include "toshi/Defines.h"
#include "toshi/TString8.h"
#include "toshi/TFile.h"
#include "toshi/TMemory.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/T2RedBlackTree.h"
#include "toshi/TThread.h"

class TUnk7F020990 {
public:
    void Unk7F020FAC() __asm__("fn_7F020FAC");
};

void TUnk7F020990::Unk7F020FAC() {}

// The virtual-memory area that main.dol maps (address and size).
extern void *g_pVirtualMemory __asm__("lbl_80196B40");
extern TUINT g_uiVirtualMemorySize __asm__("lbl_80196B44");

// The game's memory pools ("POOL_FrequentAllocations", "POOL_VirtualMemory").
struct APoolInfo {
    const TCHAR *m_szName;
    TINT m_iParent;
    TUINT m_uiSize;
};

static const APoolInfo s_aPools[2] = {
    { "POOL_FrequentAllocations", 0, 0x40000 },
    { "POOL_VirtualMemory", 1, 0 },
};

struct SPoolInit {
    TINT m_iValue;
    TUINT8 m_aPad[8];
    SPoolInit() : m_iValue(0) {}
};

SPoolInit g_oPoolInit __asm__("lbl_800ADA44");
TMemory::MemBlock *Unk7F175EFC() __asm__("fn_7F175EFC");
TMemory::MemBlock *g_apPoolBlocks[2] __asm__("lbl_801361A0") = { Unk7F175EFC(), Unk7F175EFC() };
TUnk800AEA30 g_aPoolAllocators[2] __asm__("lbl_800ADA48");

void CreatePool(TINT a_iPool)
{
    TMemory::MemBlock *pParent = TNULL;
    if (s_aPools[a_iPool].m_iParent != a_iPool)
        pParent = g_apPoolBlocks[s_aPools[a_iPool].m_iParent];

    TMemory::MemBlock *pBlock =
        TMemory::GetSingleton()->CreateMemBlock(s_aPools[a_iPool].m_uiSize, s_aPools[a_iPool].m_szName, pParent, 0);
    g_apPoolBlocks[a_iPool] = pBlock;
    TUnk800AEA30 *pAllocator = &g_aPoolAllocators[a_iPool];
    pAllocator->m_pMemBlock = pBlock;
}

void DestroyPool(TINT a_iPool)
{
    TMemory::GetSingleton()->DestroyMemBlock(g_apPoolBlocks[a_iPool]);
    g_apPoolBlocks[a_iPool] = Unk7F175EFC();
    TUnk800AEA30 *pAllocator = &g_aPoolAllocators[a_iPool];
    pAllocator->m_pMemBlock = TNULL;
}

struct ASoundBankEntry {
    TUINT32 m_uiFlags; // 0x0
    TINT m_iHandle;    // 0x4
    TINT m_iIndex;     // 0x8
};

// Gives the other threads and the loading screen their turn while FMOD works.
class TUnk7F28E5DC {
public:
    void Unk7F18EDCC() __asm__("fn_7F18EDCC");
};
class TUnk80196104 {
public:
    void Unk7F1794D0(TBOOL a_bFlag) __asm__("fn_7F1794D0");
};
extern TUnk7F28E5DC *lbl_80135778 __asm__("lbl_80135778");
extern TUnk80196104 *lbl_801356F0 __asm__("lbl_801356F0");

TINT Unk7F1AD210(TINT a_iFSB) __asm__("fn_7F1AD210");
void Unk7F1AC980(TINT a_iFSB) __asm__("fn_7F1AC980");
TINT Unk7F1B7900(TINT a_iFSB) __asm__("fn_7F1B7900");
void Unk7F1B68D8(TINT a_iFSB) __asm__("fn_7F1B68D8");
void Unk7F1B6208(TINT a_iFSB) __asm__("fn_7F1B6208");
TINT Unk7F1AC90C(const TCHAR *a_szPath, TUINT a_uiOffset, TUINT a_uiLength, TUINT a_uiFlags, TINT a_iUnk5, TINT a_iUnk6) __asm__("fn_7F1AC90C");
void Unk7F1AAAE0(TINT *a_pValue1, TINT *a_pValue2) __asm__("fn_7F1AAAE0");
TINT Unk7F1ACE38(TINT a_iFSB) __asm__("fn_7F1ACE38");
TINT Unk7F1ACEA4(TINT a_iFSB, TINT a_iIndex) __asm__("fn_7F1ACEA4");
void Unk7F1B3140(TINT a_iSample, TINT *a_pFreq, TINT *a_pVol, TINT *a_pPan, TINT *a_pPrio) __asm__("fn_7F1B3140");
TINT Unk7F1B3028(TINT a_iSample, TINT a_iFreq, TINT a_iVol, TINT a_iPan, TINT a_iPrio) __asm__("fn_7F1B3028");
TINT Unk7F1B6098(const TCHAR *a_szPath, TUINT a_uiMode, TUINT a_uiOffset, TUINT a_uiLength) __asm__("fn_7F1B6098");
TINT Unk7F1AE030() __asm__("fn_7F1AE030");

struct ASoundFileInfo : public TNativeFileInfo {
    ASoundFileInfo()
    {
        Offset = 0;
        Length = 0;
    }
};

class ASoundBankBase {
public:
    TINT m_iUnk00;                     // 0x00
    TINT m_iIndex;                     // 0x04
    TString8 m_strName;                // 0x08
    TString8 m_strPath;                // 0x14
    TString8 m_strExtension;           // 0x20
    TINT m_iStream;                    // 0x2C
    ASoundBankEntry *m_pEntries;       // 0x30
    TINT m_iFSB;                       // 0x34
    T2GenericRedBlackTree m_oNames;    // 0x38
    TINT m_iFlags;                     // 0x50
};

class TUnk7F01F6B4 : public ASoundBankBase {
public:
    TUnk7F01F6B4(TINT a_iIndex, const TCHAR *a_szPath, TINT a_iStream) __asm__("fn_7F01F6B4");
    virtual TINT LoadSounds(const TCHAR *a_szPath) __asm__("fn_7F020010");
    virtual TINT UnloadSounds() __asm__("fn_7F020054");
    virtual void *GetEntry(TINT a_iIndex) __asm__("Unk7F01FD20__12TUnk7F01F6B4i");
    virtual void Unk7F020934() __asm__("Unk7F020934__12TUnk7F01F6B4");
    virtual void Unk7F020064() __asm__("Unk7F020064__12TUnk7F01F6B4");
    virtual ~TUnk7F01F6B4();
    ASoundBankEntry &GetEntryRef(TINT a_iIndex) __asm__("fn_7F01FD84");
    TString8 GetPath() const __asm__("fn_7F01FF44");
};

class ASoundBankFile : public TUnk7F01F6B4 {
public:
    ASoundBankFile(TINT a_iIndex, const TCHAR *a_szPath);
    virtual TINT LoadSounds(const TCHAR *a_szPath);
    virtual TINT UnloadSounds();
    virtual void Unk7F020064();
    virtual ~ASoundBankFile();
    TINT m_iUnk58; // 0x58
};

class ASoundBankStream : public TUnk7F01F6B4 {
public:
    ASoundBankStream(TINT a_iIndex, const TCHAR *a_szPath);
    virtual TINT LoadSounds(const TCHAR *a_szPath);
    virtual TINT UnloadSounds();
    virtual void Unk7F020064() __asm__("fn_7F020FAC");
    virtual ~ASoundBankStream();
};

ASoundBankFile::ASoundBankFile(TINT a_iIndex, const TCHAR *a_szPath)
    : TUnk7F01F6B4(a_iIndex, a_szPath, 0), m_iUnk58(0)
{
}

ASoundBankFile::~ASoundBankFile()
{
}

TINT ASoundBankFile::LoadSounds(const TCHAR *a_szPath)
{
    TINT iResult = 0;
    TFileManager *pFileManager = TFileManager::ms_pSingleton;
    TString8 strFile = GetPath();
    strFile.Concat(".");
    strFile.Concat("fsb");
    ASoundFileInfo oInfo;
    pFileManager->GetFileInfo(strFile, oInfo);
    if (a_szPath == TNULL)
        m_iUnk58 = Unk7F1AC90C(oInfo.InternalPath.m_pBuffer, oInfo.Offset, oInfo.Length, 0x1000000, 0, 0);
    else
        m_iUnk58 = Unk7F1AC90C(a_szPath, 0, 0, 0x1000000, 0, 0);
    if (m_iUnk58 == 0)
        iResult = -1;
    m_iUnk00 = 1;
    return iResult;
}

void ASoundBankFile::Unk7F020064()
{
    TINT iStatus = Unk7F1AD210(m_iUnk58);
    if (iStatus == -2) {
        lbl_80135778->Unk7F18EDCC();
        lbl_801356F0->Unk7F1794D0(1);
        return;
    }
    if (iStatus != 0) {
        TINT iUnk18, iUnk1C;
        Unk7F1AAAE0(&iUnk18, &iUnk1C);
        TString8 strPath = GetPath();
    }
    if (m_iUnk58 != 0) {
        m_iFSB = m_iUnk58;
        TINT iCount = Unk7F1ACE38(m_iUnk58);
        for (TINT i = 0; i < iCount; i++) {
            TINT iSample = Unk7F1ACEA4(m_iUnk58, i);
            if (i != -1) {
                ASoundBankEntry &rEntry = GetEntryRef(i);
                rEntry.m_iIndex = i;
                rEntry.m_iHandle = iSample;
                rEntry.m_uiFlags |= 0xC;
                TINT iFreq, iVol, iPan, iPrio;
                Unk7F1B3140(iSample, &iFreq, &iVol, &iPan, &iPrio);
                Unk7F1B3028(iSample, iFreq, iVol, iPan, iPrio > 0x80 ? 0x80 : iPrio);
            }
        }
        TUnk7F01F6B4::LoadSounds(TNULL);
        m_iUnk58 = 0;
        m_iUnk00 = 0;
    }
}

TINT ASoundBankFile::UnloadSounds()
{
    for (TINT i = 0; i < m_oNames.GetNumElements(); i++) {
        ASoundBankEntry &rEntry = GetEntryRef(i);
        rEntry.m_iHandle = 0;
        rEntry.m_iIndex = -1;
        rEntry.m_uiFlags &= ~0xC;
    }
    TINT iFSB = m_iFSB;
    if (Unk7F1AD210(iFSB) == -2) {
        while (Unk7F1AD210(iFSB) == -2) {
            lbl_80135778->Unk7F18EDCC();
            lbl_801356F0->Unk7F1794D0(1);
            TThread::Sleep(5);
        }
    }
    Unk7F1AC980(iFSB);
    m_iFSB = 0;
    TUnk7F01F6B4::UnloadSounds();
    return 0;
}

ASoundBankStream::ASoundBankStream(TINT a_iIndex, const TCHAR *a_szPath)
    : TUnk7F01F6B4(a_iIndex, a_szPath, 1)
{
}

ASoundBankStream::~ASoundBankStream()
{
}

TINT ASoundBankStream::LoadSounds(const TCHAR *a_szPath)
{
    TINT iResult = 0;
    TFileManager *pFileManager = TFileManager::ms_pSingleton;
    TString8 strFile = GetPath();
    strFile.Concat(".");
    strFile.Concat("fsb");
    ASoundFileInfo oInfo;
    pFileManager->GetFileInfo(strFile, oInfo);
    TUINT uiMode = (GetEntryRef(0).m_uiFlags & 2) ? 0x1001130 : 0x1080130;
    TINT iFSB = Unk7F1B6098(oInfo.InternalPath.m_pBuffer, uiMode, oInfo.Offset, oInfo.Length);
    Unk7F1AE030();
    if (iFSB != 0) {
        m_iFSB = iFSB;
        for (TINT i = 0; i < m_oNames.GetNumElements(); i++) {
            ASoundBankEntry &rEntry = GetEntryRef(i);
            rEntry.m_iIndex = i;
            rEntry.m_uiFlags |= 0xC;
            rEntry.m_iHandle = iFSB;
        }
    } else {
        iResult = -1;
    }
    TUnk7F01F6B4::LoadSounds(TNULL);
    return iResult;
}

TINT ASoundBankStream::UnloadSounds()
{
    for (TINT i = 0; i < m_oNames.GetNumElements(); i++) {
        ASoundBankEntry &rEntry = GetEntryRef(i);
        rEntry.m_iHandle = 0;
        rEntry.m_iIndex = -1;
        rEntry.m_uiFlags &= ~0xC;
    }
    TINT iFSB = m_iFSB;
    if (iFSB) {
        if (Unk7F1B7900(iFSB) == -2) {
            while (Unk7F1B7900(iFSB) == -2) {
                lbl_80135778->Unk7F18EDCC();
                lbl_801356F0->Unk7F1794D0(1);
                TThread::Sleep(5);
            }
        }
        Unk7F1B68D8(iFSB);
        Unk7F1B6208(iFSB);
        m_iFSB = 0;
    }
    TUnk7F01F6B4::UnloadSounds();
    return 0;
}
