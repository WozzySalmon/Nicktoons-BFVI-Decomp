// Unit 0x7F168878: Toshi core unit (includes TEvent, THPTimer, TMath, etc.).
// Ported TEvent and THPTimer from Nicktoons Unite; remaining functions still
// original bytes until matched.

#include <new>
#include "toshi/TEvent.h"
#include "toshi/THPTimer.h"
#include "toshi/TMemory.h"
#include "toshi/TApplication.h"
#include "toshi/TFreeList.h"
#include "toshi/THashTable.h"
#include "toshi/TMath.h"

static inline TBOOL IsDestroyed(const TApplication *a_pApp)
{
    return a_pApp->m_uiState & TApplication::TApplicationFlag_Destroyed;
}

TGenericEmitter::TGenericEmitter(void *a_pOwner)
{
    Create(a_pOwner);
}

TGenericEmitter::~TGenericEmitter()
{
    Destroy();
}

void TGenericEmitter::Create(void *a_pOwner)
{
    m_pOwner = a_pOwner;
}

void TGenericEmitter::Destroy()
{
    TGenericListener *pListener = m_Listeners.Begin();
    while (pListener != m_Listeners.End()) {
        pListener->Disconnect();
        pListener = m_Listeners.Begin();
    }
    m_pOwner = TNULL;
}

void TGenericEmitter::Throw(void *a_pData)
{
    TGenericDList::TNode *pNext;
    for (TGenericDList::TNode *pNode = m_Listeners.Begin(); pNode != m_Listeners.End(); pNode = pNext) {
        TGenericListener *pListener = static_cast<TGenericListener *>(pNode);
        pNext = pNode->m_pNext;
        if (!pListener->m_pCallback(pListener->m_pCaller, m_pOwner, a_pData))
            break;
    }
}

TGenericListener::TGenericListener()
{
    m_pCaller = TNULL;
    m_pCallback = TNULL;
}

TGenericListener::~TGenericListener()
{
    Disconnect();
}

void TGenericListener::Connect(TGenericEmitter *a_pEmitter, void *a_pCaller, t_Callback a_pCallback, TINT a_iPriority)
{
    m_pCaller = a_pCaller;
    m_pCallback = a_pCallback;
    SetPriority(a_iPriority);
    a_pEmitter->m_Listeners.Insert(this);
}

void TGenericListener::Disconnect()
{
    Remove();
    m_pCaller = TNULL;
    m_pCallback = TNULL;
}

THPTimer::THPTimer()
{
    Reset();
}

THPTimer::~THPTimer()
{
}

void THPTimer::Reset()
{
    m_uiCurrentTime = 0;
    m_uiOldTime = 0;
    m_fDelta = 0.0f;
}

void TApplication::Destroy()
{
    m_uiState |= TApplicationFlag_Destroyed;
}

TBOOL TApplication::OnCreate(TINT argc, TCHAR **argv)
{
    m_uiState |= TApplicationFlag_Created;
    return TTRUE;
}

TBOOL TApplication::OnUpdate(TFLOAT a_fDeltaTime)
{
    return !IsDestroyed(this);
}

TFreeList::~TFreeList()
{
}

void TFreeList::Delete(void *a_pData)
{
    Node *pNode = (Node *)a_pData;
    if (m_pFreeHead == TNULL) {
        m_pFreeHead = pNode;
        pNode->m_pNext = TNULL;
    } else {
        pNode->m_pNext = m_pFreeHead;
        m_pFreeHead = pNode;
    }
}

THashTable::t_ItemHashFunc THashTable::SetItemHashFunction(t_ItemHashFunc a_fnHash)
{
    t_ItemHashFunc fnOld = m_ItemHashFunc;
    m_ItemHashFunc = a_fnHash;
    return fnOld;
}

THashTable::t_ItemCompareFunc THashTable::SetItemCompareFunction(t_ItemCompareFunc a_fnCompare)
{
    t_ItemCompareFunc fnOld = m_ItemCompareFunc;
    m_ItemCompareFunc = a_fnCompare;
    return fnOld;
}

TINT *THashTable::GetBuckets()
{
    return m_pBuckets;
}

TFLOAT TMath::Lerp(TFLOAT a_fA, TFLOAT a_fB, TFLOAT a_fT)
{
    return (a_fB - a_fA) * a_fT + a_fA;
}

void TMath::Wrap(TINT &a_riValue, TINT a_iMin, TINT a_iMax)
{
    if (a_riValue > a_iMax)
        a_riValue = a_iMin;
    else if (a_riValue < a_iMin)
        a_riValue = a_iMax;
}
