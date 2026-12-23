// The loaded texture files (Unite's scene loader, game/Unk7F060BF0.cpp).
#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F086D6C.h"

TUnk7F086D6C *TUnk7F086D6C::ms_pSingleton = TNULL;
TINT TUnk7F086D6C::ms_iUnk801352BC = 0;

template <> TBOOL T2DList<TUnk7F087270>::IsEmpty() const;
template <> TUnk7F087270 *T2DList<TUnk7F087270>::PopFront();
template <> void T2DList<TUnk7F087270>::DeleteAll();
template <> void T2DList<TUnk7F087270>::PushBack(TUnk7F087270 *a_pItem);
template <> T2DList<TUnk7F087270>::Iterator T2DList<TUnk7F087270>::Begin() const;
template <> T2DList<TUnk7F087270>::Iterator T2DList<TUnk7F087270>::End() const;

TUnk7F086D6C::TUnk7F086D6C()
{
}

TUnk7F086D6C::~TUnk7F086D6C()
{
}

void TUnk7F086D6C::Unk7F086DB0()
{
    m_oFiles.DeleteAll();
}

TUnk7F087270 *TUnk7F086D6C::Unk7F086DD4(TTRB *a_pTRB, const TCHAR *a_szName)
{
    TUnk7F087270 *pFile = new TUnk7F087270;
    pFile->m_oStr08 = a_szName;
    if (!pFile->Unk7F0873FC(a_pTRB)) {
        delete pFile;
        pFile = TNULL;
    }
    m_oFiles.PushBack(pFile);
    return pFile;
}

void TUnk7F086D6C::Unk7F086E68(TUnk7F087270 *a_pTextures)
{
    a_pTextures->Remove();
    a_pTextures->Unk7F087320();
    delete a_pTextures;
}

TUnk7F086EB4Texture *TUnk7F086D6C::FindTexture(const TCHAR *a_szName, TUnk7F087270 **a_ppFile, TINT *a_piIndex)
{
    T2DList<TUnk7F087270>::Iterator it = m_oFiles.Begin();
    while (it != m_oFiles.End()) {
        TUnk7F087270 *pFile = it;
        TINT iIndex = pFile->FindTexture(a_szName);
        if (iIndex != -1) {
            TUnk7F086EB4Texture *pTexture = pFile->GetTexture(iIndex);
            if (a_ppFile != TNULL)
                *a_ppFile = pFile;
            if (a_piIndex != TNULL)
                *a_piIndex = iIndex;
            return pTexture;
        }
        ++it;
    }
    return TNULL;
}

template <> TBOOL T2DList<TUnk7F087270>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <> TUnk7F087270 *T2DList<TUnk7F087270>::PopFront()
{
    T2GenericDList::Node *pNode = m_oRoot.m_pNext;
    pNode->Remove();
    return static_cast<TUnk7F087270 *>(pNode);
}

template <> void T2DList<TUnk7F087270>::DeleteAll()
{
    while (!IsEmpty())
        delete PopFront();
}

template <> void T2DList<TUnk7F087270>::PushBack(TUnk7F087270 *a_pItem)
{
    a_pItem->InsertBefore(&m_oRoot);
}

template <> T2DList<TUnk7F087270>::Iterator T2DList<TUnk7F087270>::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

template <> T2DList<TUnk7F087270>::Iterator T2DList<TUnk7F087270>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}
