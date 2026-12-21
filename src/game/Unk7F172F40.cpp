// Unit 0x7F172F40: Toshi container unit (T2GenericDynamicVector,
// T2GenericRedBlackTree, T2GenericSList, T2GenericDList, etc.).
// Ported T2GenericDynamicVector, T2GenericRedBlackTree, and T2GenericSList::Size
// from Nicktoons Unite; remaining functions still original bytes until matched.

#include <new>
#include "toshi/T2DynamicVector.h"
#include "toshi/T2RedBlackTree.h"
#include "toshi/T2SList.h"
#include "toshi/T2DList.h"
#include "toshi/T2ObjectPool.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "toshi/TSingleton.h"
#include "toshi/TNodeList.h"
#include "toshi/THPTimer.h"
#include "toshi/TScheduler.h"
#include "toshi/TString8.h"

template <class T>
static inline const T &TMin(const T &a_rA, const T &a_rB)
{
    return a_rA > a_rB ? a_rB : a_rA;
}

template <class T>
static inline const T &TMax(const T &a_rA, const T &a_rB)
{
    return a_rA < a_rB ? a_rB : a_rA;
}

T2GenericDynamicVector::T2GenericDynamicVector(T2Allocator *a_pAllocator, TINT a_iInitialSize, TINT a_iGrowSize,
                                               TINT a_iElementSize)
{
    m_pAllocator = a_pAllocator;
    m_iGrowSize = a_iGrowSize;
    m_iNumElements = 0;
    m_iAllocSize = a_iInitialSize;
    m_poElements = (a_iInitialSize > 0) ? a_pAllocator->Malloc(a_iInitialSize * a_iElementSize) : TNULL;
}

void T2GenericDynamicVector::Grow(TINT a_iNumElements, TINT a_iElementSize)
{
    TINT iNewSize = m_iNumElements + a_iNumElements;
    if (iNewSize > m_iAllocSize) {
        TINT iCurSize = m_iAllocSize;
        do {
            if (m_iGrowSize == -1)
                iCurSize = TMax(2, iCurSize * 2);
            else
                iCurSize += m_iGrowSize;
        } while (iNewSize > iCurSize);
        Reallocate(iCurSize, a_iElementSize);
    }
}

void T2GenericDynamicVector::Reallocate(TINT a_iNewSize, TINT a_iElementSize)
{
    if (a_iNewSize != m_iAllocSize) {
        void *pElements = TNULL;
        if (a_iNewSize > 0) {
            pElements = m_pAllocator->Malloc(a_iNewSize * a_iElementSize);
            TINT iCopySize = TMin(m_iNumElements, a_iNewSize) * a_iElementSize;
            TUtil::MemCopy(pElements, m_poElements, iCopySize);
        }
        m_iAllocSize = a_iNewSize;
        m_iNumElements = TMin(m_iNumElements, m_iAllocSize);
        if (m_poElements)
            m_pAllocator->Free(m_poElements);
        m_poElements = pElements;
    }
}

void T2GenericDynamicVector::InsertGap(TINT a_iIndex, TINT a_iCount, TINT a_iElementSize)
{
    if (m_iNumElements + a_iCount > m_iAllocSize) {
        TINT iNewSize = m_iAllocSize + a_iCount;
        if (m_iGrowSize == -1)
            iNewSize = TMax(iNewSize, m_iAllocSize * 2);
        else
            iNewSize = TMax(iNewSize, m_iAllocSize + m_iGrowSize);
        void *pElements = m_pAllocator->Malloc(iNewSize * a_iElementSize);
        if (m_poElements) {
            if (a_iIndex > 0)
                TUtil::MemCopy(pElements, m_poElements, a_iIndex * a_iElementSize);
            TINT iRest = m_iNumElements - a_iIndex;
            if (iRest > 0)
                TUtil::MemCopy((TUINT8 *)pElements + (a_iIndex + a_iCount) * a_iElementSize,
                               (TUINT8 *)m_poElements + a_iIndex * a_iElementSize, iRest * a_iElementSize);
            m_pAllocator->Free(m_poElements);
        }
        m_poElements = pElements;
        m_iAllocSize = iNewSize;
        m_iNumElements += a_iCount;
    } else {
        if (a_iIndex < m_iNumElements)
            TUtil::MemMove((TUINT8 *)m_poElements + (a_iIndex + a_iCount) * a_iElementSize,
                           (TUINT8 *)m_poElements + a_iIndex * a_iElementSize,
                           (m_iNumElements - a_iIndex) * a_iElementSize);
        m_iNumElements += a_iCount;
    }
}

T2GenericRedBlackTreeNode::T2GenericRedBlackTreeNode()
{
}

T2GenericRedBlackTreeNode::T2GenericRedBlackTreeNode(TINT a_iUnused)
{
    m_iRed = 0;
    m_pParent = this;
    m_pRight = this;
    m_pLeft = this;
}

T2GenericRedBlackTreeNode::~T2GenericRedBlackTreeNode()
{
}

T2GenericRedBlackTree::T2GenericRedBlackTree(T2Allocator *a_pAllocator)
    : m_pAllocator(a_pAllocator)
{
    m_iNumElements = 0;
    m_oRoot.m_iRed = 0;
    m_oRoot.m_pRight = &ms_oNil;
    m_oRoot.m_pLeft = &ms_oNil;
    m_oRoot.m_pParent = &ms_oNil;
}

T2GenericRedBlackTree::~T2GenericRedBlackTree()
{
}

void T2GenericRedBlackTree::LeftRotate(T2GenericRedBlackTreeNode *a_pNode)
{
    T2GenericRedBlackTreeNode *pRight = a_pNode->m_pRight;
    a_pNode->m_pRight = pRight->m_pLeft;
    if (pRight->m_pLeft != &ms_oNil)
        pRight->m_pLeft->m_pParent = a_pNode;
    pRight->m_pParent = a_pNode->m_pParent;
    if (a_pNode == a_pNode->m_pParent->m_pLeft)
        a_pNode->m_pParent->m_pLeft = pRight;
    else
        a_pNode->m_pParent->m_pRight = pRight;
    pRight->m_pLeft = a_pNode;
    a_pNode->m_pParent = pRight;
}

void T2GenericRedBlackTree::RightRotate(T2GenericRedBlackTreeNode *a_pNode)
{
    T2GenericRedBlackTreeNode *pLeft = a_pNode->m_pLeft;
    a_pNode->m_pLeft = pLeft->m_pRight;
    if (pLeft->m_pRight != &ms_oNil)
        pLeft->m_pRight->m_pParent = a_pNode;
    pLeft->m_pParent = a_pNode->m_pParent;
    if (a_pNode == a_pNode->m_pParent->m_pLeft)
        a_pNode->m_pParent->m_pLeft = pLeft;
    else
        a_pNode->m_pParent->m_pRight = pLeft;
    pLeft->m_pRight = a_pNode;
    a_pNode->m_pParent = pLeft;
}

T2GenericRedBlackTreeNode *T2GenericRedBlackTree::Insert(T2GenericRedBlackTreeNode *a_pNode)
{
    T2GenericRedBlackTreeNode *pNode = a_pNode;
    m_iNumElements++;
    T2GenericRedBlackTreeNode *pResult = pNode;
    pResult->m_iRed = 1;

    while (pNode->m_pParent->m_iRed != 0) {
        T2GenericRedBlackTreeNode *pParent = pNode->m_pParent;
        T2GenericRedBlackTreeNode *pGrandParent = pParent->m_pParent;

        if (pParent == pGrandParent->m_pLeft) {
            T2GenericRedBlackTreeNode *pUncle = pGrandParent->m_pRight;
            if (pUncle->m_iRed != 0) {
                pParent->m_iRed = 0;
                pUncle->m_iRed = 0;
                pNode->m_pParent->m_pParent->m_iRed = 1;
                pNode = pNode->m_pParent->m_pParent;
            } else {
                if (pNode == pParent->m_pRight) {
                    pNode = pParent;
                    LeftRotate(pNode);
                }
                pNode->m_pParent->m_iRed = 0;
                pNode->m_pParent->m_pParent->m_iRed = 1;
                RightRotate(pNode->m_pParent->m_pParent);
            }
        } else {
            T2GenericRedBlackTreeNode *pUncle = pGrandParent->m_pLeft;
            if (pUncle->m_iRed != 0) {
                pParent->m_iRed = 0;
                pUncle->m_iRed = 0;
                pNode->m_pParent->m_pParent->m_iRed = 1;
                pNode = pNode->m_pParent->m_pParent;
            } else {
                if (pNode == pParent->m_pLeft) {
                    pNode = pParent;
                    RightRotate(pNode);
                }
                pNode->m_pParent->m_iRed = 0;
                pNode->m_pParent->m_pParent->m_iRed = 1;
                LeftRotate(pNode->m_pParent->m_pParent);
            }
        }
    }

    m_oRoot.m_pLeft->m_iRed = 0;
    return pResult;
}

T2GenericRedBlackTreeNode *T2GenericRedBlackTree::GetSuccessorOf(const T2GenericRedBlackTreeNode *a_pNode)
{
    T2GenericRedBlackTreeNode *pNode = a_pNode->m_pRight;

    if (pNode != &ms_oNil) {
        while (pNode->m_pLeft != &ms_oNil)
            pNode = pNode->m_pLeft;
        return pNode;
    }

    pNode = a_pNode->m_pParent;
    while (a_pNode == pNode->m_pRight) {
        a_pNode = pNode;
        pNode = pNode->m_pParent;
    }
    if (pNode->m_pParent == pNode)
        return &ms_oNil;
    return pNode;
}

T2GenericRedBlackTreeNode *T2GenericRedBlackTree::GetFirstNode() const
{
    T2GenericRedBlackTreeNode *pNode = &m_oRoot;
    while (pNode->m_pLeft != &ms_oNil)
        pNode = pNode->m_pLeft;
    return pNode;
}

void T2GenericRedBlackTree::DeleteFixUp(T2GenericRedBlackTreeNode *a_pNode)
{
    T2GenericRedBlackTreeNode *pRoot = m_oRoot.m_pLeft;

    while (a_pNode->m_iRed == 0 && pRoot != a_pNode) {
        T2GenericRedBlackTreeNode *pParent = a_pNode->m_pParent;

        if (a_pNode == pParent->m_pLeft) {
            T2GenericRedBlackTreeNode *pSibling = pParent->m_pRight;
            if (pSibling->m_iRed != 0) {
                pSibling->m_iRed = 0;
                a_pNode->m_pParent->m_iRed = 1;
                LeftRotate(a_pNode->m_pParent);
                pSibling = a_pNode->m_pParent->m_pRight;
            }
            if (pSibling->m_pRight->m_iRed == 0 && pSibling->m_pLeft->m_iRed == 0) {
                pSibling->m_iRed = 1;
                a_pNode = a_pNode->m_pParent;
            } else {
                if (pSibling->m_pRight->m_iRed == 0) {
                    pSibling->m_pLeft->m_iRed = 0;
                    pSibling->m_iRed = 1;
                    RightRotate(pSibling);
                    pSibling = a_pNode->m_pParent->m_pRight;
                }
                pSibling->m_iRed = a_pNode->m_pParent->m_iRed;
                a_pNode->m_pParent->m_iRed = 0;
                pSibling->m_pRight->m_iRed = 0;
                LeftRotate(a_pNode->m_pParent);
                a_pNode = pRoot;
            }
        } else {
            T2GenericRedBlackTreeNode *pSibling = pParent->m_pLeft;
            if (pSibling->m_iRed != 0) {
                pSibling->m_iRed = 0;
                a_pNode->m_pParent->m_iRed = 1;
                RightRotate(a_pNode->m_pParent);
                pSibling = a_pNode->m_pParent->m_pLeft;
            }
            if (pSibling->m_pRight->m_iRed == 0 && pSibling->m_pLeft->m_iRed == 0) {
                pSibling->m_iRed = 1;
                a_pNode = a_pNode->m_pParent;
            } else {
                if (pSibling->m_pLeft->m_iRed == 0) {
                    pSibling->m_pRight->m_iRed = 0;
                    pSibling->m_iRed = 1;
                    LeftRotate(pSibling);
                    pSibling = a_pNode->m_pParent->m_pLeft;
                }
                pSibling->m_iRed = a_pNode->m_pParent->m_iRed;
                a_pNode->m_pParent->m_iRed = 0;
                pSibling->m_pLeft->m_iRed = 0;
                RightRotate(a_pNode->m_pParent);
                a_pNode = pRoot;
            }
        }
    }

    a_pNode->m_iRed = 0;
}

T2GenericRedBlackTreeNode *T2GenericRedBlackTree::DeleteNode(T2GenericRedBlackTreeNode *a_pNode)
{
    T2GenericRedBlackTreeNode *pRemoved;
    if (a_pNode->m_pLeft != &ms_oNil && a_pNode->m_pRight != &ms_oNil)
        pRemoved = GetSuccessorOf(a_pNode);
    else
        pRemoved = a_pNode;

    T2GenericRedBlackTreeNode *pChild = pRemoved->m_pLeft != &ms_oNil ? pRemoved->m_pLeft : pRemoved->m_pRight;

    T2GenericRedBlackTreeNode *pParent = pRemoved->m_pParent;
    pChild->m_pParent = pParent;
    if (&m_oRoot == pParent) {
        m_oRoot.m_pLeft = pChild;
    } else {
        pParent = pRemoved->m_pParent;
        if (pRemoved == pParent->m_pLeft)
            pParent->m_pLeft = pChild;
        else
            pParent->m_pRight = pChild;
    }

    if (pRemoved != a_pNode) {
        pRemoved->m_pLeft = a_pNode->m_pLeft;
        pRemoved->m_pRight = a_pNode->m_pRight;
        pRemoved->m_pParent = a_pNode->m_pParent;
        a_pNode->m_pLeft->m_pParent = a_pNode->m_pRight->m_pParent = pRemoved;
        pParent = a_pNode->m_pParent;
        if (a_pNode == pParent->m_pLeft)
            pParent->m_pLeft = pRemoved;
        else
            pParent->m_pRight = pRemoved;

        if (pRemoved->m_iRed == 0) {
            pRemoved->m_iRed = a_pNode->m_iRed;
            DeleteFixUp(pChild);
        } else {
            pRemoved->m_iRed = a_pNode->m_iRed;
        }
        m_iNumElements--;
        return a_pNode;
    }

    if (pRemoved->m_iRed == 0)
        DeleteFixUp(pChild);
    m_iNumElements--;
    return pRemoved;
}

T2GenericRedBlackTreeNode T2GenericRedBlackTree::ms_oNil(0);

TUINT T2GenericSList::Size() const
{
    TUINT uiSize = 0;
    for (Node *pIt = Begin(); pIt != End(); pIt = pIt->Next())
        uiSize++;
    return uiSize;
}

void T2GenericDList::Node::InsertBefore(Node *a_pInsertBefore)
{
    m_pNext = a_pInsertBefore;
    m_pPrev = a_pInsertBefore->m_pPrev;
    a_pInsertBefore->m_pPrev = this;
    m_pPrev->m_pNext = this;
}

void T2GenericDList::Node::InsertAfter(Node *a_pInsertAfter)
{
    m_pPrev = a_pInsertAfter;
    m_pNext = a_pInsertAfter->m_pNext;
    a_pInsertAfter->m_pNext = this;
    m_pNext->m_pPrev = this;
}

void T2GenericDList::Node::Remove()
{
    m_pPrev->m_pNext = m_pNext;
    m_pNext->m_pPrev = m_pPrev;
    m_pNext = this;
    m_pPrev = this;
}

void T2GenericDList::Clear()
{
    for (Node *pNode = m_oRoot.m_pNext; pNode != &m_oRoot; pNode = m_oRoot.m_pNext)
        pNode->Remove();
}

class TUnkPointerVector : public T2GenericDynamicVector {
public:
    TUnkPointerVector(T2Allocator *a_pAllocator, TINT a_iInitialSize, TINT a_iGrowSize)
        : T2GenericDynamicVector(a_pAllocator, a_iInitialSize, a_iGrowSize, sizeof(void *))
    {
    }

    void PushBack(void *const &a_rValue);
    void *&Back();
    void PopBack();
};

class TUnk7F173460 {
public:
    TUnk7F173460(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize);
    void Push();
    void Pop();
    void Init(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize);

    T2Allocator *m_pAllocator; // 0x0
    TINT m_iItemSize;          // 0x4
    TINT m_iBlockItems;        // 0x8
    TINT m_iCount;             // 0xC
    TUnkPointerVector m_vBlocks; // 0x10
};

class T2GlobalAllocator : public T2Allocator {
public:
    virtual void *Malloc(TUINT a_uiSize);
    virtual void *Malloc(TUINT a_uiSize, TUINT a_uiAlignment);
    virtual void Free(void *a_pMem);
    virtual TUINT GetUsedSize() const;
    virtual TUINT GetCapacity() const;
    virtual TBOOL CanAllocate(TUINT a_uiSize) const;
    virtual void *TryMalloc(TUINT a_uiSize);
    virtual void *TryMalloc(TUINT a_uiSize, TUINT a_uiAlignment);
};

extern T2GlobalAllocator lbl_80136388;

TUnk7F173460::TUnk7F173460(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize)
    : m_pAllocator(a_pAllocator), m_iItemSize(0), m_iBlockItems(0), m_iCount(0),
      m_vBlocks(&lbl_80136388, 0x40, 0x40)
{
    Init(a_pAllocator, a_iBlockItems, a_iItemSize);
}

void TUnk7F173460::Push()
{
    if (m_iCount == (m_iCount / m_iBlockItems) * m_iBlockItems) {
        void *pBlock = m_pAllocator->Malloc(m_iBlockItems * m_iItemSize);
        m_vBlocks.PushBack(pBlock);
    }
    m_iCount++;
}

void TUnk7F173460::Pop()
{
    m_iCount--;
    if (m_iCount == (m_iCount / m_iBlockItems) * m_iBlockItems) {
        void *pBlock = m_vBlocks.Back();
        m_vBlocks.PopBack();
        m_pAllocator->Free(pBlock);
    }
}

void TUnk7F173460::Init(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize)
{
    m_pAllocator = a_pAllocator;
    m_iItemSize = a_iItemSize;
    m_iBlockItems = a_iBlockItems;
    m_iCount = 0;
}

void TUnkPointerVector::PushBack(void *const &a_rValue)
{
    Grow(1, sizeof(void *));
    new (&((void **)m_poElements)[m_iNumElements]) (void *)(a_rValue);
    m_iNumElements++;
}

void *&TUnkPointerVector::Back()
{
    return ((void **)m_poElements)[m_iNumElements - 1];
}

void TUnkPointerVector::PopBack()
{
    m_iNumElements--;
}

void T2GenericObjectPool::Initialise(UnusedObject *a_pObjects, TUINT a_uiMaxNumber, TUINT a_uiObjectSize)
{
    m_pHead = a_pObjects;
    if ((TINT)a_uiMaxNumber > 1) {
        TUINT uiCount = a_uiMaxNumber - 1;
        UnusedObject *pNext = (UnusedObject *)((TUINT)a_uiObjectSize + (TUINT)a_pObjects);
        do {
            a_pObjects->pNextObject = pNext;
            a_pObjects = pNext;
            pNext = (UnusedObject *)((TUINT8 *)a_pObjects + a_uiObjectSize);
        } while (--uiCount);
    }
    a_pObjects->pNextObject = TNULL;
}TUINT T2GenericObjectPool::GetNumFreeObjects() const
{
    TUINT uiNumber = 0;
    for (UnusedObject *pIt = m_pHead; pIt != TNULL; pIt = pIt->pNextObject)
        uiNumber++;
    return uiNumber;
}

T2GenericObjectPool::UnusedObject *T2GenericObjectPool::GetObject()
{
    UnusedObject *pNode = m_pHead;
    m_pHead = pNode->pNextObject;
    return pNode;
}

void T2GenericObjectPool::ReturnObject(UnusedObject *a_pObject)
{
    a_pObject->pNextObject = m_pHead;
    m_pHead = a_pObject;
}

class TKernelInterface;
template <> class TSingleton<TKernelInterface> {
public:
    TSingleton();
    ~TSingleton();

    static TKernelInterface *ms_pSingleton __asm__("lbl_801356A4");
};

class TScheduler;

class TDLL {
public:
    TDLL();
    virtual ~TDLL();

    TBOOL Load(const TString8 &a_rFileName) __asm__("fn_7F190260");
    const TString8 &GetFileName() const __asm__("fn_7F19026C");

    TString8 m_oFileName; // 0x0
    TINT m_iUnk0C;        // 0xC
};

class TKernelInterfaceDLL : public TDLL, public TNodeList<TKernelInterfaceDLL>::TNode {
public:
    TKernelInterfaceDLL() {}
    virtual ~TKernelInterfaceDLL() {}
};

class TKernelInterface : public TSingleton<TKernelInterface> {
public:
    TKernelInterface();
    ~TKernelInterface();

    static TBOOL Create();
    static void Destroy();
    void Update();
    TKernelInterfaceDLL *LoadInterface(const TString8 &a_rFileName);
    TKernelInterfaceDLL *FindInterface(const TString8 &a_rFileName);

    THPTimer *GetSystemTimer() { return &m_oSysTimer; }

    TGenericEmitter m_oEmitter;                   // 0x4
    TScheduler *m_pScheduler;                     // 0x10
    TNodeList<TKernelInterfaceDLL> m_Interfaces;  // 0x14
    TINT m_iUnk24;                                // 0x24
    THPTimer m_oSysTimer;                         // 0x28
    TFLOAT m_fDeltaTime;                          // 0x38
    TFLOAT m_fAvgFPS;                             // 0x3C
    TUINT m_uiNumFrames;                          // 0x40
    TINT m_iUnk44;                                // 0x44
};

inline TSingleton<TKernelInterface>::TSingleton()
{
    ms_pSingleton = static_cast<TKernelInterface *>(this);
}

inline TSingleton<TKernelInterface>::~TSingleton()
{
    ms_pSingleton = TNULL;
}

TKernelInterface::TKernelInterface()
    : m_oEmitter(this), m_pScheduler(TNULL), m_iUnk24(0)
{
    m_uiNumFrames = 0;
    m_iUnk44 = 0;
    m_fDeltaTime = 0.0f;
    m_fAvgFPS = 0.0f;
}

TKernelInterface::~TKernelInterface()
{
}

TBOOL TKernelInterface::Create()
{
    TKernelInterface *pKernel = new TKernelInterface;
    pKernel->m_pScheduler = new TScheduler;
    return TTRUE;
}

void TKernelInterface::Destroy()
{
    delete ms_pSingleton->m_pScheduler;
    delete ms_pSingleton;
}

void TKernelInterface::Update()
{
    THPTimer *pTimer = &m_oSysTimer;
    pTimer->Update();
    TFLOAT fDelta = pTimer->m_fDelta;
    m_fDeltaTime += fDelta;
    TFLOAT fFPS = 1.0f / fDelta;
    if (!(m_fDeltaTime <= 1.0f)) {
        m_fAvgFPS += fFPS;
        m_fAvgFPS *= 0.5f;
        m_fDeltaTime = 0.0f;
    }
    m_uiNumFrames++;
    m_pScheduler->Update();
}

TKernelInterfaceDLL *TKernelInterface::LoadInterface(const TString8 &a_rFileName)
{
    TKernelInterfaceDLL *pDLL = FindInterface(a_rFileName);
    if (pDLL)
        return pDLL;

    pDLL = new TKernelInterfaceDLL;
    if (!pDLL->Load(a_rFileName)) {
        delete pDLL;
        return TNULL;
    }
    m_Interfaces.InsertHead(pDLL);
    return pDLL;
}

TKernelInterfaceDLL *TKernelInterface::FindInterface(const TString8 &a_rFileName)
{
    TNodeList<TKernelInterfaceDLL>::Iterator it = m_Interfaces.Begin();
    while (it != m_Interfaces.End()) {
        if (it->GetFileName() == a_rFileName)
            return it;
        it++;
    }
    return TNULL;
}
