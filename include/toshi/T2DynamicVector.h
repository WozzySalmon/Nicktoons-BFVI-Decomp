#ifndef TOSHI_T2DYNAMICVECTOR_H
#define TOSHI_T2DYNAMICVECTOR_H

#include "toshi/T2Allocator.h"
#include "toshi/TUtil.h"

class TClass;
class TString8;

// Toshi's growable array. Unlike OpenBarnyard, the template has a virtual
// destructor: its vtable pointer is at 0x14, after the base class's data, so
// the object is 0x18 bytes.
class T2GenericDynamicVector {
public:
    T2GenericDynamicVector(T2Allocator *a_pAllocator, TINT a_iInitialSize, TINT a_iGrowSize, TINT a_iElementSize);
    T2GenericDynamicVector(void *a_poElements, TINT a_iInitialSize, TINT a_iNumElements);

    void Grow(TINT a_iNumElements, TINT a_iElementSize);
    void Reallocate(TINT a_iNewSize, TINT a_iElementSize);
    void Copy(const T2GenericDynamicVector &a_rOther, TINT a_iElementSize);
    void InsertGap(TINT a_iIndex, TINT a_iCount, TINT a_iElementSize);

protected:
    T2GenericDynamicVector() {}

public:
    T2Allocator *m_pAllocator; // 0x0
    TINT m_iGrowSize;          // 0x4
    TINT m_iNumElements;       // 0x8
    TINT m_iAllocSize;         // 0xC
    void *m_poElements;        // 0x10
};

template <class T>
class T2DynamicVector : public T2GenericDynamicVector {
public:
    class Iterator {
    public:
        Iterator() : m_iIndex(0), m_pVector(TNULL) {}
        Iterator(const Iterator &a_rOther)
            : m_iIndex(a_rOther.m_iIndex), m_pVector(a_rOther.m_pVector)
        {
        }
        Iterator(T2DynamicVector *a_pVector, TINT a_iIndex);
        // APropBreakable's vector instances use the argument order of the
        // original's Iterator constructor.
        Iterator(TINT a_iIndex, T2DynamicVector *a_pVector)
            : m_iIndex(a_iIndex), m_pVector(a_pVector)
        {
        }

        T &Value() { return (*m_pVector)[m_iIndex]; }
        T *Get() { return &(*m_pVector)[m_iIndex]; }
        TINT Index() const { return m_iIndex; }
        TBOOL operator==(const Iterator &a_rOther) const
        {
            return m_iIndex == a_rOther.m_iIndex && m_pVector == a_rOther.m_pVector;
        }
        TBOOL operator!=(const Iterator &a_rOther) const
        {
            return m_iIndex != a_rOther.m_iIndex || m_pVector != a_rOther.m_pVector;
        }
        Iterator &operator++()
        {
            m_iIndex++;
            return *this;
        }
        Iterator &operator--()
        {
            m_iIndex--;
            return *this;
        }

        TINT m_iIndex;              // 0x0
        T2DynamicVector *m_pVector; // 0x4
    };

    T2DynamicVector(T2Allocator *a_pAllocator, TINT a_iInitialSize, TINT a_iGrowSize)
        : T2GenericDynamicVector(a_pAllocator, a_iInitialSize, a_iGrowSize, sizeof(T))
    {
    }
    // On a buffer of the owner's (it is never freed).
    T2DynamicVector(T *a_pElements, TINT a_iInitialSize, TINT a_iNumElements)
        : T2GenericDynamicVector(a_pElements, a_iInitialSize, a_iNumElements)
    {
    }

    virtual ~T2DynamicVector()
    {
        Clear();
        if (m_pAllocator != TNULL)
            Reallocate(0, sizeof(T));
        else
            m_poElements = TNULL;
    }

    void Clear();
    T *PushBack();
    void PushBack(const T &a_rItem);
    // Builds the copy in place (placement new).
    void Append(const T &a_rItem);
    TINT Size() const;
    TINT Capacity() const;
    TBOOL IsEmpty() const;
    // Room for at least a_iSize elements (AAINode).
    void Reserve(TINT a_iSize);
    T &Back();
    void PopBack();
    Iterator Begin();
    Iterator End();
    Iterator Insert(const Iterator &a_rIt, const T &a_rItem);
    Iterator InsertAfter(const Iterator &a_rIt, const T &a_rItem);
    Iterator Find(const T &a_rValue);
    // Takes the iterator by value: callers copy it to their stack first.
    Iterator Erase(Iterator a_It);

    // The two element accesses: the original's code adds the element
    // pointer and the offset in the order of each.
    // OpenBarnyard's Data(): the element pointer.
    T *Data() { return (T *)m_poElements; }
    T &operator[](TINT a_iIndex) { return ((T *)m_poElements)[a_iIndex]; }
    T &At(TINT a_iIndex) { return *(T *)(a_iIndex * sizeof(T) + (TUINT)m_poElements); }
};

template <class T>
T2DynamicVector<T>::Iterator::Iterator(T2DynamicVector *a_pVector, TINT a_iIndex)
    : m_iIndex(a_iIndex), m_pVector(a_pVector)
{
}

template <class T>
typename T2DynamicVector<T>::Iterator T2DynamicVector<T>::Insert(const Iterator &a_rIt, const T &a_rItem)
{
    InsertGap(a_rIt.m_iIndex, 1, sizeof(T));
    T *pElement = (T *)(a_rIt.m_iIndex * sizeof(T) + (TUINT)m_poElements);
    if (pElement != TNULL)
        *pElement = a_rItem;
    return a_rIt;
}

template <class T>
typename T2DynamicVector<T>::Iterator T2DynamicVector<T>::InsertAfter(const Iterator &a_rIt, const T &a_rItem)
{
    InsertGap(a_rIt.m_iIndex + 1, 1, sizeof(T));
    new ((T *)(a_rIt.m_iIndex * sizeof(T) + (TUINT)m_poElements) + 1) T(a_rItem);
    return a_rIt;
}

template <class T>
void T2DynamicVector<T>::Reserve(TINT a_iSize)
{
    if (a_iSize > m_iAllocSize)
        Reallocate(a_iSize, sizeof(T));
}

// Defined outside the class, so -frepo emits the chosen instances before the
// unit's static initialiser and inline virtual functions, as in the original.
// Defined inside the class, they came after them.
template <class T>
void T2DynamicVector<T>::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        ((T *)m_poElements + i)->~T();
    m_iNumElements = 0;
}

template <class T>
T *T2DynamicVector<T>::PushBack()
{
    Grow(1, sizeof(T));
    new (&((T *)m_poElements)[m_iNumElements]) T();
    T *pElement = &((T *)m_poElements)[m_iNumElements];
    m_iNumElements++;
    return pElement;
}

// OpenBarnyard's PushBack(const T&): copy-constructs the new last element
// (the TRef<AModelInstance> copy in game/Unk7F055728.cpp compares the
// pointer; the animated-value vector in game/AWalkerShield.cpp copies a
// word pair).
template <class T>
void T2DynamicVector<T>::PushBack(const T &a_rItem)
{
    Grow(1, sizeof(T));
    new ((T *)(m_iNumElements * sizeof(T) + (TUINT)m_poElements)) T(a_rItem);
    m_iNumElements++;
}

template <class T>
void T2DynamicVector<T>::Append(const T &a_rItem)
{
    Grow(1, sizeof(T));
    new ((T *)(m_iNumElements * sizeof(T) + (TUINT)m_poElements)) T(a_rItem);
    m_iNumElements++;
}

template <class T>
TINT T2DynamicVector<T>::Size() const
{
    return m_iNumElements;
}

template <class T>
TINT T2DynamicVector<T>::Capacity() const
{
    return m_iAllocSize;
}

template <class T>
TBOOL T2DynamicVector<T>::IsEmpty() const
{
    return m_iNumElements == 0;
}

template <class T>
T &T2DynamicVector<T>::Back()
{
    return *((T *)m_poElements + (m_iNumElements - 1));
}

// Destroys the removed element (TRef<AModelInstance> releases it).
template <class T>
void T2DynamicVector<T>::PopBack()
{
    m_iNumElements--;
    ((T *)m_poElements + m_iNumElements)->~T();
}

template <class T>
typename T2DynamicVector<T>::Iterator T2DynamicVector<T>::Begin()
{
    return Iterator(0, this);
}

template <class T>
typename T2DynamicVector<T>::Iterator T2DynamicVector<T>::End()
{
    return Iterator(m_iNumElements, this);
}

template <class T>
typename T2DynamicVector<T>::Iterator T2DynamicVector<T>::Find(const T &a_rValue)
{
    Iterator it;
    for (it = Begin(); it != End(); ++it) {
        if (it.Value() == a_rValue)
            return it;
    }
    return End();
}

template <class T>
typename T2DynamicVector<T>::Iterator T2DynamicVector<T>::Erase(Iterator a_It)
{
    TINT iIndex = a_It.m_iIndex;
    if (m_iNumElements > 1) {
        T *pElement = &(*this)[iIndex];
        TUtil::MemMove(pElement, pElement + 1, (m_iNumElements - iIndex - 1) * sizeof(T));
    }
    m_iNumElements--;
    return Iterator(iIndex, this);
}

#endif
