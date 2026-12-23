// Unit 0x7F0AED7C-0x7F0AF39C: TUnk7F0AED7C, the subtitles that are shown.
#include <new>
#include "game/AApplication.h"
#include "game/TUnk7F0A7C60.h"
#include "game/TUnk7F0AED7C.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"

TINT Unk7F0A8174(TINT a_iIndex);

TUnk7F0AED7C *TUnk7F0AED7C::ms_pSingleton = TNULL;

TUnk7F0AED7C::TUnk7F0AED7C() : m_bPaused(TFALSE)
{
    m_pBuffer = TNULL;
    m_pBufferPos = TNULL;
    m_pBuffer = new TUINT8[BUFFER_SIZE];
    m_oTRB.SetMemoryFunctions(TRBAlloc, TRBFree, this);
    for (TINT i = 0; i < MAX_SUBTITLES; i++)
        m_oFree.PushBack(new TUnk7F0AE88C);
}

TUnk7F0AED7C::~TUnk7F0AED7C()
{
    while (!m_oUpdated.IsEmpty())
        Stop(static_cast<TUnk7F0AE88C *>(m_oUpdated.PopBack()));
    while (!m_oFree.IsEmpty())
        delete static_cast<TUnk7F0AE88C *>(m_oFree.PopBack());
    m_oTRB.Close();
    delete[] m_pBuffer;
}

TBOOL TUnk7F0AED7C::Update(TFLOAT a_fDeltaTime)
{
    if (m_bPaused != TTRUE) {
        T2SList<TUnk7F0AE88C>::Iterator it = m_oUpdated.Begin();
        T2SList<TUnk7F0AE88C>::Iterator itEnd = m_oUpdated.End();
        while (it != itEnd) {
            TUnk7F0AE88C *pSubtitles = it;
            it++;
            if (!pSubtitles->Update(a_fDeltaTime))
                Stop(pSubtitles);
        }
    }
    return TTRUE;
}

TBOOL TUnk7F0AED7C::Load(TINT a_iLanguage)
{
    m_oTRB.Close();
    m_pBufferPos = m_pBuffer;
    TUtil::MemClear(m_pBuffer, BUFFER_SIZE);
    TCHAR szFile[256];
    switch (T2Locale::ms_pSingleton->m_iLangId) {
    case 1:
        TStringManager::String8Format(szFile, "Data/Locale/Subtitles/subs_ENG.trb");
        break;
    case 3:
        TStringManager::String8Format(szFile, "Data/Locale/Subtitles/subs_GER.trb");
        break;
    case 2:
        TStringManager::String8Format(szFile, "Data/Locale/Subtitles/subs_NED.trb");
        break;
    case 6:
        TStringManager::String8Format(szFile, "Data/Locale/Subtitles/subs_FRE.trb");
        break;
    case 4:
        TStringManager::String8Format(szFile, "Data/Locale/Subtitles/subs_ITA.trb");
        break;
    case 5:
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

void *TUnk7F0AED7C::FindSubtitles(const TCHAR *a_szName) { return m_oTRB.GetSymbolAddress(a_szName); }

static inline TBOOL IsInMask(TINT a_iBit, TINT a_iMask) { return (a_iBit & a_iMask) != 0; }

TUnk7F0AE88C *TUnk7F0AED7C::Start(const TCHAR *a_szName, TINT a_iMask, TFLOAT a_fLength, TBOOL a_bUpdate)
{
    TUINT8 uiSetting = g_oTheApp.m_pUnk28->m_pUnkC->m_oUnk420.m_uiUnkF;
    if (uiSetting == 2 || !IsInMask(Unk7F0A8174(uiSetting), a_iMask))
        return TNULL;
    TUnk7F0AE88C *pSubtitles = TNULL;
    TUnk7F0AE88CData *pData = (TUnk7F0AE88CData *)FindSubtitles(a_szName);
    if (!pData)
        return TNULL;
    if (!m_oFree.IsEmpty()) {
        pSubtitles = static_cast<TUnk7F0AE88C *>(m_oFree.PopBack());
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

void TUnk7F0AED7C::Stop(TUnk7F0AE88C *a_pSubtitles)
{
    a_pSubtitles->Reset();
    T2SList<TUnk7F0AE88C>::Iterator it = m_oUpdated.Begin();
    T2SList<TUnk7F0AE88C>::Iterator itEnd = m_oUpdated.End();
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

void *TUnk7F0AED7C::Alloc(TUINT32 a_uiSize)
{
    void *pMem = m_pBufferPos;
    m_pBufferPos += a_uiSize;
    return pMem;
}

void *TUnk7F0AED7C::TRBAlloc(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData)
{
    return static_cast<TUnk7F0AED7C *>(a_pUserData)->Alloc(a_uiSize);
}

void TUnk7F0AED7C::TRBFree(TTRB::AllocType a_eType, void *a_pMem, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData) {}
