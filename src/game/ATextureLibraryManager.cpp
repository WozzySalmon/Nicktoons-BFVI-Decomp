// The texture libraries (Unite's game/ATextureLibraryManager.cpp).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ATextureLibraryManager.h"
#include "toshi/TDebug.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"

extern T2GlobalAllocator g_oGlobalAllocator;

extern "C" int sprintf(char *a_szBuffer, const char *a_szFormat, ...) __asm__("fn_80007FF0");

// How many textures there can be at a time.
enum { MAX_TEXTURES = 0x400 };

// The textures of a library file (its "TTL" symbol).
struct ATextureLibraryHeader {
    TINT m_iCount;                         // 0x0
    TTextureDescription *m_pDescriptions; // 0x4
};

static TCHAR s_szSymbolName[0x200];

ATextureLibraryManager *ATextureLibraryManager::ms_pSingleton = TNULL;
const TCHAR *ATextureLibraryManager::ms_szPrefix = TNULL;

template <> T2DList<AT2TextureNode>::Iterator T2DList<AT2TextureNode>::Begin() const;
template <> T2DList<AT2TextureNode>::Iterator T2DList<AT2TextureNode>::End() const;
template <> void T2DList<ATextureLibrary>::PushBack(ATextureLibrary *a_pItem);
template <> TBOOL T2DList<AT2TextureNode>::IsEmpty() const;
template <> AT2TextureNode *T2DList<AT2TextureNode>::PopBack();
template <> void T2DList<AT2TextureNode>::PushBack(AT2TextureNode *a_pItem);
template <> AT2TextureNode *&T2DynamicStack<AT2TextureNode *>::Back();
template <> void T2DynamicStack<AT2TextureNode *>::PushBack(AT2TextureNode *const &a_rcItem);
template <> TINT T2DynamicStack<AT2TextureNode *>::Size() const;
template <> AT2TextureNode *&T2DynamicStack<AT2TextureNode *>::At(TINT a_iIndex);
template <> AT2TextureNode *T2DList<AT2TextureNode>::PopFront();
template <> void T2DList<AT2TextureNode>::DeleteAll();

inline ATextureLibrary::ATextureLibrary() : m_oTextures(&g_oGlobalAllocator, 0x40)
{
}

ATextureLibraryManager::ATextureLibraryManager() : m_bUnused1C(TFALSE)
{
}

ATextureLibraryManager::~ATextureLibraryManager()
{
    Destroy();
}

AT2TextureNode *ATextureLibraryManager::FindTexture(const TCHAR *a_szName)
{
    if (TStringManager::String8Length(a_szName) <= 0)
        return TNULL;

    T2DList<AT2TextureNode>::Iterator it;
    T2DList<AT2TextureNode>::Iterator itEnd;

    for (it = m_lTextures.Begin(), itEnd = m_lTextures.End(); it != itEnd; ++it) {
        if (TStringManager::String8CompareNoCase(it->m_szName, a_szName, -1) == 0)
            return it;
    }

    TINT iLength = TStringManager::String8Length(a_szName);
    for (it = m_lTextures.Begin(), itEnd = m_lTextures.End(); it != itEnd; ++it) {
        TCHAR *szName = it->m_szName;
        TINT iNameLength = TStringManager::String8Length(szName);
        if (iLength < iNameLength) {
            if (TStringManager::String8CompareNoCase(szName + iNameLength - iLength, a_szName, -1) == 0)
                return it;
        }
    }

    return TNULL;
}

ATextureLibrary *ATextureLibraryManager::CreateLibraryFromTRB(TTRB *a_pTRB)
{
    return CreateLibrary(a_pTRB);
}

ATextureLibrary *ATextureLibraryManager::LoadLibrary(const TCHAR *a_szPath)
{
    TTRB *pTRB = new TTRB();
    pTRB->Load(a_szPath, 0);
    return CreateLibrary(pTRB);
}

ATextureLibrary *ATextureLibraryManager::AddLibrary(AMaterialLibrary *a_pTextures)
{
    ATextureLibrary *pLibrary = new ATextureLibrary();
    pLibrary->m_pFile = a_pTextures;
    pLibrary->m_bShared = TTRUE;
    m_lLibraries.PushBack(pLibrary);
    for (TINT i = 0; i < a_pTextures->m_oTextures.Size(); i++) {
        if (m_lFree.IsEmpty())
            TDebug_FinalPrintf("out of ATextureLibraryManager::AT2TextureNodes\n");
        AT2TextureNode *pNode = m_lFree.PopBack();
        pNode->Share(a_pTextures->GetTexture(i));
        m_lTextures.PushBack(pNode);
        pLibrary->m_oTextures.PushBack(pNode);
        pNode->m_iUseCount++;
    }
    return pLibrary;
}

ATextureLibrary *ATextureLibraryManager::CreateLibrary(TTRB *a_pTRB)
{
    ATextureLibraryHeader *pHeader = (ATextureLibraryHeader *)a_pTRB->GetSymbolAddress(GetSymbolName("TTL"));
    ATextureLibrary *pLibrary = new ATextureLibrary();
    pLibrary->m_pFile = a_pTRB;
    pLibrary->m_bShared = TFALSE;
    m_lLibraries.PushBack(pLibrary);
    for (TINT i = 0; i < pHeader->m_iCount; i++) {
        void *pDescription = &pHeader->m_pDescriptions[i];
        if (m_lFree.IsEmpty())
            TDebug_FinalPrintf("out of ATextureLibraryManager::AT2TextureNodes\n");
        AT2TextureNode *pNode = m_lFree.PopBack();
        pNode->Load(pDescription);
        m_lTextures.PushBack(pNode);
        pLibrary->m_oTextures.PushBack(pNode);
        pNode->m_iUseCount++;
    }
    return pLibrary;
}

void ATextureLibraryManager::DestroyLibrary(ATextureLibrary *a_pLibrary)
{
    for (TINT i = 0; i < a_pLibrary->m_oTextures.Size(); i++) {
        AT2TextureNode *pNode = a_pLibrary->m_oTextures.At(i);
        pNode->m_iUseCount--;
        pNode->Remove();
        pNode->Unload();
        m_lFree.PushBack(pNode);
    }
    if (!a_pLibrary->m_bShared && a_pLibrary->m_pFile)
        delete (TTRB *)a_pLibrary->m_pFile;
    a_pLibrary->Remove();
    delete a_pLibrary;
}

void ATextureLibraryManager::Create()
{
    for (TINT i = 0; i < MAX_TEXTURES; i++)
        m_lFree.PushBack(new AT2TextureNode());
}

void ATextureLibraryManager::Destroy()
{
    m_lFree.DeleteAll();
}

// Goes through the textures and does nothing (it wrote them out once).
void ATextureLibraryManager::WalkTextures()
{
    T2DList<AT2TextureNode>::Iterator it;
    for (it = m_lTextures.Begin(); it != m_lTextures.End(); ++it) {
    }
}

const TCHAR *ATextureLibraryManager::GetSymbolName(const TCHAR *a_szName)
{
    if (ms_szPrefix) {
        sprintf(s_szSymbolName, "%s_%s", ms_szPrefix, a_szName);
        return s_szSymbolName;
    }
    return a_szName;
}

template <> T2DList<AT2TextureNode>::Iterator T2DList<AT2TextureNode>::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

template <> T2DList<AT2TextureNode>::Iterator T2DList<AT2TextureNode>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}

template <> void T2DList<ATextureLibrary>::PushBack(ATextureLibrary *a_pItem)
{
    a_pItem->InsertBefore(&m_oRoot);
}

template <> TBOOL T2DList<AT2TextureNode>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <> AT2TextureNode *T2DList<AT2TextureNode>::PopBack()
{
    T2GenericDList::Node *pNode = m_oRoot.m_pPrev;
    pNode->Remove();
    return static_cast<AT2TextureNode *>(pNode);
}

template <> void T2DList<AT2TextureNode>::PushBack(AT2TextureNode *a_pItem)
{
    a_pItem->InsertBefore(&m_oRoot);
}

template <> AT2TextureNode *&T2DynamicStack<AT2TextureNode *>::Back()
{
    TINT iIndex = m_iCount - 1;
    return *(AT2TextureNode **)((TUINT8 *)GetBlocks()[iIndex / m_iBlockItems] + (iIndex % m_iBlockItems) * m_iItemSize);
}

template <> void T2DynamicStack<AT2TextureNode *>::PushBack(AT2TextureNode *const &a_rcItem)
{
    Push();
    new (&Back()) AT2TextureNode *(a_rcItem);
}

template <> TINT T2DynamicStack<AT2TextureNode *>::Size() const
{
    return m_iCount;
}

template <> AT2TextureNode *&T2DynamicStack<AT2TextureNode *>::At(TINT a_iIndex)
{
    return *(AT2TextureNode **)((TUINT8 *)GetBlocks()[a_iIndex / m_iBlockItems] + (a_iIndex % m_iBlockItems) * m_iItemSize);
}

template <> AT2TextureNode *T2DList<AT2TextureNode>::PopFront()
{
    T2GenericDList::Node *pNode = m_oRoot.m_pNext;
    pNode->Remove();
    return static_cast<AT2TextureNode *>(pNode);
}

template <> void T2DList<AT2TextureNode>::DeleteAll()
{
    while (!IsEmpty())
        delete PopFront();
}
