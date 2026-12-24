// Toshi's threads and the list of them (OpenBarnyard's TThread and
// TThreadManager).
#include <new>
#include "toshi/TMemory.h"
#include "toshi/TThread.h"
#include "game/TResetThread.h"

// The Nintendo SDK functions (main.dol) keep their address names.
struct OSAlarm;
extern "C" {
TBOOL fn_8001A210(OSThread *a_pThread, void *(*a_fnEntry)(void *), void *a_pParam, void *a_pStack, TUINT a_uiStackSize,
                  TINT a_iPriority, TUINT16 a_uiAttributes); // OSCreateThread
TINT fn_8001AC80(OSThread *a_pThread, TINT a_iPriority);     // OSSetThreadPriority
TINT fn_8001A4DC(OSThread *a_pThread);                       // OSCancelThread
OSThread *fn_80019C3C();                                     // OSGetCurrentThread
TINT fn_8001A698(OSThread *a_pThread);                       // OSResumeThread
TINT fn_8001A920(OSThread *a_pThread);                       // OSSuspendThread
void fn_80012E24(OSAlarm *a_pAlarm);                         // OSCreateAlarm
void fn_80013084(OSAlarm *a_pAlarm, long long a_iTicks, void (*a_fnHandler)(OSAlarm *, void *)); // OSSetAlarm
// The bus clock, which the SDK keeps at 0x800000F8. Declared without a size
// so that it isn't reached through r13.
extern TUINT __OSBusClock[];
}

TBOOL TThread::Create(TUINT a_uiStackSize, TINT a_iPriority, FLAGS a_eFlags)
{
    m_hThreadHnd = (OSThread *)m_oThread;
    void *(*pEntry)(void *) = ThreadEntry;
    m_pStack = TMemory::GetSingleton()->Alloc(a_uiStackSize, 8, TNULL, TNULL, -1);

    if (!fn_8001A210((OSThread *)m_oThread, pEntry, this, (TCHAR *)m_pStack + a_uiStackSize, a_uiStackSize,
                     a_iPriority, 0))
        return TFALSE;

    TThreadManager::ms_pSingleton->InsertThread(this);
    if ((a_eFlags & FLAGS_SUSPENDED) == 0)
        fn_8001A698((OSThread *)m_oThread);
    return TTRUE;
}

TBOOL TThread::Destroy()
{
    TThreadManager::ms_pSingleton->RemoveThread(this);
    m_hThreadHnd = TNULL;
    fn_8001A4DC((OSThread *)m_oThread);
    return TTRUE;
}

void *TThread::ThreadEntry(void *a_pThread)
{
    TThread *pThread = (TThread *)a_pThread;
    pThread->Main();
    Exit(pThread);
    return TNULL;
}

void TThread::ExitCurrent()
{
    Exit(TThreadManager::ms_pSingleton->FindThread(fn_80019C3C()));
}

void TThread::Exit(TThread *a_pThread)
{
    TThreadManager::ms_pSingleton->RemoveThread(a_pThread);
    a_pThread->m_hThreadHnd = TNULL;
    fn_8001A4DC((OSThread *)a_pThread->m_oThread);
}

// An OSAlarm (0x28 bytes) and the thread it wakes up.
struct TThreadSleepAlarm {
    TUINT m_oAlarm[0x28 / 4];
    OSThread *m_pThread;
};

void TThreadSleepAlarmHandler(OSAlarm *a_pAlarm, void *a_pContext);

void TThread::Sleep(TUINT a_uiMilliseconds)
{
    TThreadSleepAlarm oAlarm;
    fn_80012E24((OSAlarm *)&oAlarm);
    oAlarm.m_pThread = fn_80019C3C();
    fn_80013084((OSAlarm *)&oAlarm, a_uiMilliseconds * ((__OSBusClock[0] / 4) / 1000), TThreadSleepAlarmHandler);
    fn_8001A920(oAlarm.m_pThread);
}

void TThreadSleepAlarmHandler(OSAlarm *a_pAlarm, void *a_pContext)
{
    fn_8001A698(((TThreadSleepAlarm *)a_pAlarm)->m_pThread);
}

TBOOL TThread::SetPriority(TINT a_iPriority)
{
    return SetPriority(m_oThread, a_iPriority);
}

TBOOL TThread::SetPriority(void *a_hThreadHnd, TINT a_iPriority)
{
    if (fn_8001AC80((OSThread *)a_hThreadHnd, a_iPriority) == 0)
        return TFALSE;
    return TTRUE;
}

void TThreadManager::Create()
{
    ms_pSingleton = this;
    m_oMutex.Create();
}

void TThreadManager::Delete()
{
    m_oMutex.Destroy();
    ms_pSingleton = TNULL;
}

void TThreadManager::InsertThread(TThread *a_pThread)
{
    m_oMutex.Lock();
    m_Threads.InsertHead(a_pThread);
    m_oMutex.Unlock();
}

void TThreadManager::RemoveThread(TThread *a_pThread)
{
    m_oMutex.Lock();
    a_pThread->Remove();
    m_oMutex.Unlock();
}

TThread *TThreadManager::FindThread(OSThread *a_hThreadHnd)
{
    m_oMutex.Lock();
    TThread *pResult = TNULL;

    for (TThread *pThread = m_Threads.Begin(); pThread != m_Threads.End(); pThread = (TThread *)pThread->Next()) {
        if (pThread->m_hThreadHnd == a_hThreadHnd) {
            pResult = pThread;
            break;
        }
    }

    m_oMutex.Unlock();
    return pResult;
}

// Stands in for a function the linker removed. Only TThread's vtable is left of
// it, which the compiler writes where a thread is copied (or made and used
// before the class derived from it sets its own). The real one is unknown.
static TSTRIPPED TThread *TThread_Stripped(void *a_pPtr, const TResetThread &a_rcThread) { return new (a_pPtr) TResetThread(a_rcThread); }

TThreadManager *TThreadManager::ms_pSingleton;
TThreadManager g_oThreadManager __asm__("lbl_800D00C0");
