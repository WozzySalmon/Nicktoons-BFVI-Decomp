// Stub written by tools/gen_class_stubs.py: only the registration of
// class TTask: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TTask.h"
#include "toshi/TStringManager.h"
#include "toshi/TRandom.h"
#include "toshi/TScheduler.h"
#include "toshi/THPTimer.h"
#include "toshi/TMath.h"

// The kernel's singleton pointer and its update counter (see TKernelInterface).
class TKernelInterface {
public:
    THPTimer *GetSystemTimer() { return &m_oSysTimer; }

    TUINT8 m_aUnk00[0x28];
    THPTimer m_oSysTimer; // 0x28
};
extern TKernelInterface *g_pKernel __asm__("lbl_801356A4");
extern TBOOL lbl_80135684;

// The C library functions used here (in main.dol's .text).
extern "C" {
unsigned int fn_80009404(const char *a_szString) __asm__("strlen");
char *strstr(const char *a_szString, const char *a_szFind) __asm__("strstr");
int atoi(const char *a_szString) __asm__("fn_80008310");
TWCHAR *fn_800097DC(TWCHAR *a_wszDst, const TWCHAR *a_wszSrc) __asm__("fn_800097DC");
TWCHAR *fn_800098D4(TWCHAR *a_wszDst, const TWCHAR *a_wszSrc, TINT a_iLength) __asm__("fn_800098D4");
TINT fn_80008228(TCHAR *a_szString, const TCHAR *a_szFormat, va_list a_vArgs) __asm__("fn_80008228");
TINT fn_80008284(TWCHAR *a_wszString, const TWCHAR *a_wszFormat, va_list a_vArgs) __asm__("fn_80008284");
}

// In src/game/Unk7F17910C.cpp: the integer to text conversion.
TCHAR *fn_7F17923C(TINT a_iValue, TCHAR *a_szString, TINT a_iRadix) __asm__("fn_7F17923C");

// newlib's ctype table.
extern const TCHAR lbl_8007B7D9[];

// The string pools holder (0xC bytes), as in Nicktoons Unite!'s
// TUnk80196050.
class TUnk80135688 {
public:
    TUnk80135688();
    ~TUnk80135688();

    static void Destroy();

    static TUnk80135688 *ms_pInstance __asm__("lbl_80135688");

    TINT m_iUnk00;                   // 0x0: not used here
    TPString8Pool *m_pString8Pool;   // 0x4
    TPString16Pool *m_pString16Pool; // 0x8
};

TDEFINE_CLASS_NORUNTIME(TTask, TObject, 0x10000, 1);

TBOOL TTask::IsActive() const
{
    return (m_State >> 1) & 1;
}

TBOOL TTask::IsDying() const
{
    return (m_State >> 2) & 1;
}

TBOOL TTask::OnCreate()
{
    return TTRUE;
}

TBOOL TTask::OnUpdate(TFLOAT a_fDeltaTime)
{
    return TTRUE;
}

void TTask::OnPreDestroy()
{
}

void TTask::OnDestroy()
{
}

TBOOL TTask::OnChildDying(TTask *a_pChild)
{
    return TTRUE;
}

void TTask::OnChildDied(TClass *a_pClass, TTask *a_pDeletedTask)
{
}

void TTask::OnActivate()
{
}

void TTask::OnDeactivate()
{
}

TBOOL TTask::IsCreated() const
{
    return (m_State & State_Created) ? TTRUE : TFALSE;
}

TUnk80135688 *TUnk80135688::ms_pInstance = TNULL;

TUnk80135688::TUnk80135688()
{
    ms_pInstance = this;
    m_pString8Pool = TNULL;
    m_pString16Pool = TNULL;
}

TUnk80135688::~TUnk80135688()
{
    ms_pInstance = TNULL;
}

void TUnk80135688::Destroy()
{
    delete ms_pInstance;
}

TINT TStringManager::String8Length(const TCHAR *a_szString)
{
    return fn_80009404(a_szString);
}

const TCHAR *TStringManager::String8FindChar(const TCHAR *a_szString, TCHAR a_cChar)
{
    TCHAR cChar;
    while ((cChar = *a_szString) != '\0') {
        if (cChar == a_cChar)
            return a_szString;
        a_szString++;
    }
    return TNULL;
}

const TCHAR *TStringManager::String8FindString(const TCHAR *a_szString, const TCHAR *a_szFind)
{
    return strstr(a_szString, a_szFind);
}

TCHAR *TStringManager::String8IntToString(TINT a_iValue, TCHAR *a_szString, TINT a_iRadix)
{
    return fn_7F17923C(a_iValue, a_szString, a_iRadix);
}

TCHAR TStringManager::CharToLower(TINT a_iChar)
{
    if (*(lbl_8007B7D9 + (TUINT)a_iChar) & 1)
        a_iChar += 0x20;
    return a_iChar;
}

TINT TStringManager::String8ToInt(const TCHAR *a_szString)
{
    return atoi(a_szString);
}

void TStringManager::String8ToLowerCase(TCHAR *a_szString)
{
    while (*a_szString != '\0') {
        *a_szString = (TCHAR)CharToLower(*a_szString);
        a_szString++;
    }
}

static inline const TINT &MinRef(const TINT &a_rA, const TINT &a_rB)
{
    return a_rA > a_rB ? a_rB : a_rA;
}

TWCHAR *TStringManager::String16CopySafe(TWCHAR *a_wszDst, const TWCHAR *a_wszSrc, TINT a_iSize)
{
    TINT iLength = String16Length(a_wszSrc);
    TINT iMax = a_iSize - 1;
    TINT iCount = MinRef(iLength, iMax);
    fn_800098D4(a_wszDst, a_wszSrc, iCount);
    a_wszDst[iCount] = 0;
    return a_wszDst;
}

TINT TStringManager::String16FormatV(TWCHAR *a_wszString, TINT a_iSize, const TWCHAR *a_wszFormat, va_list a_vArgs)
{
    if (*a_wszFormat == '%') {
        TWCHAR wszFormat[0x401];
        TWCHAR wszBuffer[0x401];
        wszFormat[0] = ' ';
        fn_800097DC(wszFormat + 1, a_wszFormat);
        TINT iResult = fn_80008284(wszBuffer, wszFormat, a_vArgs);
        fn_800097DC(a_wszString, wszBuffer + 1);
        return iResult;
    }
    return fn_80008284(a_wszString, a_wszFormat, a_vArgs);
}

TCHAR *TStringManager::StringUnicodeToChar(TCHAR *a_szDst, const TWCHAR *a_wszSrc, TINT a_iLength)
{
    TINT iLength = String16Length(a_wszSrc);
    if (a_iLength > iLength || a_iLength == -1)
        a_iLength = iLength;

    TINT i;
    for (i = 0; i < a_iLength; i++)
        a_szDst[i] = a_wszSrc[i];

    a_szDst[i] = 0;
    return a_szDst;
}

TRandom::TRandom()
{
    THPTimer oTimer;
    SetSeed(oTimer.GetRaw32());
}

TINT TRandom::GetInt(TUINT32 a_iUpper)
{
    return RandRaw() % a_iUpper;
}

#define ind(mm, x) (*(TUINT32 *)((TUINT8 *)(mm) + ((x) & ((RANDSIZ - 1) << 2))))
#define rngstep(mix, a, b, mm, m, m2, r, x)            \
    {                                                  \
        x = *m;                                        \
        a = (a ^ (mix)) + *(m2++);                     \
        *(m++) = y = ind(mm, x) + a + b;               \
        *(r++) = b = ind(mm, y >> RANDSIZL) + x;       \
    }

#define mix(a, b, c, d, e, f, g, h) \
    {                               \
        a ^= b << 11;               \
        d += a;                     \
        b += c;                     \
        b ^= c >> 2;                \
        e += b;                     \
        c += d;                     \
        c ^= d << 8;                \
        f += c;                     \
        d += e;                     \
        d ^= e >> 16;               \
        g += d;                     \
        e += f;                     \
        e ^= f << 10;               \
        h += e;                     \
        f += g;                     \
        f ^= g >> 4;                \
        a += f;                     \
        g += h;                     \
        g ^= h << 8;                \
        b += g;                     \
        h += a;                     \
        h ^= a >> 9;                \
        c += h;                     \
        a += b;                     \
    }

#define shuffle(a, b, mm, m, m2, r, x)          \
    {                                           \
        rngstep(a << 13, a, b, mm, m, m2, r, x); \
        rngstep(a >> 6, a, b, mm, m, m2, r, x);  \
        rngstep(a << 2, a, b, mm, m, m2, r, x);  \
        rngstep(a >> 16, a, b, mm, m, m2, r, x); \
    }

void TRandom::Isaac()
{
    TUINT32 a, b, x, y, *m, *mm, *m2, *r, *mend;
    mm = m_pRandmem;
    r = m_pRandrsl;
    a = m_uiRandA;
    b = m_uiRandB + (++m_uiRandC);

    m = mm;
    mend = m2 = m + (RANDSIZ / 2);
    while (m < mend) {
        shuffle(a, b, mm, m, m2, r, x);
    }

    m2 = mm;
    while (m2 < mend) {
        shuffle(a, b, mm, m, m2, r, x);
    }

    m_uiRandB = b;
    m_uiRandA = a;
}

void TRandom::RandInit()
{
    TUINT32 a, b, c, d, e, f, g, h;
    TINT i;
    TUINT32 *m = m_pRandmem;

    m_uiRandA = m_uiRandB = m_uiRandC = 0;

    a = b = c = d = e = f = g = h = 0x9e3779b9 + m_uiSeed;

    for (i = 0; i < RANDSIZL; i++) {
        mix(a, b, c, d, e, f, g, h);
    }

    for (i = 0; i < RANDSIZ; i += 8) {
        mix(a, b, c, d, e, f, g, h);
        m[i] = a;
        m[i + 1] = b;
        m[i + 2] = c;
        m[i + 3] = d;
        m[i + 4] = e;
        m[i + 5] = f;
        m[i + 6] = g;
        m[i + 7] = h;
    }

    Isaac();
    m_uiRndCnt = RANDSIZ;
}

TScheduler::TScheduler()
{
    m_DeltaTime = 0.0f;
    m_TotalTime = 0.0f;
    m_MaxDeltaTime = 0.25f;
    m_Unk1 = 0.0f;
    m_uiNumFrames = 0;
    m_Unk2 = TFALSE;
    m_UseDebugDeltaTime = TFALSE;
    m_DebugDeltaTime = 0.01f;
    m_UseDebugDeltaTimeMult = TFALSE;
    m_DebugDeltaTimeMult = 1.0f;
}

TScheduler::~TScheduler()
{
    DestroyAllTasks();
}

void TScheduler::DestroyAllTasks()
{
    if (m_TaskTree.ChildOfRoot() != TNULL) {
        DestroyTaskRecurse(m_TaskTree.ChildOfRoot());
        DestroyDyingTasks(m_TaskTree.ChildOfRoot());
    }
}

void TScheduler::Update()
{
    if (!lbl_80135684)
        lbl_80135684 = TTRUE;

    TFLOAT fDeltaTime = g_pKernel->GetSystemTimer()->m_fDelta;
    m_TotalTime += fDeltaTime;
    m_uiNumFrames += 1;
    m_DeltaTime = fDeltaTime;

    if (!(fDeltaTime >= 0.0f))
        m_DeltaTime = 0.0f;
    else if (!(fDeltaTime <= m_MaxDeltaTime))
        m_DeltaTime = m_MaxDeltaTime;

    if (m_UseDebugDeltaTime)
        m_DeltaTime = m_DebugDeltaTime;
    if (m_UseDebugDeltaTimeMult)
        m_DeltaTime *= m_DebugDeltaTimeMult;

    DestroyDyingTasks(m_TaskTree.ChildOfRoot());
    UpdateActiveTasks(m_TaskTree.ChildOfRoot());
}

void TScheduler::UpdateActiveTasks(TTask *a_pTask)
{
    TTask *pTask = a_pTask;
    while (pTask != TNULL) {
        TTask *pNext = pTask->Next();
        if (pNext == a_pTask)
            pNext = TNULL;
        TBOOL bRecurse;
        if (pTask->IsCreated() == TTRUE && pTask->IsActive() == TTRUE)
            bRecurse = pTask->OnUpdate(m_DeltaTime);
        else
            bRecurse = TTRUE;
        if (pTask->Child() != TNULL && bRecurse == TTRUE)
            UpdateActiveTasks(pTask->Child());
        pTask = pNext;
    }
}

void TScheduler::SetDebugSlowTime(TBOOL a_bSlowTime)
{
    m_MaxDeltaTime = a_bSlowTime ? 0.005f : 0.25f;
}

void TScheduler::SetDebugDeltaTimeMult(TBOOL a_bUse, TFLOAT a_fMult)
{
    m_UseDebugDeltaTimeMult = a_bUse;
    m_DebugDeltaTimeMult = a_fMult;
    TMath::Clip(m_DebugDeltaTimeMult, 0.0f, 100.0f);
}

TBOOL TScheduler::IsDebugSlowTime() const
{
    return m_MaxDeltaTime == 0.005f;
}

void TScheduler::DeleteTask(TTask *a_pTask)
{
    a_pTask->OnPreDestroy();
    DeleteTaskRecurse(a_pTask->Child());
    DeleteTaskAtomic(a_pTask);
}

void TScheduler::DeleteTaskRecurse(TTask *a_pTask)
{
    if (a_pTask != TNULL) {
        TTask *pTask = a_pTask->Prev();
        while (pTask != TNULL) {
            TTask *pNext = pTask->Prev();
            if (pNext == pTask)
                pNext = TNULL;
            DeleteTaskAtomic(pTask);
            pTask = pNext;
        }
    }
}

void TTask::Activate(TBOOL a_bActivate)
{
    TUINT32 uiOldState = m_State;
    m_State &= ~State_Active;
    TUINT32 uiState = m_State;
    if (a_bActivate == TTRUE)
        uiState |= State_Active;
    m_State = uiState;
    if (uiOldState != uiState) {
        if (a_bActivate == TTRUE)
            OnActivate();
        else
            OnDeactivate();
    }
}

TBOOL TTask::Create()
{
    if (!IsCreated()) {
        if (!OnCreate()) {
            OnDestroy();
            m_Tree->Remove(this, TFALSE);
            delete this;
            return TFALSE;
        }
        m_State |= State_Created;
        Activate(TTRUE);
    }
    return TTRUE;
}

TBOOL TTask::CreateFailed()
{
    if (!IsCreated()) {
        m_Tree->Remove(this, TFALSE);
        delete this;
    }
    return TFALSE;
}

TBOOL TTask::Reset()
{
    TTask *pNode = Child();
    TTask *pFirst = pNode;
    TBOOL bResult = TTRUE;
    while (pNode != TNULL) {
        bResult = (bResult != TFALSE) & (pNode->Reset() != TFALSE);
        pNode = pNode->Next();
        if (pNode == pFirst)
            break;
    }
    return bResult;
}

void TScheduler::DestroyTaskRecurse(TTask *a_pTask)
{
    for (TNodeTree<TTask>::Iterator it(a_pTask); it.Get() != TNULL; it.Next()) {
        it.Get()->m_State |= TTask::State_Dying;
        if (it.Get()->Child() != TNULL)
            DestroyTaskRecurse(it.Get()->Child());
    }
}

void TScheduler::DestroyDyingTasks(TTask *a_pTask)
{
    if (a_pTask != TNULL) {
        TTask *pTask = a_pTask->Prev();
        while (pTask != TNULL) {
            TTask *pNext = pTask->Prev();
            if (pTask == a_pTask)
                pNext = TNULL;
            if (pTask->m_State & TTask::State_Dying) {
                DeleteTask(pTask);
            } else if (pTask->Child() != TNULL) {
                DestroyDyingTasks(pTask->Child());
            }
            pTask = pNext;
        }
    }
}

// TTRUE when the task's parent is a task (not the tree's root).
static inline TBOOL HasParentTask(TScheduler *a_pScheduler, TTask *a_pParent)
{
    return a_pParent != TNULL && a_pParent != a_pScheduler->m_TaskTree.GetRoot();
}

void TScheduler::DeleteTaskAtomic(TTask *a_pTask)
{
    if (a_pTask != TNULL) {
        TBOOL bCanDelete = TTRUE;
        TNodeTree<TTask>::TNode *pNode = a_pTask;
        TTask *pParent = ((a_pTask->m_Tree ? a_pTask->m_Tree->GetRoot() : TNULL) == pNode->Parent())
                             ? TNULL
                             : pNode->Parent();

        if (HasParentTask(this, pParent) == TTRUE && pParent->IsDying() == TFALSE)
            bCanDelete = pParent->OnChildDying(a_pTask);

        if (bCanDelete == TTRUE) {
            if (a_pTask->Child() != TNULL)
                DeleteTaskRecurse(a_pTask->Child());

            TClass *pClass = a_pTask->GetClass();
            a_pTask->OnDestroy();
            m_TaskTree.Remove(a_pTask, TFALSE);
            delete a_pTask;

            if (HasParentTask(this, pParent) == TTRUE)
                pParent->OnChildDied(pClass, a_pTask);
        }
    }
}

TINT TStringManager::String8Format(TCHAR *a_szString, const TCHAR *a_szFormat, ...)
{
    va_list vArgs;
    va_start(vArgs, a_szFormat);
    TINT iResult = fn_80008228(a_szString, a_szFormat, vArgs);
    va_end(vArgs);
    return iResult;
}

TINT TStringManager::String8Format(TCHAR *a_szString, TINT a_iSize, const TCHAR *a_szFormat, ...)
{
    va_list vArgs;
    va_start(vArgs, a_szFormat);
    TINT iResult = fn_80008228(a_szString, a_szFormat, vArgs);
    a_szString[a_iSize - 1] = '\0';
    va_end(vArgs);
    return iResult;
}

TINT TStringManager::String16Format(TWCHAR *a_wszString, TINT a_iSize, const TWCHAR *a_wszFormat, ...)
{
    va_list vArgs;
    va_start(vArgs, a_wszFormat);
    TINT iResult = String16FormatV(a_wszString, a_iSize, a_wszFormat, vArgs);
    va_end(vArgs);
    return iResult;
}

TWCHAR *TStringManager::StringCharToUnicode(TWCHAR *a_wszDst, const TCHAR *a_szSrc, TINT a_iLength)
{
    TINT iLength = String8Length(a_szSrc);
    if (a_iLength > iLength || a_iLength == -1)
        a_iLength = iLength;

    TINT i;
    for (i = 0; i < a_iLength; i++)
        a_wszDst[i] = (TUINT8)a_szSrc[i];

    a_wszDst[i] = 0;
    return a_wszDst;
}

template void TNodeTree<TTask>::DeleteRecurse(TTask *node);
