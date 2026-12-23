// Unit 0x7F1741A4: TFile, as in Nicktoons Unite!.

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

TUINT T2GenericSList::Size() const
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

// The number of characters from a_iFirst to a_iLast.
static inline TINT CountChars(TINT a_iFirst, TINT a_iLast)
{
    return a_iLast - a_iFirst + 1;
}

// The file's name without its folders and, unless a_bExtension is set, without
// its extension.
TString8 fn_7F174818(const TCHAR *a_szPath, TBOOL a_bExtension) __asm__("fn_7F174818");
TString8 fn_7F174818(const TCHAR *a_szPath, TBOOL a_bExtension)
{
    TINT iLength = strlen(a_szPath);
    TINT iSlash = -1;
    TINT iDot = -1;

    for (TINT i = iLength - 1; i >= 0; i--) {
        if (iSlash < 0 && (a_szPath[i] == '\\' || a_szPath[i] == '/'))
            iSlash = i;
        if (iDot < 0 && a_szPath[i] == '.')
            iDot = i;
        if (iDot >= 0 && iSlash >= 0)
            break;
    }

    if (iSlash < 0)
        iSlash = 0;
    if (iDot < 0)
        iDot = iLength - 1;

    if (a_bExtension)
        return TString8(a_szPath).Mid(iSlash + 1, iLength - 1);
    return TString8(a_szPath).Mid(iSlash + 1, CountChars(iSlash + 1, iDot - 1));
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

TINT TFile::Unk7F175478(TCHAR *a_szLine, TINT a_iSize)
{
    TCHAR *pOut = a_szLine;
    TCHAR *pEnd = a_szLine + a_iSize;

    while (TTRUE) {
        TCHAR cRead;
        if (Read(&cRead, 1) == 0) {
            *pOut = '\0';
            break;
        }

        TCHAR cChar = cRead;
        if (cChar == '\n' || cChar == '\r') {
            if (pOut != a_szLine) {
                *pOut = '\0';
                break;
            }
        } else {
            *pOut++ = cRead;
            if (pOut == pEnd) {
                *pOut = '\0';
                break;
            }
        }
    }

    return pOut - a_szLine;
}

void TFile::FlushBuffers()
{
}

TUINT32 TFile::GetDate()
{
    return 0;
}

// A stand-in for a function the original linker removed: the 0.0f just
// before the vtables in this file's .rodata is its constant.
static TSTRIPPED TFLOAT UnkStripped()
{
    return 0.0f;
}
