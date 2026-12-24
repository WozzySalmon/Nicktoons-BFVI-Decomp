// Unit 0x7F1788C8-0x7F178C04: the semaphore, the mutex and the queue that uses
// them (OpenBarnyard's TSemaphore, TMutex and TGenericFifo). That they are one
// file is a guess: the constants show one file between TString8 and TThread.
#include <new>
#include "toshi/TFifo.h"
#include <string.h>

// The Nintendo SDK functions (main.dol) keep their address names.
extern "C" {
void fn_800198D0(TSemaphore *a_pSemaphore, TINT a_iCount); // OSInitSemaphore
TINT fn_80019928(TSemaphore *a_pSemaphore);                // OSWaitSemaphore
TINT fn_80019998(TSemaphore *a_pSemaphore);                // OSTryWaitSemaphore
TINT fn_800199EC(TSemaphore *a_pSemaphore);                // OSSignalSemaphore
void fn_80017F7C(TMutex *a_pMutex);                        // OSInitMutex
void fn_80017FB4(TMutex *a_pMutex);                        // OSLockMutex
TBOOL fn_800181C8(TMutex *a_pMutex);                       // OSTryLockMutex
void fn_80018090(TMutex *a_pMutex);                        // OSUnlockMutex
}

TBOOL TSemaphore::Create(TINT a_iInitCount, TINT a_iMaxCount)
{
    fn_800198D0(this, a_iInitCount);
    return TTRUE;
}

TBOOL TSemaphore::Destroy()
{
    return TTRUE;
}

TBOOL TSemaphore::Signal()
{
    fn_800199EC(this);
    return TTRUE;
}

TBOOL TSemaphore::Wait()
{
    fn_80019928(this);
    return TTRUE;
}

TBOOL TSemaphore::Poll()
{
    return fn_80019998(this) >= 0;
}

TBOOL TMutex::Create()
{
    fn_80017F7C(this);
    return TTRUE;
}

TBOOL TMutex::Destroy()
{
    return TTRUE;
}

TBOOL TMutex::Lock(TUINT a_uiFlags)
{
    TBOOL bLocked;

    if (a_uiFlags & FLAG_NO_WAIT) {
        bLocked = fn_800181C8(this);
    } else {
        fn_80017FB4(this);
        bLocked = TTRUE;
    }
    return bLocked != TFALSE;
}

TBOOL TMutex::Unlock()
{
    fn_80018090(this);
    return TTRUE;
}

TBOOL TGenericFifo::Create(TCHAR *a_pBuffer, TINT a_iMaxItems, TINT a_iItemSize)
{
    m_iItemSize = a_iItemSize;
    m_iMaxItems = a_iMaxItems;
    m_pDataBegin = a_pBuffer;
    m_pDataEnd = a_pBuffer + a_iItemSize * a_iMaxItems;
    m_pDataPopCursor = a_pBuffer;
    m_pDataPushCursor = a_pBuffer;
    m_semNumFreeItems.Create(a_iMaxItems, a_iMaxItems);
    m_semNumUsedItems.Create(0, m_iMaxItems);
    m_oMutex.Create();
    return TTRUE;
}

TBOOL TGenericFifo::Destroy()
{
    m_oMutex.Destroy();
    m_semNumUsedItems.Destroy();
    m_semNumFreeItems.Destroy();
    return TTRUE;
}

TBOOL TGenericFifo::Push(void *a_pItem, Flags a_iFlags)
{
    TBOOL bResult = (a_iFlags & Flags_PollSemaphore) ? m_semNumFreeItems.Poll() : m_semNumFreeItems.Wait();
    if (!bResult)
        return TFALSE;

    m_oMutex.Lock();
    memcpy(m_pDataPushCursor, a_pItem, m_iItemSize);
    m_pDataPushCursor += m_iItemSize;
    if (m_pDataPushCursor == m_pDataEnd)
        m_pDataPushCursor = m_pDataBegin;
    m_oMutex.Unlock();
    m_semNumUsedItems.Signal();
    return TTRUE;
}

TBOOL TGenericFifo::Pop(void *a_pOut, Flags a_iFlags)
{
    TBOOL bResult = (a_iFlags & Flags_PollSemaphore) ? m_semNumUsedItems.Poll() : m_semNumUsedItems.Wait();
    if (!bResult)
        return TFALSE;

    m_oMutex.Lock();
    memcpy(a_pOut, m_pDataPopCursor, m_iItemSize);
    m_pDataPopCursor += m_iItemSize;
    if (m_pDataPopCursor == m_pDataEnd)
        m_pDataPopCursor = m_pDataBegin;
    m_oMutex.Unlock();
    m_semNumFreeItems.Signal();
    return TTRUE;
}
