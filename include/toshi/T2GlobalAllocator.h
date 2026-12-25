#ifndef TOSHI_T2GLOBALALLOCATOR_H
#define TOSHI_T2GLOBALALLOCATOR_H

#pragma interface

#include "toshi/T2Allocator.h"
#include "toshi/TMemory.h"

class T2GlobalAllocator : public T2Allocator {
public:
    virtual void *Malloc(TUINT a_uiSize) { return TMalloc(a_uiSize); }
    virtual void *Malloc(TUINT a_uiSize, TUINT a_uiAlignment) { return TMemalign(a_uiAlignment, a_uiSize); }
    virtual void Free(void *a_pMem) { TFree(a_pMem); }
    virtual TUINT GetUsedSize() const { return 0; }
    virtual TUINT GetCapacity() const { return 0; }
    virtual TBOOL CanAllocate(TUINT a_uiSize) const { return TTRUE; }
    virtual void *TryMalloc(TUINT a_uiSize) { return TMalloc(a_uiSize); }
    virtual void *TryMalloc(TUINT a_uiSize, TUINT a_uiAlignment) { return TMemalign(a_uiAlignment, a_uiSize); }
};

class T2MemoryAllocator : public T2Allocator {
public:
    T2MemoryAllocator() TSTRIPPED;

    virtual void *Malloc(TUINT a_uiSize) { return TMalloc(a_uiSize, m_pMemBlock); }
    virtual void *Malloc(TUINT a_uiSize, TUINT a_uiAlignment) { return TMemalign(a_uiAlignment, a_uiSize, m_pMemBlock); }
    virtual void *Realloc(void *a_pMem, TUINT a_uiSize) { return TRealloc(a_pMem, a_uiSize, m_pMemBlock); }
    virtual void Free(void *a_pMem) { TFree(a_pMem); }
    virtual TUINT GetUsedSize() const { return 0; }
    virtual TUINT GetCapacity() const { return 0; }
    virtual TBOOL CanAllocate(TUINT a_uiSize) const { return TTRUE; }
    virtual void *TryMalloc(TUINT a_uiSize) { return TMalloc(a_uiSize, m_pMemBlock); }
    virtual void *TryMalloc(TUINT a_uiSize, TUINT a_uiAlignment) { return TMemalign(a_uiAlignment, a_uiSize, m_pMemBlock); }

    TMemory::MemBlock *m_pMemBlock; // 0x4
};

inline T2MemoryAllocator::T2MemoryAllocator() : m_pMemBlock(TNULL)
{
}

extern T2GlobalAllocator g_oGlobalAllocator;

#endif
