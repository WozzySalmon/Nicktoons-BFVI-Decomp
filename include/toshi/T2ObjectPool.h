#ifndef TOSHI_T2OBJECTPOOL_H
#define TOSHI_T2OBJECTPOOL_H

#include "toshi/T2Allocator.h"

// Toshi's object pool allocator (as in OpenBarnyard): a free list of
// fixed-size objects, with the head at 0x4 after the vtable.
class T2GenericObjectPool : public T2Allocator {
public:
    struct UnusedObject {
        UnusedObject *pNextObject; // 0x0
    };

    // Users test this, not the virtual CanAllocate (the sound manager).
    TBOOL HasFreeObjects() const { return m_pHead != TNULL; }
    TUINT GetNumFreeObjects() const;
    virtual TBOOL IsAddressInPool(const void *a_pAddress) const = 0;

protected:
    void Initialise(UnusedObject *a_pObjects, TUINT a_uiMaxNumber, TUINT a_uiObjectSize);
    UnusedObject *GetObject();
    void ReturnObject(UnusedObject *a_pObject);

    UnusedObject *m_pHead; // 0x4
};

// A pool of a_iMaxNumber objects of T, allocated from another allocator.
template <class T>
class T2DynamicObjectPool : public T2GenericObjectPool {
public:
    T2DynamicObjectPool(T2Allocator *a_pAllocator, TINT a_iMaxNumber, TUINT a_uiObjectSize = sizeof(T))
    {
        m_pAllocator = a_pAllocator;
        m_iMaxNumber = a_iMaxNumber;
        m_uiObjectSize = a_uiObjectSize;
        m_pData = m_pAllocator->Malloc(m_iMaxNumber * m_uiObjectSize, 4);
        Initialise((UnusedObject *)m_pData, m_iMaxNumber, m_uiObjectSize);
    }

    virtual ~T2DynamicObjectPool() { m_pAllocator->Free(m_pData); }

    virtual void *Malloc(TUINT a_uiSize) { return GetObject(); }
    virtual void *Malloc(TUINT a_uiSize, TUINT a_uiAlignment) { return TNULL; }
    virtual void Free(void *a_pMem) { ReturnObject((UnusedObject *)a_pMem); }
    virtual TBOOL CanAllocate(TUINT a_uiSize) const;
    virtual void *TryMalloc(TUINT a_uiSize)
    {
        if (HasFreeObjects())
            return GetObject();
        return TNULL;
    }
    virtual void *TryMalloc(TUINT a_uiSize, TUINT a_uiAlignment) { return TNULL; }

    virtual TUINT GetUsedSize() const { return (m_iMaxNumber - GetNumFreeObjects()) * m_uiObjectSize; }
    virtual TUINT GetCapacity() const { return m_iMaxNumber * m_uiObjectSize; }
    virtual TBOOL IsAddressInPool(const void *a_pAddress) const
    {
        return (TUINT)a_pAddress >= (TUINT)m_pData &&
               (TUINT)a_pAddress < (TUINT)m_pData + m_iMaxNumber * m_uiObjectSize;
    }

private:
    T2Allocator *m_pAllocator; // 0x8
    TINT m_iMaxNumber;         // 0xC
    TUINT m_uiObjectSize;      // 0x10
    void *m_pData;             // 0x14
};

template <class T>
TBOOL T2DynamicObjectPool<T>::CanAllocate(TUINT a_uiSize) const
{
    return m_pHead != TNULL;
}

#endif
