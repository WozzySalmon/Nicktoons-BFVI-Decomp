#ifndef TOSHI_TMEMORY_H
#define TOSHI_TMEMORY_H

#include "toshi/Defines.h"

class TMemory {
public:
    struct MemBlock;
};

// Toshi's allocation functions. Every `new` and `delete` in the game inlines a
// call to TMalloc or TFree.
void *TMalloc(TUINT a_uiSize, TMemory::MemBlock *a_pMemBlock = TNULL, const TCHAR *a_szFileName = TNULL,
              TINT a_iLineNum = -1);
void TFree(void *a_pMem);

inline void *operator new(TUINT a_uiSize)
{
    return TMalloc(a_uiSize, TNULL, TNULL, -1);
}

inline void operator delete(void *a_pMem)
{
    TFree(a_pMem);
}

inline void *operator new(TUINT a_uiSize, TMemory::MemBlock *a_pBlock)
{
    return TMalloc(a_uiSize, a_pBlock, TNULL, -1);
}

inline void *operator new[](TUINT a_uiSize)
{
    return TMalloc(a_uiSize, TNULL, TNULL, -1);
}

inline void *operator new[](TUINT a_uiSize, TMemory::MemBlock *a_pBlock)
{
    return TMalloc(a_uiSize, a_pBlock, TNULL, -1);
}

inline void operator delete[](void *a_pMem)
{
    TFree(a_pMem);
}

#endif
