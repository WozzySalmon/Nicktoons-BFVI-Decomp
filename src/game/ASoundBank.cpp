// Unit 0x7F01F6B4-0x7F020990: ASoundBank (include/game/ASoundBank.h), as in
// Nicktoons Unite!.
#include <new>
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/ASoundBank.h"
#include "game/ASoundBankFSB.h"
#include "game/ASoundManager.h"

extern T2GlobalAllocator g_oGlobalAllocator;
extern const TCHAR *g_szSoundPath __asm__("g_szSoundPath");

ASoundBank::ASoundBank(TINT a_iBank, const TCHAR *a_szPath, TINT a_iStream)
    : m_iLoading(0), m_iBank(a_iBank), m_iStream(a_iStream), m_pEntries(TNULL), m_iFSB(0), m_oNames(&g_oGlobalAllocator),
      m_bLoaded(TFALSE)
{
    m_strName = ASoundManager::ms_pSingleton->m_oData.GetBank(a_iBank).m_szName;
    m_strPath = a_szPath;
    // The original takes something from this iterator and drops it.
    ms_oBanks.Insert(a_iBank, this).GetNode();
    ms_oBankNames.Insert(m_strName, m_iBank);
}

ASoundBank::~ASoundBank()
{
    BankMap::Iterator it = ms_oBanks.Find(m_iBank);
    ms_oBanks.Remove(it);
    BankNameMap::Iterator itName = ms_oBankNames.FindAs(m_strName);
    ms_oBankNames.Remove(itName);
    if (m_pEntries)
        delete[] m_pEntries;
    m_oNames.Clear();
}

TString8 ASoundBank::ms_strExtension;
ASoundBank::BankMap ASoundBank::ms_oBanks(&g_oGlobalAllocator);
ASoundBank::BankNameMap ASoundBank::ms_oBankNames(&g_oGlobalAllocator);

ASoundBank *ASoundBank::LoadBank(TINT a_iBank, TBOOL a_bUnused)
{
    ASoundBank *pBank = TNULL;
    const ASoundBankDef &rBank = ASoundManager::ms_pSingleton->m_oData.GetBank(a_iBank);
    if (rBank.m_iNumSounds != 0) {
        pBank = Create(a_iBank, rBank.m_szLibrary, rBank.m_szType, rBank.m_szPath);
        pBank->m_strExtension = rBank.m_szExtension;
        pBank->ReadEntries(a_iBank, a_bUnused);
    }
    return pBank;
}

void ASoundBank::Destroy(ASoundBank *a_pBank)
{
    a_pBank->UnloadSounds();
    delete a_pBank;
}

void ASoundBank::DestroyAll()
{
    BankMap::Iterator it = ms_oBanks.Begin();
    while (it != ms_oBanks.End()) {
        Destroy(it->m_Second);
        ++it;
    }
}

ASoundBank *ASoundBank::Find(const TCHAR *a_szName)
{
    BankNameMap::Iterator it = ms_oBankNames.Find(a_szName);
    if (it != ms_oBankNames.End())
        return Find(it->m_Second);
    return TNULL;
}

ASoundBank *ASoundBank::Find(TINT a_iBank)
{
    ASoundBank *pBank = TNULL;
    BankMap::Iterator it = ms_oBanks.Find(a_iBank);
    if (it != ms_oBanks.End())
        pBank = it->m_Second;
    return pBank;
}

TINT ASoundBank::GetRawHandle(TINT a_iIndex)
{
    m_oNames.GetNumElements();
    return m_pEntries[a_iIndex].m_iHandle;
}

TINT ASoundBank::LoadHandle(TINT a_iIndex, TINT a_iUnused)
{
    if (m_pEntries[a_iIndex].m_iHandle == 0)
        m_pEntries[a_iIndex].m_iHandle = GetHandle(a_iIndex, a_iUnused);
    return m_pEntries[a_iIndex].m_iHandle;
}

TINT ASoundBank::GetIndex(TINT a_iIndex)
{
    return m_pEntries[a_iIndex].m_iIndex;
}

TINT ASoundBank::GetHandle(TINT a_iIndex, TINT a_iUnused)
{
    return m_pEntries[a_iIndex].m_iHandle;
}

void ASoundBank::SetMemory(TINT a_iIndex)
{
    m_pEntries[a_iIndex].m_uiFlags &= ~2;
    m_pEntries[a_iIndex].m_uiFlags |= 1;
}

void ASoundBank::SetStream(TINT a_iIndex)
{
    m_pEntries[a_iIndex].m_uiFlags &= ~1;
    m_pEntries[a_iIndex].m_uiFlags |= 2;
}

ASoundBankEntry &ASoundBank::GetEntry(TINT a_iIndex)
{
    return m_pEntries[a_iIndex];
}

ASoundBank *ASoundBank::Create(TINT a_iBank, const TCHAR *a_szLibrary, const TCHAR *a_szType, const TCHAR *a_szPath)
{
    const TCHAR *szFMOD = "FMOD";
    const TCHAR *szDir = "Dir";
    const TCHAR *szFile = "File";
    const TCHAR *szStream = "Stream";
    ASoundBank *pBank = TNULL;
    if (TStringManager::String8Compare(a_szLibrary, szFMOD, -1) == 0) {
        if (TStringManager::String8Compare(a_szType, szFile, -1) == 0)
            pBank = new ASoundBankFile(a_iBank, a_szPath);
        else if (TStringManager::String8Compare(a_szType, szStream, -1) == 0)
            pBank = new ASoundBankStream(a_iBank, a_szPath);
    }
    return pBank;
}

void ASoundBank::ReadEntries(TINT a_iBank, TBOOL a_bUnused)
{
    const ASoundBankDef &rBank = ASoundManager::ms_pSingleton->m_oData.GetBank(a_iBank);
    TINT iNumSounds = rBank.m_iNumSounds;
    m_pEntries = new ASoundBankEntry[iNumSounds];
    for (TINT i = 0; i < iNumSounds; i++)
        m_oNames.Insert(rBank.m_pSounds[i].m_szName, i);
}

TString8 ASoundBank::GetPath() const
{
    // Not used, but the original has this string twice.
    static const TCHAR s_szStreamed[] = "Streamed/";
    TString8 strPath(g_szSoundPath, TNULL);
    const TCHAR *szMemory = "Memory/";
    if (m_iStream == 1)
        strPath.Concat("Streamed/");
    else
        strPath.Concat(szMemory);
    strPath.Concat(m_strPath);
    return strPath;
}

const TCHAR *ASoundBank::GetName(TINT a_iIndex)
{
    return ASoundManager::ms_pSingleton->m_oData.GetBank(m_iBank).m_pSounds[a_iIndex].m_szName;
}

TINT ASoundBank::LoadSounds(const TCHAR *a_szPath)
{
    ASoundManager::ms_pSingleton->m_oData.ScaleFrequencies(this);
    m_bLoaded = TTRUE;
    return 0;
}

TINT ASoundBank::UnloadSounds()
{
    m_bLoaded = TFALSE;
    return 0;
}

void ASoundBank::UpdateLoad()
{
}
