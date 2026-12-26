// Unit 0x7F1788C8-0x7F178C04: the semaphore, the mutex and the queue that uses
// them (OpenBarnyard's TSemaphore, TMutex and TGenericFifo). That they are one
// file is a guess: the constants show one file between TString8 and TThread.
#include <new>
#include "toshi/TFifo.h"
#include <string.h>

// The Nintendo SDK functions (main.dol) keep their address names.
extern "C" {
void OSInitSemaphore(TSemaphore *a_pSemaphore, TINT a_iCount);
TINT OSWaitSemaphore(TSemaphore *a_pSemaphore);
TINT OSTryWaitSemaphore(TSemaphore *a_pSemaphore);
TINT OSSignalSemaphore(TSemaphore *a_pSemaphore);
void OSInitMutex(TMutex *a_pMutex);
void OSLockMutex(TMutex *a_pMutex);
TBOOL OSTryLockMutex(TMutex *a_pMutex);
void OSUnlockMutex(TMutex *a_pMutex);
}

TBOOL TSemaphore::Create(TINT a_iInitCount, TINT a_iMaxCount)
{
    OSInitSemaphore(this, a_iInitCount);
    return TTRUE;
}

TBOOL TSemaphore::Destroy()
{
    return TTRUE;
}

TBOOL TSemaphore::Signal()
{
    OSSignalSemaphore(this);
    return TTRUE;
}

TBOOL TSemaphore::Wait()
{
    OSWaitSemaphore(this);
    return TTRUE;
}

TBOOL TSemaphore::Poll()
{
    return OSTryWaitSemaphore(this) >= 0;
}

TBOOL TMutex::Create()
{
    OSInitMutex(this);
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
        bLocked = OSTryLockMutex(this);
    } else {
        OSLockMutex(this);
        bLocked = TTRUE;
    }
    return bLocked != TFALSE;
}

TBOOL TMutex::Unlock()
{
    OSUnlockMutex(this);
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
