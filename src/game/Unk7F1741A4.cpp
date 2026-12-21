// Unit 0x7F1741A4-0x7F176DF4: TFile/TFileManager/TFileSystem, TFileStream,
// TFileManager_GC, and TMemory/T2GlobalAllocator, ported from Nicktoons Unite.
#pragma implementation "T2GlobalAllocator.h"
#pragma implementation "TFileStream.h"

#include <new>
#include "toshi/T2DList.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/T2SList.h"
#include "toshi/TDebug.h"
#include "toshi/TFile.h"
#include "toshi/TFileStream.h"
#include "toshi/TMemory.h"
#include "toshi/TMutex.h"
#include "toshi/TStringManager.h"
#include "toshi/TTRB.h"
#include "toshi/TUtil.h"
#include <string.h>

class TNativeFileSystem : public TFileSystem {
public:
    TNativeFileSystem(const TCHAR *a_szName) __asm__("fn_7F191BBC");
    virtual ~TNativeFileSystem();
    virtual TFile *CreateFile(const TString8 &a_rcFileName, TFILEMODE a_eFileMode);
    virtual void DestroyFile(TFile *a_pFile);
    virtual TString8 MakeInternalPath(const TString8 &a_rcPath);
    virtual void SetPrefix(const TString8 &a_rcPrefix);

    TUINT32 m_uiFlags; // 0x24
};

// The OS heap functions (Nintendo SDK): OSAllocFromHeap, OSFreeToHeap, OSCheckHeap.
extern "C" void *fn_80013650(TINT a_iHeap, TUINT a_uiSize);
extern "C" void fn_8001374C(TINT a_iHeap, void *a_pMem);
extern "C" TINT fn_800138B4(TINT a_iHeap);

// --- T2GenericSList / T2GenericDList ---

TBOOL T2GenericSList::Node::IsLinked() const
{
    return m_pNext != this;
}

void T2GenericSList::Node::InsertAfter(Node *a_pNode)
{
    m_pNext = a_pNode->m_pNext;
    a_pNode->m_pNext = this;
}

T2GenericSList::Node *T2GenericSList::FindNodeBefore(Node *a_pNode)
{
    Node *pResult = &m_oRoot;

    for (Node *pNode = m_oRoot.m_pNext; pNode != a_pNode; pNode = pNode->m_pNext)
        pResult = pNode;

    return pResult;
}

void T2GenericSList::PushBack(Node *a_pNode)
{
    Node *pBack = &m_oRoot;

    for (Node *pNode = m_oRoot.m_pNext; pNode != &m_oRoot; pNode = pNode->m_pNext)
        pBack = pNode;

    a_pNode->InsertAfter(pBack);
}

T2GenericSList::Node *T2GenericSList::PopFront()
{
    Node *pNode = m_oRoot.m_pNext;
    m_oRoot.m_pNext = pNode->m_pNext;
    pNode->m_pNext = pNode;
    return pNode;
}

T2GenericSList::Node *T2GenericSList::PopBack()
{
    Node *pNodeBefore = &m_oRoot;
    Node *pBack = m_oRoot.m_pNext;

    while (pBack->m_pNext != &m_oRoot) {
        pNodeBefore = pBack;
        pBack = pBack->m_pNext;
    }

    pNodeBefore->m_pNext = pBack->m_pNext;
    pBack->m_pNext = pBack;
    return pBack;
}

T2GenericSList::Node *T2GenericSList::Erase(Node *a_pFrom, Node *a_pTo)
{
    Node *pNodeBefore = FindNodeBefore(a_pFrom);
    Node *pNode = a_pFrom;

    while (pNode != a_pTo) {
        Node *pNext = pNode->m_pNext;
        pNode->m_pNext = pNode;
        pNode = pNext;
    }

    pNodeBefore->m_pNext = a_pTo;
    return a_pTo;
}

void T2GenericSList::Clear()
{
    Node *pNode = m_oRoot.m_pNext;

    while (pNode != &m_oRoot) {
        Node *pNext = pNode->m_pNext;
        pNode->m_pNext = pNode;
        pNode = pNext;
    }

    m_oRoot.m_pNext = &m_oRoot;
}

TUINT T2GenericDList::Size() const
{
    TUINT uiSize = 0;

    for (Node *pNode = m_oRoot.m_pNext; pNode != &m_oRoot; pNode = pNode->m_pNext)
        uiSize++;

    return uiSize;
}

T2GenericSList::Node *T2GenericSList::Transfer(Node *a_pNode, T2GenericSList &a_rList)
{
    Node *pNodeBefore = FindNodeBefore(a_pNode);
    pNodeBefore->m_pNext = a_pNode->m_pNext;
    a_pNode->m_pNext = a_pNode;
    a_rList.PushBack(a_pNode);
    return pNodeBefore;
}

// --- TFileManager / TFileSystem / TFile ---

TFileManager::TFileManager()
    : m_IsValidated(TFALSE), m_WorkingDirectory("/"), m_ValidatedCount(0)
{
    m_pMutex = new TMutex;
}

TFileManager::~TFileManager()
{
    delete m_pMutex;
}

TBOOL TFileManager::CreateCommon()
{
    (new TFileManager)->m_pMutex->Create();
    return TTRUE;
}

void TFileManager::DestroyCommon()
{
    GetSingleton()->m_pMutex->Destroy();
    delete GetSingleton();
}

TFile *TFileManager::CreateFile(const TString8 &a_rcName, TFILEMODE a_eMode)
{
    ValidateSystemPath();

    TINT iPos = a_rcName.Find(':', 0);
    if (iPos >= 0) {
        TString8 strFileSystem;
        TString8 strFileName;
        strFileSystem.Copy(a_rcName, iPos);
        strFileName.Copy(a_rcName.GetString(iPos + 1));

        TFileSystem *pFileSystem = FindFileSystem(strFileSystem);
        if (pFileSystem != TNULL)
            return pFileSystem->CreateFile(strFileName, a_eMode);
    }

    for (TFileSystem *pFileSystem = m_Validated.Begin(); pFileSystem != m_Validated.End();
         pFileSystem = static_cast<TFileSystem *>(pFileSystem->Next())) {
        TFile *pFile = pFileSystem->CreateFile(a_rcName, a_eMode);
        if (pFile != TNULL)
            return pFile;
    }

    return TNULL;
}

void TFileManager::DestroyFile(TFile *a_pFile)
{
    if (a_pFile)
        a_pFile->m_pFileSystem->DestroyFile(a_pFile);
}

TBOOL TFileManager::GetFileInfo(const TString8 &a_rcPath, TNativeFileInfo &a_rNativeInfo)
{
    ValidateSystemPath();

    TINT iPos = a_rcPath.Find(':', 0);
    if (iPos >= 0) {
        TString8 strFileSystem;
        TString8 strFileName;
        strFileSystem.Copy(a_rcPath, iPos);
        strFileName.Copy(a_rcPath.GetString(iPos + 1));

        TFileSystem *pFileSystem = FindFileSystem(strFileSystem);
        if (pFileSystem != TNULL)
            return pFileSystem->ToNative(strFileName, a_rNativeInfo);
    }

    if (m_ValidatedCount == 1)
        return m_Validated.Begin()->ToNative(a_rcPath, a_rNativeInfo);

    TFile *pFile = CreateFile(a_rcPath, TFILEMODE_READ | TFILEMODE_NOBUFFER);
    if (pFile != TNULL) {
        TFileSystem *pFileSystem = pFile->m_pFileSystem;
        DestroyFile(pFile);
        return pFileSystem->ToNative(a_rcPath, a_rNativeInfo);
    }
    return TFALSE;
}

void TFileManager::SetSystemPath(const TString8 &a_rcPath)
{
    m_SysPath = a_rcPath;
    InvalidateSystemPath();
}

TString8 TFileManager::MakeAbsolutePath(const TString8 &a_rcRelativePath)
{
    return TFile::ConcatPath(m_WorkingDirectory, a_rcRelativePath);
}

void TFileManager::ValidateSystemPath()
{
    if (!m_IsValidated) {
        TFileSystem *pFS;
        for (pFS = m_Validated.Tail(); pFS != m_Validated.End(); pFS = m_Validated.Tail()) {
            pFS->Remove();
            m_Invalidated.InsertHead(pFS);
        }

        m_ValidatedCount = 0;
        TSysPathIter oIter(m_SysPath);
        TString8 strName;

        TBOOL bHasPath = oIter.First(strName);
        while (bHasPath) {
            pFS = FindFileSystem(m_Invalidated, strName);
            if (pFS != TNULL) {
                pFS->Remove();
                m_Validated.InsertTail(pFS);
                m_ValidatedCount += 1;
            }
            bHasPath = oIter.Next(strName);
        }

        m_IsValidated = TTRUE;
    }
}

void TFileManager::InvalidateSystemPath()
{
    m_IsValidated = TFALSE;
}

TFileSystem *TFileManager::FindFileSystem(TDList<TFileSystem> &a_rList, const TString8 &a_rcName)
{
    for (TFileSystem *pFS = a_rList.Begin(); pFS != a_rList.End(); pFS = static_cast<TFileSystem *>(pFS->Next())) {
        if (a_rcName == pFS->m_Name)
            return pFS;
    }
    return TNULL;
}

TFileSystem *TFileManager::FindFileSystem(const TString8 &a_rcName)
{
    TFileSystem *pFS = FindFileSystem(m_Validated, a_rcName);
    if (pFS == TNULL)
        pFS = FindFileSystem(m_Invalidated, a_rcName);
    return pFS;
}

void TFileManager::MountFileSystem(TFileSystem *a_pFileSystem)
{
    m_Invalidated.InsertTail(a_pFileSystem);
    InvalidateSystemPath();
}

void TFileManager::UnmountFileSystem(TFileSystem *a_pFileSystem)
{
    a_pFileSystem->Remove();
}

TBOOL TFileManager::TSysPathIter::First(TString8 &a_rPath)
{
    if (m_String.Length() > 0) {
        m_Position = m_String.Find(';', 0);
        if (m_Position >= 0)
            a_rPath.Copy(m_String, m_Position);
        else
            a_rPath.Copy(m_String, -1);
        return TTRUE;
    }
    m_Position = -1;
    return TFALSE;
}

TBOOL TFileManager::TSysPathIter::Next(TString8 &a_rPath)
{
    if (m_Position >= 0) {
        TINT iStart = m_Position + 1;
        m_Position = m_String.Find(';', iStart);
        if (m_Position >= 0)
            a_rPath.Copy(m_String.GetString(iStart), m_Position - iStart);
        else
            a_rPath.Copy(m_String.GetString(iStart), -1);
        return TTRUE;
    }
    return TFALSE;
}

TFileSystem::TFileSystem(const TCHAR *a_szName) : m_Name(a_szName)
{
}

TFileSystem::~TFileSystem()
{
}

TBOOL TFileSystem::RemoveFile(const TString8 &a_rcFileName)
{
    return TTRUE;
}

TBOOL TFileSystem::GetFirstFile(const TString8 &a_rcPath, TString8 &a_rOutFileName, TUINT8 a_ui8Flags)
{
    return TFALSE;
}

TBOOL TFileSystem::GetNextFile(TString8 &a_rOutFileName, TUINT8 a_ui8Flags)
{
    return TFALSE;
}

void TFileSystem::SetPrefix(const TString8 &a_rcPrefix)
{
    m_Prefix = a_rcPrefix;
    TINT iLength = m_Prefix.Length();
    for (TINT i = 0; i < iLength; i++) {
        if (m_Prefix[i] == '/')
            m_Prefix[i] = '\\';
    }
}

TBOOL TFileSystem::ToNative(const TString8 &a_rcPath, TNativeFileInfo &a_rOutInfo)
{
    a_rOutInfo.InternalPath = MakeInternalPath(a_rcPath);
    a_rOutInfo.Offset = 0;
    a_rOutInfo.Length = 0;
    return TTRUE;
}

TFile::TFile(TFileSystem *a_pFileSystem)
{
    m_pFileSystem = a_pFileSystem;
}

TFile::~TFile()
{
}

TFile *TFile::Create(const TString8 &a_rcFileName, TFILEMODE a_eMode)
{
    return TFileManager::GetSingleton()->CreateFile(a_rcFileName, a_eMode);
}

void TFile::Destroy(TFile *a_pFile)
{
    TFileManager::GetSingleton()->DestroyFile(a_pFile);
}

void TFile::Destroy()
{
    Destroy(this);
}

TINT TFile::CPrintf(const TCHAR *a_szFormat, ...)
{
    va_list vArgs;
    va_start(vArgs, a_szFormat);
    TINT iResult = VCPrintf(a_szFormat, vArgs);
    va_end(vArgs);
    return iResult;
}

TString8 TFile::SimplifyPath(const TString8 &a_rcPath)
{
    TINT iIndex = 0;
    TString8 strPath = a_rcPath;
    TString8 strResult;

    TINT iLength = strPath.Length();
    for (; iIndex < iLength; iIndex++) {
        if (strPath[iIndex] == '\\')
            strPath[iIndex] = '/';
    }

    TINT iPos = 0;
    iIndex = strPath.FindReverse(':', -1);
    if (iIndex >= 0) {
        iPos = iIndex + 1;
        strResult.Concat(strPath, iPos);
    }

    if (strPath[iPos] == '/') {
        iPos += 1;
        strResult += "/";
    }

    TINT iInitialResultLength = strResult.Length();
    TINT iResultLength = iInitialResultLength;
    strPath += "/";

    iIndex = strPath.Find('/', iPos);
    while (iIndex >= 0) {
        if (!strncmp(strPath.GetString(iPos), "../", 3)) {
            iLength = strResult.Length();
            if (iResultLength == iLength) {
                strResult += "../";
                iResultLength = iLength + 3;
            } else {
                if (iLength > 1) {
                    TINT iTruncateTo = strResult.FindReverse('/', iLength - 2);
                    if (iTruncateTo >= iResultLength)
                        strResult.Truncate(iTruncateTo + 1);
                    else
                        strResult.Truncate(iResultLength);
                } else {
                    strResult.Truncate(iResultLength);
                }
            }
        } else if (strncmp(strPath.GetString(iPos), "./", 2) != 0) {
            strResult.Concat(strPath.GetString(iPos), (iIndex - iPos) + 1);
        }

        iPos = iIndex + 1;
        iIndex = strPath.Find('/', iPos);
    }

    iLength = strResult.Length();
    if (iLength > iInitialResultLength)
        strResult.Truncate(iLength - 1);

    return strResult;
}

TString8 TFile::ConcatPath(const TString8 &a_rcPath1, const TString8 &a_rcPath2)
{
    TString8 strResult;
    TINT iPath1StartPos = 0;
    TINT iPath2StartPos = 0;

    TINT iColonPos = a_rcPath2.FindReverse(':', -1);
    if (iColonPos >= 0) {
        iPath2StartPos = iColonPos + 1;
        strResult.Concat(a_rcPath2, iPath2StartPos);
        iPath1StartPos = a_rcPath1.FindReverse(':', -1) + 1;
    } else {
        iColonPos = a_rcPath1.FindReverse(':', -1);
        if (iColonPos >= 0) {
            iPath1StartPos = iColonPos + 1;
            strResult.Concat(a_rcPath1, iPath1StartPos);
        }
    }

    TINT iPath2Length = a_rcPath2.Length();
    TINT iPath1Length = a_rcPath1.Length();

    if (iPath2StartPos < iPath2Length) {
        const TCHAR *pcStart = a_rcPath2.GetString(iPath2StartPos);
        if (*pcStart == '/' || *pcStart == '\\') {
            strResult.Concat(pcStart, -1);
            return SimplifyPath(strResult);
        }
    }

    strResult.Concat(a_rcPath1.GetString(iPath1StartPos), -1);
    if (iPath1StartPos < iPath1Length && iPath2StartPos < iPath2Length) {
        const TCHAR *pcLast = a_rcPath1.GetString(iPath1Length - 1);
        if (*pcLast != '/' && *pcLast != '\\')
            strResult += "/";
    }
    strResult.Concat(a_rcPath2.GetString(iPath2StartPos), -1);
    return SimplifyPath(strResult);
}

void TFile::FlushBuffers()
{
}

TUINT32 TFile::GetDate()
{
    return 0;
}

// --- TFileStream ---

TFileStream::TFileStream()
{
}

TFileStream::~TFileStream()
{
}

void TFileStream::Main()
{
    TFileStreamJob *pJob;
    while (TTRUE) {
        m_Jobs.Pop(pJob);
        pJob->Process();
        pJob->m_bIsProcessed = TTRUE;
        if (pJob->m_pSemaphore != TNULL)
            pJob->m_pSemaphore->Signal();
    }
}

void TFileStream::AddStream(TFileStreamJob *a_pJob)
{
    a_pJob->m_bIsProcessed = TFALSE;
    m_Jobs.Push(&a_pJob);
}

TTRBStreamJob::TTRBStreamJob() : TFileStreamJob(TNULL)
{
    m_pTRB = TNULL;
    m_szFileName[0] = '\0';
}

void TTRBStreamJob::Init(TTRB *a_pTRB, const TCHAR *a_szFileName)
{
    m_pTRB = a_pTRB;
    TStringManager::String8Copy(m_szFileName, a_szFileName, -1);
}

void TTRBStreamJob::Process()
{
    m_pTRB->Load(m_szFileName, 0);
}

// --- TFileManager_GC ---

TBOOL TFileManager::Create()
{
    CreateCommon();
    new TNativeFileSystem("local");
    GetSingleton()->SetSystemPath("local");
    return TTRUE;
}

void TFileManager::Destroy()
{
    delete GetSingleton()->FindFileSystem("mem");
    delete GetSingleton()->FindFileSystem("null");
    delete GetSingleton()->FindFileSystem("memcard");
    delete GetSingleton()->FindFileSystem("iso");
    delete GetSingleton()->FindFileSystem("abs");
    delete GetSingleton()->FindFileSystem("local");
    GetSingleton()->SetSystemPath("");
    DestroyCommon();
}

// --- TMemory ---

static inline void *TAlignPointerUp(void *a_pPtr, TUINT a_uiAlignment)
{
    return (void *)(((TUINT)a_pPtr + a_uiAlignment - 1) & ~(a_uiAlignment - 1));
}

const TCHAR *lbl_801356AC = "_unused";
const TCHAR *lbl_801356B0 = "xxxxxxx";
const TCHAR *lbl_801356B4 = "#MB_uID";

template <> TMemory *TSingleton<TMemory>::ms_pSingleton = TNULL;
TMutex *TMemory::ms_pGlobalMutex = TNULL;

T2GlobalAllocator lbl_80136388;

TMemory::TMemory()
{
    m_uiTotalAllocatedSize = 0;
    for (TINT i = 0; i < 128; i++) {
        m_aBlockSlots[i].m_pPtr = TNULL;
        m_FreeBlocks.InsertTail(&m_aBlockSlots[i]);
    }
    TUtil::MemSet(m_auiUnk248, 0, sizeof(m_auiUnk248));
    m_bFlag1 = TFALSE;
    m_bFlag2 = TTRUE;
}

TMemory::~TMemory()
{
    m_UsedBlocks.RemoveAll();
    m_FreeBlocks.RemoveAll();
}

TBOOL TMemory::Initialise(TUINT a_uiHeapSize, TUINT a_uiReservedSize, TUINT a_uiUnused)
{
    TMemory *pMemory = (TMemory *)SysAllocClear(sizeof(TMemory));
    new (pMemory) TMemory();
    pMemory->m_pMemory = TNULL;
    pMemory->m_pGlobalBlock = TNULL;
    pMemory->m_uiGlobalFlags = 0;
    pMemory->m_uiUnk23C = 0;
    ms_pGlobalMutex = (TMutex *)SysAlloc(sizeof(TMutex));
    ms_pGlobalMutex->Create();
    pMemory->m_uiReservedSize = a_uiReservedSize;
    pMemory->m_uiTotalAllocatedSize = (a_uiHeapSize == 0) ? GetFreePhysicalMemory() : a_uiHeapSize;
    pMemory->m_uiMainBlockSize = pMemory->m_uiTotalAllocatedSize - a_uiReservedSize;
    pMemory->m_pMemory = SysAlloc(pMemory->m_uiTotalAllocatedSize);
    pMemory->SetGlobalBlock(
        pMemory->CreateMemBlockInPlace(pMemory->m_pMemory, pMemory->m_uiTotalAllocatedSize, "Toshi"));
    DebugPrintHALMemInfo("TOSHI Memory info directly after initialisation of Toshi memory system.");
    return TTRUE;
}

void TMemory::Deinitialise()
{
    TMemory *pMemory = GetSingleton();
    void *pMem = pMemory->m_pMemory;
    pMemory->~TMemory();
    ms_pGlobalMutex->Destroy();
    SysFree(ms_pGlobalMutex);
    ms_pGlobalMutex = TNULL;
    SysFree(pMem);
    SysFree(pMemory);
}

TUINT TMemory::GetFreePhysicalMemory()
{
    return fn_800138B4(0);
}

void TMemory::SysFree(void *a_pMem)
{
    if (a_pMem)
        fn_8001374C(0, a_pMem);
}

void *TMemory::SysAlloc(TUINT a_uiSize)
{
    if (a_uiSize == 0)
        a_uiSize = 1;
    return fn_80013650(0, a_uiSize);
}

void *TMemory::SysAllocClear(TUINT a_uiSize)
{
    void *pMem = SysAlloc(a_uiSize);
    if (pMem)
        TUtil::MemSet(pMem, 0, a_uiSize);
    return pMem;
}

TBOOL fn_7F175EFC() __asm__("fn_7F175EFC");
TBOOL fn_7F175EFC()
{
    return TTRUE;
}

TUINT TMemory::MapSizeToFreeList(TUINT a_uiSize)
{
    TFLOAT fSize = (TFLOAT)(TINT)(((a_uiSize + 3) & ~3) - 1);
    TUINT uiExponentSign = (*(TINT *)&fSize) >> 23;
    TUINT uiResult = uiExponentSign - 127;
    if (uiResult & 1)
        uiResult = uiExponentSign - 126;
    uiResult = uiResult >> 1;
    if (uiResult != 0)
        uiResult = uiResult - 1;
    if (uiResult > 8)
        uiResult = 8;
    return uiResult;
}

void *TMemory::Alloc(TUINT a_uiSize, TUINT a_uiAlignment, MemBlock *a_pMemBlock, const TCHAR *a_szFileName,
                     TINT a_iLineNum)
{
    TMutexLock oLock(ms_pGlobalMutex);
    TUINT uiRequestedSize = a_uiSize;
    void *pAllocatedAddress = TNULL;
    MemNode *pMemNode = TNULL;

    if (uiRequestedSize < 4)
        a_uiSize = 4;
    if (a_uiAlignment < 8)
        a_uiAlignment = 8;

    if (a_uiAlignment < 4) {
        TDebug_FinalPrintf("Out of Toshi Memory on block [%s], trying to alloc [%d]\n", a_pMemBlock->m_szName,
                           uiRequestedSize);
        return TNULL;
    }
    if (a_pMemBlock == TNULL)
        a_pMemBlock = m_pGlobalBlock;
    if (a_uiSize == 0) {
        TDebug_FinalPrintf("Out of Toshi Memory on block [%s], trying to alloc [%d]\n", a_pMemBlock->m_szName,
                           uiRequestedSize);
        return TNULL;
    }

    TUINT uiAlignedSize = (a_uiSize + 3) & ~3;
    TUINT uiRequiredSize = uiAlignedSize + sizeof(MemNode);

    for (TUINT uiNodeId = MapSizeToFreeList(uiAlignedSize); uiNodeId <= 8; uiNodeId++) {
        for (pMemNode = a_pMemBlock->m_apHoles[uiNodeId]; pMemNode != TNULL; pMemNode = pMemNode->pNextHole) {
            pAllocatedAddress = TAlignPointerUp(pMemNode->GetDataRegionStart(), a_uiAlignment);
            TUINT uiDataRegionStart = (TUINT)pAllocatedAddress;
            TUINT uiDataRegionEnd = (TUINT)pMemNode->GetDataRegionEnd();
            TUINT uiDataRegionSize = uiDataRegionEnd - uiDataRegionStart;

            if (uiDataRegionEnd <= uiDataRegionStart || uiDataRegionSize < uiAlignedSize)
                continue;

            MemNode *pOwner = pMemNode->pOwner;
            if (pOwner)
                pOwner->uiSize = (pOwner->uiSize & 3) | ((TUINT)pAllocatedAddress - 0xC - (TUINT)pOwner->GetDataRegionStart());
            else if ((MemNode *)((TUINT)pAllocatedAddress - 0xC) != pMemNode)
                a_pMemBlock->m_pFirstHole = (MemNode *)((TUINT)pAllocatedAddress - 0xC);

            MemNode *pAllocNode = (MemNode *)((TUINT)pAllocatedAddress - 0xC);

            if (uiDataRegionSize <= uiRequiredSize) {
                MemNode *pPrev = pMemNode->pPrevHole;
                if (pPrev)
                    pPrev->pNextHole = pMemNode->pNextHole;
                else
                    a_pMemBlock->m_apHoles[uiNodeId] = pMemNode->pNextHole;

                MemNode *pNext = pMemNode->pNextHole;
                if (pNext)
                    pNext->pPrevHole = pMemNode->pPrevHole;

                MemNode *pHole = pMemNode;
                pMemNode = pAllocNode;
                if (pHole != pMemNode) {
                    TUINT uiNextOffset = GetNodeSize(pHole) + 0xC;
                    ((MemNode *)(uiDataRegionStart - 0xC))->pOwner = pHole->pOwner;
                    ((MemNode *)((TUINT)pHole + uiNextOffset))->pOwner = pMemNode;
                }

                pAllocNode->uiSize = uiDataRegionSize | 1 | GetSingleton()->m_uiGlobalFlags;
                pAllocNode->pMemBlock = a_pMemBlock;
                return (void *)uiDataRegionStart;
            }
            else {
                MemNode *pPrev = pMemNode->pPrevHole;
                if (pPrev)
                    pPrev->pNextHole = pMemNode->pNextHole;
                else
                    a_pMemBlock->m_apHoles[uiNodeId] = pMemNode->pNextHole;

                MemNode *pNext = pMemNode->pNextHole;
                if (pNext)
                    pNext->pPrevHole = pMemNode->pPrevHole;

                MemNode *pHole = pMemNode;
                pMemNode = pAllocNode;
                if (pHole != pMemNode) {
                    TUINT uiNextOffset = GetNodeSize(pHole) + 0xC;
                    ((MemNode *)(uiDataRegionStart - 0xC))->pOwner = pHole->pOwner;
                    ((MemNode *)((TUINT)pHole + uiNextOffset))->pOwner = pMemNode;
                }

                MemNode *pNewNode = (MemNode *)(uiDataRegionStart + uiAlignedSize);

                pAllocNode->uiSize = uiDataRegionSize | 1 | GetSingleton()->m_uiGlobalFlags;
                pAllocNode->pMemBlock = a_pMemBlock;
                pNewNode->uiSize = (TUINT)pAllocNode + GetNodeSize(pAllocNode) - uiDataRegionStart - uiAlignedSize;
                pAllocNode->uiSize = (uiAlignedSize + uiDataRegionStart - (TUINT)pAllocNode - 0xC) | 1 |
                                     GetSingleton()->m_uiGlobalFlags;
                pAllocNode->pMemBlock = a_pMemBlock;
                pNewNode->pOwner = pAllocNode;

                uiNodeId = MapSizeToFreeList(GetNodeSize(pNewNode));
                MemNode *pOldNode = a_pMemBlock->m_apHoles[uiNodeId];
                pNewNode->pNextHole = pOldNode;
                if (pOldNode)
                    pOldNode->pPrevHole = pNewNode;
                pNewNode->pPrevHole = TNULL;
                a_pMemBlock->m_apHoles[uiNodeId] = pNewNode;
                *(MemNode **)pNewNode->GetDataRegionEnd() = pNewNode;
                return (void *)uiDataRegionStart;
            }
        }
    }

    if (pMemNode == TNULL) {
        TDebug_FinalPrintf("Out of Toshi Memory on block [%s]\n", a_pMemBlock->m_szName, uiRequestedSize);
        pAllocatedAddress = TNULL;
    }
    return pAllocatedAddress;
}

TBOOL TMemory::Free(const void *a_pMem)
{
    TMutexLock oLock(ms_pGlobalMutex);

    if (((TUINT)a_pMem & 3) != 0 || a_pMem == TNULL)
        return TFALSE;

    MemNode *pAllocationNode = (MemNode *)((TUINT)a_pMem - 0xC);
    TBOOL bUnk = TFALSE;
    TUINT uiAllocationSize = pAllocationNode->uiSize & ~3;
    MemBlock *pMemBlock = pAllocationNode->pMemBlock;
    pAllocationNode->uiSize = uiAllocationSize;
    MemNode *pNextLyingNode = (MemNode *)((TUINT)pAllocationNode + uiAllocationSize + 0xC);
    MemNode *pOwner = pAllocationNode->pOwner;

    if (pOwner && !IsProcess(pOwner)) {
        TUINT uiOwnerSize = pOwner->uiSize & ~3;
        pOwner->uiSize = (pOwner->uiSize & 3) | (uiOwnerSize + uiAllocationSize + 0xC);
        pNextLyingNode->pOwner = pOwner;
        pAllocationNode = pOwner;

        if (MemNode *pPrev = pOwner->pPrevHole)
            pPrev->pNextHole = pOwner->pNextHole;
        else
            pMemBlock->m_apHoles[MapSizeToFreeList(uiOwnerSize)] = pOwner->pNextHole;

        if (MemNode *pNext = pOwner->pNextHole)
            pNext->pPrevHole = pOwner->pPrevHole;
    }

    if (!IsProcess(pNextLyingNode)) {
        if (MemNode *pPrev = pNextLyingNode->pPrevHole)
            pPrev->pNextHole = pNextLyingNode->pNextHole;
        else
            pMemBlock->m_apHoles[MapSizeToFreeList(pNextLyingNode->uiSize & ~3)] = pNextLyingNode->pNextHole;

        if (MemNode *pNext = pNextLyingNode->pNextHole)
            pNext->pPrevHole = pNextLyingNode->pPrevHole;

        pAllocationNode->uiSize = (pAllocationNode->uiSize & 3) |
                                  ((pAllocationNode->uiSize & ~3) + (pNextLyingNode->uiSize & ~3) + 0xC);
        *(MemNode **)((TUINT)pNextLyingNode + (pNextLyingNode->uiSize & ~3) + 0xC) = pAllocationNode;
    }

    if (!bUnk) {
        TUINT uiId = MapSizeToFreeList(pAllocationNode->uiSize & ~3);
        pAllocationNode->pPrevHole = TNULL;
        MemNode *pOld = pMemBlock->m_apHoles[uiId];
        pAllocationNode->pNextHole = pOld;
        if (pOld)
            pOld->pPrevHole = pAllocationNode;
        pMemBlock->m_apHoles[uiId] = pAllocationNode;
    }

    return TTRUE;
}

void *TMemory::Realloc(void *a_pMem, TUINT a_uiSize, MemBlock *a_pMemBlock)
{
    return TNULL;
}

TMemory::MemBlock *TMemory::CreateMemBlockInPlace(void *a_pMem, TUINT a_uiSize, const TCHAR *a_szName)
{
    TMutexLock oLock(ms_pGlobalMutex);

    if (!a_pMem || a_uiSize == 0 || m_FreeBlocks.IsEmpty())
        return TNULL;

    MemBlock *pBlock = (MemBlock *)((TUINT)a_pMem & ~3);
    a_uiSize = ((TUINT)a_pMem + a_uiSize) & ~3;
    a_uiSize -= (TUINT)pBlock;
    MemBlock *pMemBlock = pBlock;

    if (pMemBlock) {
        pMemBlock->m_pSlot = m_FreeBlocks.RemoveHead();
        m_UsedBlocks.InsertHead(pMemBlock->m_pSlot);
        pMemBlock->m_pSlot->m_pPtr = pMemBlock;
    }

    if (a_uiSize != 0) {
        MemNode *pHole = &pMemBlock->m_RootHole;
        pMemBlock->m_uiTotalSize1 = a_uiSize;
        for (TUINT i = 0; i < 9; i++)
            pMemBlock->m_apHoles[i] = TNULL;
        pBlock->m_pFirstHole = pHole;

        TUINT uiHoleSize = a_uiSize - (sizeof(MemBlock) + sizeof(MemNode) - 4);
        pHole->pNextHole = TNULL;
        pHole->pPrevHole = TNULL;
        pHole->pOwner = TNULL;
        pHole->uiSize = uiHoleSize;
        pMemBlock->m_apHoles[MapSizeToFreeList(uiHoleSize & ~3)] = pHole;

        pHole = (MemNode *)((TUINT)pMemBlock + a_uiSize) - 1;
        pHole->pMemBlock = TNULL;
        pHole->pPrevHole = TNULL;
        pHole->pOwner = TNULL;
        pHole->uiSize = GetSingleton()->m_uiGlobalFlags | 1;
        pHole->pMemBlock = pBlock;

        pBlock->m_pNextBlock = pBlock;
        pBlock->m_uiTotalSize2 = a_uiSize;
        TStringManager::String8Copy(pMemBlock->m_szSignature, lbl_801356B4, -1);
        TStringManager::String8Copy(pMemBlock->m_szName, a_szName, -1);
    }
    else
        pMemBlock = TNULL;

    return pMemBlock;
}

TBOOL TMemory::FreeMemBlock(MemBlock *a_pMemBlock)
{
    TMutexLock oLock(ms_pGlobalMutex);

    a_pMemBlock->m_pSlot->Remove();
    m_FreeBlocks.InsertHead(a_pMemBlock->m_pSlot);
    CreateMemBlockInPlace(a_pMemBlock, a_pMemBlock->m_uiTotalSize1, lbl_801356AC);
    TStringManager::String8Copy(a_pMemBlock->m_szSignature, lbl_801356B0, -1);

    a_pMemBlock->m_pSlot->Remove();
    m_FreeBlocks.InsertHead(a_pMemBlock->m_pSlot);
    return TTRUE;
}

TMemory::MemBlock *TMemory::CreateMemBlock(TUINT a_uiSize, const TCHAR *a_szName, MemBlock *a_pOwnerBlock, TINT a_iUnused)
{
    void *pMem = Alloc(a_uiSize, 8, a_pOwnerBlock, TNULL, -1);
    return CreateMemBlockInPlace(pMem, a_uiSize, a_szName);
}

void TMemory::DestroyMemBlock(MemBlock *a_pMemBlock)
{
    FreeMemBlock(a_pMemBlock);
    Free(a_pMemBlock);
}

void TMemory::GetMemInfo(MemInfo &a_rMemInfo, MemBlock *a_pMemBlock)
{
    TMutexLock oLock(ms_pGlobalMutex);

    if (!a_pMemBlock)
        a_pMemBlock = GetSingleton()->m_pGlobalBlock;

    a_rMemInfo.m_uiUnk3 = 28;
    a_rMemInfo.m_uiUnk4 = 28;
    a_rMemInfo.m_uiTotalSize = 0;
    a_rMemInfo.m_uiLogicTotalSize = 0;
    a_rMemInfo.m_uiLargestHole = 0;
    a_rMemInfo.m_uiLargestProcess = 0;
    a_rMemInfo.m_uiSmallestHole = 0;
    a_rMemInfo.m_uiSmallestProcess = 0;
    a_rMemInfo.m_uiTotalFree = 0;
    a_rMemInfo.m_uiLogicTotalFree = 0;
    a_rMemInfo.m_uiTotalUsed = 0;
    a_rMemInfo.m_uiLogicTotalUsed = 0;
    a_rMemInfo.m_iNumHoles = 0;
    a_rMemInfo.m_iNumProcesses = 0;
    MemNode *pHole = a_pMemBlock->m_pFirstHole;
    TUINT uiTotalSize = a_pMemBlock->m_uiTotalSize1;
    TUINT uiUnk = (TUINT)pHole - (TUINT)a_pMemBlock - 88;
    a_rMemInfo.m_uiUnk3 = uiUnk;
    a_rMemInfo.m_uiTotalSize = uiTotalSize;
    a_rMemInfo.m_uiLogicTotalSize = uiTotalSize;
    a_rMemInfo.m_uiSmallestProcess = (TUINT)-1;
    a_rMemInfo.m_uiSmallestHole = (TUINT)-1;
    a_rMemInfo.m_uiUnk4 = uiUnk;
    a_rMemInfo.m_uiLargestProcess = 0;
    a_rMemInfo.m_uiLargestHole = 0;

    TUINT uiNodeSize = pHole->uiSize;

    while ((uiNodeSize & ~3) != 0) {
        a_rMemInfo.m_uiUnk3 += sizeof(MemNode) - 4;
        TUINT uiHoleSize = pHole->uiSize & ~3;

        if (IsProcess(pHole)) {
            a_rMemInfo.m_iNumProcesses++;
            a_rMemInfo.m_uiTotalUsed += uiHoleSize;
            if (uiHoleSize > a_rMemInfo.m_uiLargestProcess)
                a_rMemInfo.m_uiLargestProcess = uiHoleSize;
            if (uiHoleSize < a_rMemInfo.m_uiSmallestProcess)
                a_rMemInfo.m_uiSmallestProcess = uiHoleSize;
        }
        else {
            a_rMemInfo.m_iNumHoles++;
            a_rMemInfo.m_uiTotalFree += uiHoleSize;
            if (uiHoleSize > a_rMemInfo.m_uiLargestHole)
                a_rMemInfo.m_uiLargestHole = uiHoleSize;
            if (uiHoleSize < a_rMemInfo.m_uiSmallestHole)
                a_rMemInfo.m_uiSmallestHole = uiHoleSize;
        }

        pHole = (MemNode *)pHole->GetDataRegionStart();
        pHole = (MemNode *)((TUINT)pHole + uiHoleSize);
        uiNodeSize = pHole->uiSize;
    }

    a_rMemInfo.m_uiLogicTotalUsed += a_rMemInfo.m_uiTotalUsed + a_rMemInfo.m_uiUnk4;
    a_rMemInfo.m_uiLogicTotalFree = a_rMemInfo.m_uiTotalFree;

    if (a_rMemInfo.m_uiSmallestHole == (TUINT)-1)
        a_rMemInfo.m_uiSmallestHole = 0;
}

void TMemory::DebugPrintHALMemInfo(const TCHAR *a_szText)
{
}

void TFree(void *a_pMem)
{
    TMemory::GetSingleton()->Free(a_pMem);
}

void *TMalloc(TUINT a_uiSize, TMemory::MemBlock *a_pMemBlock, const TCHAR *a_szFileName, TINT a_iLineNum)
{
    TMemory *pMemory = TMemory::GetSingleton();
    if (!a_pMemBlock)
        a_pMemBlock = pMemory->GetGlobalBlock();
    void *pMem = pMemory->Alloc(a_uiSize, 8, a_pMemBlock, a_szFileName, a_iLineNum);
    if (!pMem)
        TDebug_FinalPrintf("Out of Toshi Memory on block [%s]\n", a_pMemBlock->m_szName);
    return pMem;
}

void *TRealloc(void *a_pMem, TUINT a_uiSize, TMemory::MemBlock *a_pMemBlock)
{
    if (!a_pMemBlock)
        a_pMemBlock = TMemory::GetSingleton()->GetGlobalBlock();
    void *pMem = TMemory::GetSingleton()->Realloc(a_pMem, a_uiSize, a_pMemBlock);
    if (!pMem)
        TDebug_FinalPrintf("Out of Toshi Memory on block [%s]\n", a_pMemBlock->m_szName);
    return pMem;
}

void *TMemalign(TUINT a_uiAlignment, TUINT a_uiSize, TMemory::MemBlock *a_pMemBlock)
{
    if (!a_pMemBlock)
        a_pMemBlock = TMemory::GetSingleton()->GetGlobalBlock();
    void *pMem = TMemory::GetSingleton()->Alloc(a_uiSize, a_uiAlignment, a_pMemBlock, TNULL, -1);
    if (!pMem)
        TDebug_FinalPrintf("Out of Toshi Memory on block [%s]\n", a_pMemBlock->m_szName);
    return pMem;
}

TMemory::MemBlock *TMemory::SetGlobalBlock(MemBlock *a_pMemBlock)
{
    MemBlock *pOldMemBlock = m_pGlobalBlock;
    m_pGlobalBlock = a_pMemBlock;
    return pOldMemBlock;
}
