// Unit 0x7F1739E0-0x7F173A5C: T2GenericObjectPool's out-of-line functions.

#include <new>
#include "toshi/T2ObjectPool.h"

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
