// The loaded texture files (Unite's scene loader, game/AMaterialLibraryManagerList.cpp).
#include <new>
#include "toshi/TMemory.h"
#include "game/AMaterialLibraryManagerList.h"

AMaterialLibraryManagerList *AMaterialLibraryManagerList::ms_pSingleton = TNULL;
TINT AMaterialLibraryManagerList::ms_iSkipLoadedTextures = 0;

template <> TBOOL T2DList<AMaterialLibrary>::IsEmpty() const;
template <> AMaterialLibrary *T2DList<AMaterialLibrary>::PopFront();
template <> void T2DList<AMaterialLibrary>::DeleteAll();
template <> void T2DList<AMaterialLibrary>::PushBack(AMaterialLibrary *a_pItem);
template <> T2DList<AMaterialLibrary>::Iterator T2DList<AMaterialLibrary>::Begin() const;
template <> T2DList<AMaterialLibrary>::Iterator T2DList<AMaterialLibrary>::End() const;

AMaterialLibraryManagerList::AMaterialLibraryManagerList()
{
}

AMaterialLibraryManagerList::~AMaterialLibraryManagerList()
{
}

void AMaterialLibraryManagerList::DeleteFiles()
{
    m_oFiles.DeleteAll();
}

AMaterialLibrary *AMaterialLibraryManagerList::CreateLibraryFromTRB(TTRB *a_pTRB, const TCHAR *a_szName)
{
    AMaterialLibrary *pFile = new AMaterialLibrary;
    pFile->m_oStr08 = a_szName;
    if (!pFile->LoadTRBFile(a_pTRB)) {
        delete pFile;
        pFile = TNULL;
    }
    m_oFiles.PushBack(pFile);
    return pFile;
}

void AMaterialLibraryManagerList::DestroyLibrary(AMaterialLibrary *a_pTextures)
{
    a_pTextures->Remove();
    a_pTextures->DestroyTextures();
    delete a_pTextures;
}

ATexture *AMaterialLibraryManagerList::FindTexture(const TCHAR *a_szName, AMaterialLibrary **a_ppFile, TINT *a_piIndex)
{
    T2DList<AMaterialLibrary>::Iterator it = m_oFiles.Begin();
    while (it != m_oFiles.End()) {
        AMaterialLibrary *pFile = it;
        TINT iIndex = pFile->FindTextureIndex(a_szName);
        if (iIndex != -1) {
            ATexture *pTexture = pFile->GetTexture(iIndex);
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

template <> TBOOL T2DList<AMaterialLibrary>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <> AMaterialLibrary *T2DList<AMaterialLibrary>::PopFront()
{
    T2GenericDList::Node *pNode = m_oRoot.m_pNext;
    pNode->Remove();
    return static_cast<AMaterialLibrary *>(pNode);
}

template <> void T2DList<AMaterialLibrary>::DeleteAll()
{
    while (!IsEmpty())
        delete PopFront();
}

template <> void T2DList<AMaterialLibrary>::PushBack(AMaterialLibrary *a_pItem)
{
    a_pItem->InsertBefore(&m_oRoot);
}

template <> T2DList<AMaterialLibrary>::Iterator T2DList<AMaterialLibrary>::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

template <> T2DList<AMaterialLibrary>::Iterator T2DList<AMaterialLibrary>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}
