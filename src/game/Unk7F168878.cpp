// Unit 0x7F168878: Toshi core unit (includes TEvent, THPTimer, TMath, etc.).
// Ported TEvent and THPTimer from Nicktoons Unite; remaining functions still
// original bytes until matched.

#include <new>
#include "toshi/TTextureNames.h"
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
#include "toshi/TFile.h"
#include "toshi/TStringManager.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"

extern const TCHAR *lbl_8007D620[3] __asm__("lbl_8007D620");

extern "C" TFLOAT fn_7F1E8008(TFLOAT a_fValue);
extern "C" TFLOAT fn_7F1E8288(TFLOAT a_fBase, TFLOAT a_fExponent);
extern "C" TFLOAT fn_7F1E897C(TFLOAT a_fValue);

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

TBOOL THashTable::Create(TINT a_iItemCountTotal, TINT a_iItemSize, TINT a_iBucketSize, TINT a_iHashNodeCount)
{
    if (m_pBuckets != TNULL)
        return TFALSE;

    if (a_iItemCountTotal > a_iHashNodeCount)
        a_iHashNodeCount = a_iItemCountTotal;

    m_iItemSize = a_iItemSize;
    m_iBucketSize = a_iBucketSize;
    m_iHashNodeCountTotal = a_iHashNodeCount;
    m_iItemCount = 0;
    m_iItemCountTotal = a_iItemCountTotal;

    m_pBuckets = new TINT[m_iBucketSize];
    m_pHashNodes = new HashNode[m_iHashNodeCountTotal];
    m_pItems = new TUINT8[m_iItemSize * m_iItemCountTotal];

    SetItemHashFunction(DefaultItemHashFunc);
    SetItemCompareFunction(DefaultItemCompareFunc);

    for (TINT i = 0; i < m_iBucketSize; i++)
        m_pBuckets[i] = INVALID_BUCKET_ID;

    return TTRUE;
}

THashTable::HashNode *THashTable::Append(void *a_pData)
{
    if (GetBuckets() == TNULL)
        return TNULL;

    if (m_iHashNodeCount == m_iHashNodeCountTotal || m_iItemCount == m_iItemCountTotal)
        return TNULL;

    TUINT32 uiHash = m_ItemHashFunc(a_pData, m_iItemSize, m_iBucketSize);
    HashNode *pNode = &m_pHashNodes[m_iHashNodeCount];
    pNode->iNext = m_pBuckets[uiHash];
    pNode->iItemIndex = m_iItemCount;

    TUtil::MemCopy(m_pItems + m_iItemCount * m_iItemSize, a_pData, m_iItemSize);

    m_pBuckets[uiHash] = m_iHashNodeCount;
    m_iHashNodeCount++;
    m_iItemCount++;

    return pNode;
}

void TLogFile::Print(const TCHAR *a_szFormat, ...)
{
    if (m_pFile != TNULL) {
        TCHAR szString[1024];
        va_list vArgs;
        va_start(vArgs, a_szFormat);

        TStringManager::String8FormatV(szString, sizeof(szString), a_szFormat, vArgs);

        if (m_bAllowIndentation == TTRUE)
            m_pFile->CPrintf("%s%s", m_szLevelString, szString);
        else
            m_pFile->CPrintf(szString);
    }
}

template <class T>
inline const T *NotNull(const T *a_pString)
{
    return a_pString != TNULL ? a_pString : "";
}

void TLogFile::Log(TUtil::LogType a_eType, const TCHAR *a_szStr1, const TCHAR *a_szStr2, const TCHAR *a_szFormat,
                   ...)
{
    if (m_pFile != TNULL) {
        va_list vArgs;
        va_start(vArgs, a_szFormat);

        TCHAR szTime[128];
        szTime[0] = '\0';

        if (m_bIsSimpleMode == TTRUE) {
            if (m_bAllowIndentation == TTRUE)
                m_pFile->CPrintf("%d [%s]: %s", m_iTotalLogCount, lbl_8007D620[a_eType], m_szLevelString);
        } else {
            m_pFile->CPrintf("%d [%s] [%s]: %s: %s: %s", m_iTotalLogCount, lbl_8007D620[a_eType], szTime, a_szStr1,
                             NotNull(a_szStr2), m_bAllowIndentation == TTRUE ? m_szLevelString : NotNull<TCHAR>(TNULL));
        }

        m_pFile->VCPrintf(a_szFormat, vArgs);
        m_pFile->CPrintf("\n");

        m_aiTypeCounts[a_eType]++;
        m_iTotalLogCount++;
    }
}

TBOOL TMath::LineVsLine2D(const TVector2 &a_rcStart1, const TVector2 &a_rcEnd1, const TVector2 &a_rcStart2,
                          const TVector2 &a_rcEnd2, TFLOAT &a_rfT)
{
    TVector2 vLine1 = a_rcEnd1;
    TVector2 vLine2 = a_rcEnd2;
    vLine1 -= a_rcStart1;
    vLine2 -= a_rcStart2;
    TFLOAT fDenom = vLine2.y * vLine1.x - vLine2.x * vLine1.y;

    if (fDenom == 0.0f)
        return TFALSE;

    TVector2 vDiff = a_rcStart1;
    vDiff -= a_rcStart2;
    a_rfT = (vLine2.x * vDiff.y - vLine2.y * vDiff.x) / fDenom;
    return TTRUE;
}

TINT TMath::RayVsCircle3D(const TVector4 &a_rcRayOrigin, const TVector4 &a_rcRayDir, const TVector4 &a_rcCenter,
                          TFLOAT a_fRadius, TFLOAT &a_rfNear, TFLOAT &a_rfFar)
{
    TVector4 vecRayToCenter = a_rcCenter;
    vecRayToCenter -= a_rcRayOrigin;
    TFLOAT fRadiusSq = a_fRadius * a_fRadius;
    TFLOAT fDistToCenterSq = vecRayToCenter.MagnitudeSq();

    if (!(fDistToCenterSq < fRadiusSq)) {
        TFLOAT fDot = vecRayToCenter.Unk7F299154(a_rcRayDir);
        if (fDot < 0.0f)
            return 0;
        if (fDistToCenterSq - fDot * fDot > fRadiusSq)
            return 0;
    }

    vecRayToCenter *= -1.0f;
    TFLOAT fDot = vecRayToCenter.Unk7F299154(a_rcRayDir) * 2.0f;
    TFLOAT fDisc = fDot * fDot - (fDistToCenterSq - fRadiusSq) * 4.0f;

    if (fDisc < 0.0f)
        return 0;

    TFLOAT fRoot = fn_7F1E897C(fDisc);
    a_rfNear = (-fDot - fRoot) * 0.5f;
    a_rfFar = (-fDot + fRoot) * 0.5f;
    return 2;
}

static TFLOAT lbl_8013630C __asm__("lbl_8013630C");
static TINT lbl_80136310 __asm__("lbl_80136310");
static TFLOAT lbl_80136314 __asm__("lbl_80136314");
static TINT lbl_80136318 __asm__("lbl_80136318");
static TFLOAT lbl_8013631C __asm__("lbl_8013631C");
static TINT lbl_80136320 __asm__("lbl_80136320");

TFLOAT TMath::Gain075(TFLOAT a_fValue)
{
    if (!lbl_80136310) {
        lbl_8013630C = fn_7F1E8008(0.25f);
        lbl_80136310 = 1;
    }
    if (!lbl_80136318) {
        lbl_80136314 = 1.0f / fn_7F1E8008(0.5f);
        lbl_80136318 = 1;
    }
    if (!lbl_80136320) {
        lbl_8013631C = lbl_8013630C * lbl_80136314;
        lbl_80136320 = 1;
    }

    if (a_fValue < 0.5f)
        return fn_7F1E8288(a_fValue * 2.0f, lbl_8013631C) * 0.5f;

    return 1.0f - fn_7F1E8288(2.0f - a_fValue * 2.0f, lbl_8013631C) * 0.5f;
}
