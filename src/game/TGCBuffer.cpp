// Unit 0x7F184240-0x7F18499C: GX data buffers (TGCBuffer), ported from Nicktoons Unite.

#include <new>
#include "toshi/TGCBuffer.h"
#include "toshi/TMemory.h"
#include "toshi/TDList.h"

TGenericDList g_oGCBuffers;

extern "C" void fn_80013F34(void *a_pAddr, TUINT a_uiSize); // DCFlushRange

TGCBuffer::TGCBuffer() {}

TGCBuffer::~TGCBuffer() { Remove(); }

void TGCBuffer::Unk28() {}

// Puts the buffer on the list of those to delete.
void TGCBuffer::Release()
{
    m_pNext = g_oGCBuffers.End();
    m_pPrev = g_oGCBuffers.Tail();
    m_pNext->m_pPrev = this;
    m_pPrev->m_pNext = this;
}

// Deletes the buffers on the list.
void TGCBuffer::DestroyBuffers()
{
    TGenericDList::TNode *pNode = g_oGCBuffers.Begin();
    while (pNode != g_oGCBuffers.End()) {
        TGenericDList::TNode *pNext = pNode->Next();
        delete static_cast<TGCBuffer *>(pNode);
        pNode = pNext;
    }
}

void TGCBuffer::Clear()
{
    TUINT8 *p = (TUINT8 *)GetData();
    TUINT8 *pEnd = p + m_uiSize;
    while (p != pEnd) {
        *(long long *)p = 0;
        p += 8;
    }
}

TGCSingleBuffer::TGCSingleBuffer(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag)
{
    TUINT uiSize = (a_uiSize + 0x1F) & ~0x1F;
    m_pData = (TUINT8 *)TMemalign((a_uiAlignment + 0x1F) & ~0x1F, uiSize, TNULL);
    m_uiUnused0C = 0;
    m_uiSize = uiSize;
    m_uiFlags = a_bFlag;
}

TGCSingleBuffer::~TGCSingleBuffer() { TFree(m_pData); }

void *TGCSingleBuffer::Lock()
{
    if (m_uiFlags & 1)
        Clear();
    m_uiFlags = (m_uiFlags | 0x20000) & ~0x10000;
    return m_pData;
}

void TGCSingleBuffer::Unlock()
{
    m_uiFlags = (m_uiFlags & ~0x20000) | 0x10000;
    fn_80013F34(m_pData, m_uiSize);
}

void *TGCSingleBuffer::GetData() { return m_pData; }

TGCDoubleBuffer::TGCDoubleBuffer(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag)
{
    TUINT uiSize = (a_uiSize + 0x1F) & ~0x1F;
    TUINT uiAlignment = a_uiAlignment;
    TUINT uiStride = (uiSize + uiAlignment - 1) & -uiAlignment;

    m_uiNumBuffers = 2;
    m_uiCurrent = 0;
    TUINT8 *pData = (TUINT8 *)TMemalign((uiAlignment + 0x1F) & ~0x1F, ((uiStride << 1) + 0x1F) & ~0x1F, TNULL);
    m_uiUnused0C = 0;
    m_uiSize = uiSize;
    m_uiFlags = a_bFlag;
    m_pData = pData;
    TUINT8 *p = pData;
    for (TINT i = 0; i < m_uiNumBuffers; i++) {
        m_aBuffers[i].m_pData = p;
        m_aBuffers[i].m_uiPad = 0;
        p += uiStride;
    }
}

TGCDoubleBuffer::~TGCDoubleBuffer() { TFree(m_pData); }

void *TGCDoubleBuffer::Lock()
{
    m_uiCurrent++;
    if ((TINT)m_uiCurrent >= (TINT)m_uiNumBuffers)
        m_uiCurrent = 0;
    if (m_uiFlags & 1)
        Clear();
    m_uiFlags = (m_uiFlags | 0x20000) & ~0x10000;
    return m_aBuffers[m_uiCurrent].m_pData;
}

void TGCDoubleBuffer::Unlock()
{
    m_uiFlags = (m_uiFlags & ~0x20000) | 0x10000;
    fn_80013F34(m_pData, m_uiSize);
}

void *TGCDoubleBuffer::GetData() { return m_aBuffers[m_uiCurrent].m_pData; }

void TGCDoubleBuffer::Unk28()
{
    TGCBuffer::Unk28();
    m_aBuffers[m_uiCurrent].m_uiPad = m_uiUnused0C;
}

TGCImmediateBuffer::TGCImmediateBuffer(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag)
{
    TUINT uiSize = (a_uiSize + 0x1F) & ~0x1F;
    m_uiFlags = a_bFlag;
    m_uiAlignment = a_uiAlignment;
    m_pData = TNULL;
    m_uiUnused0C = 0;
    m_uiUnused20 = 0;
    m_uiSize = uiSize;
    m_pData = (TUINT8 *)TMemalign((a_uiAlignment + 0x1F) & ~0x1F, uiSize, TNULL);
}

TGCImmediateBuffer::~TGCImmediateBuffer() { TFree(m_pData); }

void *TGCImmediateBuffer::Lock()
{
    if (m_uiFlags & 1)
        Clear();
    m_uiFlags = (m_uiFlags | 0x20000) & ~0x10000;
    return m_pData;
}

void TGCImmediateBuffer::Unlock()
{
    m_uiFlags = (m_uiFlags & ~0x20000) | 0x10000;
    fn_80013F34(m_pData, m_uiSize);
}

void *TGCImmediateBuffer::GetData() { return m_pData; }

void TGCImmediateBuffer::Release()
{
    if (this)
        delete this;
}

void TGCImmediateBuffer::Unk28() { TGCBuffer::Unk28(); }
