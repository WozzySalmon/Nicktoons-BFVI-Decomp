// Unit 0x7F168878: Toshi core unit (includes TEvent, THPTimer, TMath, etc.).
// Ported TEvent and THPTimer from Nicktoons Unite; remaining functions still
// original bytes until matched.

#include <new>
#include <stdarg.h>
#include "toshi/TEvent.h"
#include "toshi/THPTimer.h"
#include "toshi/TMemory.h"
#include "toshi/TApplication.h"
#include "toshi/TFreeList.h"
#include "toshi/THashTable.h"
#include "toshi/TMath.h"
#include "toshi/TDebug.h"
#include "toshi/TDList.h"
#include "toshi/TLogFile.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"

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

// SDK/libc and Toshi bare functions keep their address names.
TINT fn_80008228(TCHAR *a_szString, const TCHAR *a_szFormat, va_list a_vArgs) __asm__("fn_80008228");
void fn_80014BF8(const TCHAR *a_szFormat, ...) __asm__("fn_80014BF8");
char *strcat(char *a_szDst, const char *a_szSrc) __asm__("fn_800091AC");
extern TCHAR lbl_80114FC0[0x400] __asm__("lbl_80114FC0");

void TDebug_FinalPrintf(const TCHAR *a_szFormat, ...)
{
    TCHAR *pBuffer = lbl_80114FC0;
    va_list vArgs;
    va_start(vArgs, a_szFormat);
    fn_80008228(pBuffer, a_szFormat, vArgs);
    fn_80014BF8("%s", pBuffer);
}

static inline const TINT &MinRef(const TINT &a_rA, const TINT &a_rB)
{
    return a_rA > a_rB ? a_rB : a_rA;
}

static inline const TINT &MaxRef(const TINT &a_rA, const TINT &a_rB)
{
    return a_rA < a_rB ? a_rB : a_rA;
}

void TLogFile::RecalcLevel()
{
    TINT iMax = 30;
    m_iLevel = MinRef(m_iLevel, iMax);
    TINT iMin = 0;
    m_iLevel = MaxRef(m_iLevel, iMin);

    m_szLevelString[0] = '\0';
    for (TINT i = 0; i < m_iLevel; i++)
        strcat(m_szLevelString, "\t");
}

TFLOAT TMath::LerpTowards(TFLOAT a_fFrom, TFLOAT a_fTo, TFLOAT a_fT)
{
    TFLOAT fValue = (a_fTo - a_fFrom) * a_fT + a_fFrom;
    if (a_fFrom < a_fTo) {
        if (a_fTo < fValue)
            return a_fTo;
    } else if (a_fTo < a_fFrom) {
        if (fValue < a_fTo)
            return a_fTo;
    }
    return fValue;
}

TVector4 TMath::LERPVector4Clip(TVector4 a_vFrom, TVector4 a_vTo, TFLOAT a_fT)
{
    a_vFrom.x = LerpTowards(a_vFrom.x, a_vTo.x, a_fT);
    a_vFrom.y = LerpTowards(a_vFrom.y, a_vTo.y, a_fT);
    a_vFrom.z = LerpTowards(a_vFrom.z, a_vTo.z, a_fT);
    return a_vFrom;
}

TMatrix44 lbl_800CFD50(2.0f, -2.0f, 1.0f, 1.0f, -3.0f, 3.0f, -2.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
                       0.0f, 0.0f);
