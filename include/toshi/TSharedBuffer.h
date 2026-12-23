#ifndef TOSHI_TSHAREDBUFFER_H
#define TOSHI_TSHAREDBUFFER_H

#include "toshi/TArray.h"

// Toshi's shared buffer (0x10 bytes), as in OpenBarnyard and OpenToshi: an
// array of T made of nodes of BUFSIZE elements, which every buffer of the same
// type borrows from one list of free nodes. (OpenBarnyard's third template
// parameter, a number that tells types apart, is left out here.)
template <class T, TINT BUFSIZE>
class TSharedBuffer {
public:
    enum {
        MAX_NODES = 10
    };

    class TNode {
    public:
        T &GetElement(TINT a_iIndex) { return m_aElements[a_iIndex]; }

        T m_aElements[BUFSIZE];
    };

    TSharedBuffer() : m_oArray(4, MAX_NODES) {}
    ~TSharedBuffer() { SetSize(0); }

    // Makes a_iNumNodes nodes and puts them in the free list.
    // FRAMEGAP: the original gives each fSize a stack slot of its own after
    // Resize's parameter; here all of a function's share one (see
    // docs/prodg/stack_frames_temps.md, "A float read as an int").
    static void CreateSharedBuffers(TINT a_iNumNodes)
    {
        ms_iNumNodes = a_iNumNodes;
        ms_oFreeList.SetNumElements(a_iNumNodes);
        TINT iSize = BUFSIZE;
        ms_pNodes = new TNode[ms_iNumNodes];
        for (TINT i = 0; i < ms_iNumNodes; i++)
            ms_oFreeList[i] = &ms_pNodes[i];
        // log2 of the size, from the exponent of a float.
        TFLOAT fSize = iSize;
        ms_iMainIndexShift = (*(TINT *)&fSize >> 23) - 0x7F;
        ms_iSubIndexMask = (1 << ms_iMainIndexShift) - 1;
    }

    static void DestroySharedBuffers()
    {
        ms_oFreeList.FreeData();
        delete[] ms_pNodes;
        ms_iNumNodes = 0;
        ms_pNodes = TNULL;
    }

    TINT GetSize() const { return m_oArray.Size() << ms_iMainIndexShift; }

    // Takes nodes from the free list or gives them back; TFALSE when there
    // aren't enough.
    TBOOL SetSize(TINT a_iSize)
    {
        TINT iNumNodes = a_iSize >> ms_iMainIndexShift;
        if ((a_iSize & ms_iSubIndexMask) > 0)
            iNumNodes++;
        if (iNumNodes == m_oArray.Size())
            return TTRUE;
        if (iNumNodes > MAX_NODES)
            return TFALSE;
        if (iNumNodes < m_oArray.Size()) {
            while (iNumNodes < m_oArray.Size()) {
                ms_oFreeList.Push(m_oArray.Last());
                m_oArray.PopBack();
            }
        } else {
            if (ms_oFreeList.Size() <= 0)
                return TFALSE;
            for (TINT i = m_oArray.Size(); i < iNumNodes; i++) {
                if (ms_oFreeList.Size() <= 0)
                    return TFALSE;
                m_oArray.Push(ms_oFreeList.Last());
                ms_oFreeList.PopBack();
            }
        }
        return TTRUE;
    }

    T &At(TINT a_iIndex)
    {
        TINT iMainIndex = a_iIndex >> ms_iMainIndexShift;
        TINT iSubIndex = a_iIndex & ms_iSubIndexMask;
        return m_oArray[iMainIndex]->GetElement(iSubIndex);
    }

    T &operator[](TINT a_iIndex) { return At(a_iIndex); }

    static TNode *ms_pNodes;        // every node
    static TINT ms_iNumNodes;
    static TINT ms_iMainIndexShift; // log2(BUFSIZE)
    static TINT ms_iSubIndexMask;   // BUFSIZE - 1
    static TArray<TNode *> ms_oFreeList;

    TArray<TNode *> m_oArray; // 0x0
};

template <class T, TINT BUFSIZE>
typename TSharedBuffer<T, BUFSIZE>::TNode *TSharedBuffer<T, BUFSIZE>::ms_pNodes = TNULL;

template <class T, TINT BUFSIZE>
TINT TSharedBuffer<T, BUFSIZE>::ms_iNumNodes = 0;

template <class T, TINT BUFSIZE>
TINT TSharedBuffer<T, BUFSIZE>::ms_iMainIndexShift = 0;

template <class T, TINT BUFSIZE>
TINT TSharedBuffer<T, BUFSIZE>::ms_iSubIndexMask = 0;

template <class T, TINT BUFSIZE>
TArray<typename TSharedBuffer<T, BUFSIZE>::TNode *> TSharedBuffer<T, BUFSIZE>::ms_oFreeList(10, 0);

#endif
