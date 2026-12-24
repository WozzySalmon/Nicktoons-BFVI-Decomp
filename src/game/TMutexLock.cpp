// Unit 0x7F1705D4-0x7F170644: TMutexLock, as in Nicktoons Unite!.

#include <new>
#include "toshi/TMutex.h"

void TMutexLock::Create(TMutex *a_pMutex)
{
    m_pMutex = a_pMutex;
    m_pMutex->Lock();
}

void TMutexLock::Destroy()
{
    if (m_pMutex) {
        m_pMutex->Unlock();
        m_pMutex = TNULL;
    }
}
