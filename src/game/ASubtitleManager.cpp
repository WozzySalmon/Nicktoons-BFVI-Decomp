// Unit 0x7F0AED7C-0x7F0AF39C: ASubtitleManager, the subtitles that are shown.
#include <new>
#include "game/AApplication.h"
#include "game/ASaveFile.h"
#include "game/ASubtitleManager.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"

TINT MakeMask(TINT a_iIndex);

ASubtitleManager *ASubtitleManager::ms_pSingleton = TNULL;

ASubtitleManager::ASubtitleManager() : m_bPaused(TFALSE)
{
    m_pBuffer = TNULL;
    m_pBufferPos = TNULL;
    m_pBuffer = new TUINT8[BUFFER_SIZE];
    m_oTRB.SetMemoryFunctions(TRBAlloc, TRBFree, this);
    for (TINT i = 0; i < MAX_SUBTITLES; i++)
        m_oFree.PushBack(new ASubtitle);
}

ASubtitleManager::~ASubtitleManager()
{
    while (!m_oUpdated.IsEmpty())
        Stop(static_cast<ASubtitle *>(m_oUpdated.PopBack()));
    while (!m_oFree.IsEmpty())
        delete static_cast<ASubtitle *>(m_oFree.PopBack());
    m_oTRB.Close();
    delete[] m_pBuffer;
}

TBOOL ASubtitleManager::Update(TFLOAT a_fDeltaTime)
{
    if (m_bPaused != TTRUE) {
        T2SList<ASubtitle>::Iterator it = m_oUpdated.Begin();
        T2SList<ASubtitle>::Iterator itEnd = m_oUpdated.End();
        while (it != itEnd) {
            ASubtitle *pSubtitles = it;
            it++;
            if (!pSubtitles->Update(a_fDeltaTime))
                Stop(pSubtitles);
        }
    }
    return TTRUE;
}

TBOOL ASubtitleManager::Load(TINT a_iLanguage)
{
    m_oTRB.Close();
    m_pBufferPos = m_pBuffer;
    TUtil::MemClear(m_pBuffer, BUFFER_SIZE);
    TCHAR szFile[256];
    switch (T2Locale::ms_pSingleton->m_iLangId) {
    case T2Locale::LANGUAGE_EnglishUK:
        TStringManager::String8Format(szFile, "Data/Locale/Subtitles/subs_ENG.trb");
        break;
    case T2Locale::LANGUAGE_German:
        TStringManager::String8Format(szFile, "Data/Locale/Subtitles/subs_GER.trb");
        break;
    case T2Locale::LANGUAGE_Dutch:
        TStringManager::String8Format(szFile, "Data/Locale/Subtitles/subs_NED.trb");
        break;
    case T2Locale::LANGUAGE_French:
        TStringManager::String8Format(szFile, "Data/Locale/Subtitles/subs_FRE.trb");
        break;
    case T2Locale::LANGUAGE_Italian:
        TStringManager::String8Format(szFile, "Data/Locale/Subtitles/subs_ITA.trb");
        break;
    case T2Locale::LANGUAGE_Spanish:
        TStringManager::String8Format(szFile, "Data/Locale/Subtitles/subs_SPA.trb");
        break;
    default:
        TStringManager::String8Format(szFile, "Data/Locale/Subtitles/subs_ENG.trb");
        break;
    }
    m_oTRB.Load(szFile, 0);
    m_oTRB.GetSymbolAddress("SubtitleVersion");
    return TTRUE;
}

void *ASubtitleManager::FindSubtitles(const TCHAR *a_szName) { return m_oTRB.GetSymbolAddress(a_szName); }

static inline TBOOL IsInMask(TINT a_iBit, TINT a_iMask) { return (a_iBit & a_iMask) != 0; }

ASubtitle *ASubtitleManager::Start(const TCHAR *a_szName, TINT a_iMask, TFLOAT a_fLength, TBOOL a_bUpdate)
{
    TUINT8 uiSetting = g_oTheApp.m_pSaveFile->m_pData->m_oSettings.m_uiSubtitles;
    if (uiSetting == 2 || !IsInMask(MakeMask(uiSetting), a_iMask))
        return TNULL;
    ASubtitle *pSubtitles = TNULL;
    ASubtitleSubHeader *pData = (ASubtitleSubHeader *)FindSubtitles(a_szName);
    if (!pData)
        return TNULL;
    if (!m_oFree.IsEmpty()) {
        pSubtitles = static_cast<ASubtitle *>(m_oFree.PopBack());
        pSubtitles->Start(pData);
        if (a_fLength > 0.0f)
            pSubtitles->SetLength(a_fLength);
        if (a_bUpdate)
            m_oUpdated.PushBack(pSubtitles);
        else
            m_oShown.PushBack(pSubtitles);
    }
    return pSubtitles;
}

void ASubtitleManager::Stop(ASubtitle *a_pSubtitles)
{
    a_pSubtitles->Reset();
    T2SList<ASubtitle>::Iterator it = m_oUpdated.Begin();
    T2SList<ASubtitle>::Iterator itEnd = m_oUpdated.End();
    while (it != itEnd) {
        if (it == a_pSubtitles) {
            m_oUpdated.Transfer(a_pSubtitles, m_oFree);
            return;
        }
        it++;
    }
    it = m_oShown.Begin();
    itEnd = m_oShown.End();
    while (it != itEnd) {
        if (it == a_pSubtitles) {
            m_oShown.Transfer(a_pSubtitles, m_oFree);
            return;
        }
        it++;
    }
}

void *ASubtitleManager::Alloc(TUINT32 a_uiSize)
{
    void *pMem = m_pBufferPos;
    m_pBufferPos += a_uiSize;
    return pMem;
}

void *ASubtitleManager::TRBAlloc(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment, TUINT32 a_uiUnused, void *a_pUserData)
{
    return static_cast<ASubtitleManager *>(a_pUserData)->Alloc(a_uiSize);
}

void ASubtitleManager::TRBFree(TTRB::AllocType a_eType, void *a_pMem, TINT16 a_iAlignment, TUINT32 a_uiUnused, void *a_pUserData) {}
