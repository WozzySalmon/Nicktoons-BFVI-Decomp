// Unit 0x7F014BB4: Audio manager and its free wrapper helpers.
// Seeded with verified free wrapper functions; remaining functions still
// original bytes until matched.

#include <new>
#include "toshi/Defines.h"
#include "toshi/T2DList.h"
#include "toshi/T2Vector.h"
#include "toshi/T2ObjectPool.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/T2Map.h"

class TVector4;

class ASoundVoice : public T2DList<ASoundVoice>::Node {
public:
    TINT m_iUnk08;                 // 0x08
    TINT m_iUnk0C;                 // 0x0c
    TINT m_iUnk10;                 // 0x10
    TFLOAT m_fUnk14;               // 0x14
    TUINT8 m_aUnk18[0xF0 - 0x18];  // 0x18
};

class ASoundGroup {
public:
    TINT m_iUnk00;                 // 0x00
    TINT m_iUnk04;                 // 0x04
    TINT m_iUnk08;                 // 0x08
    TFLOAT m_fUnk0C;               // 0x0c
    TFLOAT m_fUnk10;               // 0x10
    T2DList<ASoundVoice> m_oVoices; // 0x14
};

struct TUnk7F014E24 {
    TINT m_iUnk00; // 0x0
};

struct TUnk7F014E10Entry {
    TINT m_iUnk00;          // 0x0
    TINT m_iUnk04;          // 0x4
    TINT m_iUnk08;          // 0x8
    TINT m_iUnk0C;          // 0xC
    TUINT8 m_aUnk10[0x14];  // 0x10
    TUnk7F014E24 *m_pUnk24; // 0x24
    TUINT8 m_aUnk28[0x30];  // 0x28
};

struct TUnk7F014E10 {
    TINT m_iUnk00;                  // 0x0
    TUnk7F014E10Entry *m_pEntries;  // 0x4
};

// The sound data holder at the audio manager's 0x7b04.
class TUnk7F014BB4 {
public:
    TINT Unk7F014E1C(TINT a_iIndex);
    TINT Unk7F014E34(TINT a_iIndex);
    TINT Unk7F01564C(TINT a_iIndex);
    void Unk7F014CA8();
    TFLOAT Unk7F014E48(TINT a_iIndex) __asm__("fn_7F014E48");

    TUINT8 m_aUnk00[0x3c0]; // 0x0
    TUnk7F014E10 *m_pUnk3C0; // 0x3c0
};

class TUnk801350D0 {
public:
    void Unk7F01AF7C(TINT a_iArg) __asm__("fn_7F01AF7C");
    TINT Unk7F01AFA0(TINT a_iArg) __asm__("fn_7F01AFA0");
    void Unk7F01B38C(TINT a_iArg) __asm__("fn_7F01B38C");
    void Unk7F01B4C8() __asm__("fn_7F01B4C8");
    void Unk7F01B3C4() __asm__("fn_7F01B3C4");
    TFLOAT Unk7F01B32C(TINT a_iIndex) __asm__("fn_7F01B32C");
    void Unk7F016730() __asm__("fn_7F016730");
    void Unk7F0173E4() __asm__("fn_7F0173E4");
    void Unk7F01728C(TINT a_iIndex, TFLOAT a_fUnk) __asm__("fn_7F01728C");
    void Unk7F01753C(TINT a_iIndex, TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("fn_7F01753C");
    void Unk7F0179AC(TINT a_iIndex, const TVector4 &a_rcVec, TFLOAT a_fUnk) __asm__("fn_7F0179AC");

    void Unk7F01726C(TINT a_iIndex, TFLOAT a_fUnk) __asm__("fn_7F01726C");
    void Unk7F01751C(TINT a_iIndex, TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("fn_7F01751C");
    TFLOAT Unk7F0178C8(TINT a_iIndex) __asm__("fn_7F0178C8");
    void Unk7F01798C(TINT a_iIndex, const TVector4 &a_rcVec, TFLOAT a_fUnk) __asm__("fn_7F01798C");
    TINT Unk7F018168(TINT a_iIndex) __asm__("fn_7F018168");
    TINT Unk7F01A3A8(TINT a_iIndex) __asm__("fn_7F01A3A8");
    TINT Unk7F01A3C8(TINT a_iIndex) __asm__("fn_7F01A3C8");

    TUINT8 m_aUnk00[0xb0];            // 0x00
    ASoundVoice m_aVoices[0x80];      // 0xb0
    TUINT8 m_aUnk78B0[0x8];           // 0x78b0
    ASoundGroup m_aGroups[0x10];      // 0x78b8
    TINT m_iUnk7A78;                  // 0x7a78
    TUINT8 m_aUnk7A7C[0x7b04 - 0x7a7c]; // 0x7a7c
    TUnk7F014BB4 m_oUnk7B04;           // 0x7b04
    TUINT8 m_aUnk7EC8[0x7f38 - 0x7ec8]; // 0x7ec8
    TINT m_iUnk7F38;                  // 0x7f38
    TUINT8 m_aUnk7F3C[4];             // 0x7f3c
    TINT m_iUnk7F40;                  // 0x7f40
};

class TUnk7F019A78 {
public:
    TINT Unk7F019B48() __asm__("fn_7F019B48");
    TINT Unk7F019BA4(void *a_pBuffer, TINT a_iCount, TINT a_iSize) __asm__("fn_7F019BA4");
    void Unk7F019CC4(TINT a_iOffset, TINT a_iOrigin) __asm__("fn_7F019CC4");
    TINT Unk7F019D24() __asm__("fn_7F019D24");

    TUINT8 m_aUnk00[0x3c]; // 0x00
    TINT m_iUnk3C;         // 0x3c
};

extern TUnk801350D0 *lbl_801350D0 __asm__("lbl_801350D0");
extern TINT lbl_801350E4 __asm__("lbl_801350E4");

TINT fn_7F015AA4(TINT a_iArg) __asm__("fn_7F015AA4");
void fn_7F015B5C(TINT a_iArg) __asm__("fn_7F015B5C");
void fn_7F015CA8(TINT a_iArg) __asm__("fn_7F015CA8");
void fn_7F016090() __asm__("fn_7F016090");
void fn_7F015CF8() __asm__("fn_7F015CF8");
void fn_7F01602C() __asm__("fn_7F01602C");
void fn_7F016050() __asm__("fn_7F016050");
void fn_7F1AD3CC(TINT a_iArg) __asm__("fn_7F1AD3CC");

TINT fn_7F015AA4(TINT a_iArg)
{
    return lbl_801350D0->Unk7F01AFA0(a_iArg);
}

void fn_7F015B5C(TINT a_iArg)
{
    lbl_801350D0->Unk7F01AF7C(a_iArg);
}

void fn_7F015CA8(TINT a_iArg)
{
    lbl_801350D0->Unk7F01B38C(a_iArg);
}

void fn_7F016090()
{
    lbl_801350D0->Unk7F01B4C8();
}

void fn_7F015CF8()
{
    lbl_801350D0->Unk7F01B3C4();
}

void fn_7F01602C()
{
    lbl_801350D0->Unk7F016730();
}

void fn_7F016050()
{
    lbl_801350D0->Unk7F0173E4();
}

TINT fn_7F015D4C() __asm__("fn_7F015D4C");

TINT fn_7F015D4C()
{
    return lbl_801350D0->m_iUnk7F38;
}

TINT fn_7F016018() __asm__("fn_7F016018");

TINT fn_7F016018()
{
    return 0x11;
}

TINT fn_7F016074() __asm__("fn_7F016074");

TINT fn_7F016074()
{
    return (TUINT)(lbl_801350D0->m_iUnk7F40 - 1) <= 1;
}

void TUnk801350D0::Unk7F01726C(TINT a_iIndex, TFLOAT a_fUnk)
{
    Unk7F01728C(a_iIndex, a_fUnk);
}

void TUnk801350D0::Unk7F01751C(TINT a_iIndex, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    Unk7F01753C(a_iIndex, a_fUnk1, a_fUnk2);
}

TFLOAT TUnk801350D0::Unk7F0178C8(TINT a_iIndex)
{
    TFLOAT fResult = 0.0f;
    if (a_iIndex != -1) {
        ASoundGroup *pGroups = m_aGroups;
        fResult = pGroups[a_iIndex].m_fUnk0C;
    }
    return fResult;
}

void TUnk801350D0::Unk7F01798C(TINT a_iIndex, const TVector4 &a_rcVec, TFLOAT a_fUnk)
{
    Unk7F0179AC(a_iIndex, a_rcVec, a_fUnk);
}

TINT TUnk801350D0::Unk7F018168(TINT a_iIndex)
{
    if (a_iIndex == -1)
        return 0;
    ASoundVoice *pVoices = m_aVoices;
    return pVoices[a_iIndex].m_iUnk08;
}

TINT TUnk801350D0::Unk7F01A3A8(TINT a_iIndex)
{
    if (a_iIndex == -1)
        return 0;
    ASoundVoice *pVoices = m_aVoices;
    return pVoices[a_iIndex].m_iUnk0C;
}

TINT TUnk801350D0::Unk7F01A3C8(TINT a_iIndex)
{
    if (a_iIndex == -1)
        return 0;
    ASoundVoice *pVoices = m_aVoices;
    return pVoices[a_iIndex].m_iUnk10;
}

void TUnk801350D0::Unk7F01AF7C(TINT a_iArg)
{
    fn_7F1AD3CC(a_iArg);
}

TFLOAT TUnk801350D0::Unk7F01B32C(TINT a_iIndex)
{
    return m_oUnk7B04.Unk7F014E48(a_iIndex);
}

TINT TUnk7F019A78::Unk7F019D24()
{
    if (lbl_801350E4 != 0)
        return -1;
    return m_iUnk3C;
}

struct TUnk7F014E24;

TINT TUnk7F014BB4::Unk7F014E1C(TINT a_iIndex)
{
    return m_pUnk3C0->m_pEntries[a_iIndex].m_iUnk0C;
}

TINT TUnk7F014BB4::Unk7F014E34(TINT a_iIndex)
{
    return m_pUnk3C0->m_pEntries[a_iIndex].m_iUnk00;
}

TINT TUnk7F014BB4::Unk7F01564C(TINT a_iIndex)
{
    TUnk7F014E10Entry &rEntry = m_pUnk3C0->m_pEntries[a_iIndex];
    return rEntry.m_pUnk24->m_iUnk00;
}

void TUnk7F014BB4::Unk7F014CA8()
{
}

struct ASoundBankEntry {
    TUINT32 m_uiFlags; // 0x0
    TINT m_iHandle;    // 0x4
    TINT m_iIndex;     // 0x8
};

// The sound stream base whose vtable is lbl_80045C50.
class TUnk7F01F6B4 {
public:
    TINT Unk7F01FD0C(TINT a_iIndex);
    TINT Unk7F01FD20(TINT a_iIndex);
    void Unk7F020064();
    void Unk7F020934();

    TUINT8 m_aUnk00[0x30];   // 0x0
    ASoundBankEntry *m_pEntries; // 0x30
};

TINT TUnk7F01F6B4::Unk7F01FD0C(TINT a_iIndex)
{
    return m_pEntries[a_iIndex].m_iIndex;
}

TINT TUnk7F01F6B4::Unk7F01FD20(TINT a_iIndex)
{
    return m_pEntries[a_iIndex].m_iHandle;
}

void TUnk7F01F6B4::Unk7F020064()
{
}

void TUnk7F01F6B4::Unk7F020934()
{
}

class ASoundVoiceBuffer : public T2DList<ASoundVoiceBuffer>::Node {};
class ASoundStream : public T2DList<ASoundStream>::Node {};
class ASoundVoicePart : public T2DList<ASoundVoicePart>::Node {};
class ASoundCallback : public T2DList<ASoundCallback>::Node {};
class ASoundCommand : public T2DList<ASoundCommand>::Node {};

template void T2Vector<TINT, 12>::PushBack(const TINT &);

template <>
TINT T2Vector<TINT, 12>::Size() const
{
    return m_iNumElements;
}

template <>
T2DList<ASoundVoiceBuffer>::Iterator T2DList<ASoundVoiceBuffer>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}

template <>
ASoundStream *T2DList<ASoundStream>::Front() const
{
    return static_cast<ASoundStream *>(m_oRoot.m_pNext);
}

template <>
T2DList<ASoundStream>::Iterator T2DList<ASoundStream>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}

template <>
T2DList<ASoundVoicePart>::Iterator T2DList<ASoundVoicePart>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}

template <>
T2DList<ASoundVoice>::Iterator T2DList<ASoundVoice>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}

template <>
T2Vector<TINT, 12>::Iterator T2Vector<TINT, 12>::Begin()
{
    return Iterator(0, this);
}

template <>
T2Vector<TINT, 12>::Iterator T2Vector<TINT, 12>::End()
{
    return Iterator(m_iNumElements, this);
}

template <>
TBOOL T2DList<ASoundStream>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <>
TBOOL T2DList<ASoundVoiceBuffer>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <>
TBOOL T2DList<ASoundCallback>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <>
TBOOL T2DList<ASoundVoicePart>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <>
T2DList<ASoundCallback>::Iterator T2DList<ASoundCallback>::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

template <>
T2DList<ASoundCallback>::Iterator T2DList<ASoundCallback>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}

template <>
TBOOL T2DynamicObjectPool<ASoundVoicePart>::CanAllocate(TUINT a_uiSize) const
{
    return m_pHead != TNULL;
}

template <>
TBOOL T2DynamicObjectPool<ASoundStream>::CanAllocate(TUINT a_uiSize) const
{
    return m_pHead != TNULL;
}

template <>
TBOOL T2DynamicObjectPool<ASoundCommand>::CanAllocate(TUINT a_uiSize) const
{
    return m_pHead != TNULL;
}

template <>
TUINT T2DList<ASoundVoicePart>::Size() const
{
    return T2GenericDList::UnkSizeSList();
}

template void *T2DynamicObjectPool<ASoundVoicePart>::Malloc(TUINT);
template void T2DynamicObjectPool<ASoundVoicePart>::Free(void *);
template void *T2DynamicObjectPool<ASoundStream>::Malloc(TUINT);
template void T2DynamicObjectPool<ASoundStream>::Free(void *);
template void *T2DynamicObjectPool<ASoundCommand>::Malloc(TUINT);
template void T2DynamicObjectPool<ASoundCommand>::Free(void *);

struct TUnk7F01C508Entry {
    TUINT8 m_aUnk00[0x208]; // 0x00
};

template <>
void T2DynamicVector<TUnk7F01C508Entry>::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        ((TUnk7F01C508Entry *)m_poElements + i)->~TUnk7F01C508Entry();
    m_iNumElements = 0;
}

struct TUnk7F01F6B4MapKey {
    TINT m_iUnk00; // 0x00
};

struct TUnk7F01F6B4MapValue {
    TINT m_iUnk00; // 0x00
};

struct TUnk7F01F6B4MapComparator {
    static TINT Compare(const TUnk7F01F6B4MapKey &a, const TUnk7F01F6B4MapKey &b) { return a.m_iUnk00 - b.m_iUnk00; }
};

typedef T2Map<TUnk7F01F6B4MapKey, TUnk7F01F6B4MapValue, TUnk7F01F6B4MapComparator> TUnk7F01F6B4Map;

template <>
T2RedBlackTree<TUnk7F01F6B4Map::Pair, TUnk7F01F6B4Map::Pair>::~T2RedBlackTree()
{
}

template <>
TUnk7F01F6B4Map::~T2Map()
{
}

struct TUnk7F0207DCKey {
    TINT m_iUnk00; // 0x00
};

struct TUnk7F0207DCValue {
    TINT m_iUnk00; // 0x00
};

struct TUnk7F0207DCComparator {
    static TINT Compare(const TUnk7F0207DCKey &a, const TUnk7F0207DCKey &b) { return a.m_iUnk00 - b.m_iUnk00; }
};

typedef T2Map<TUnk7F0207DCKey, TUnk7F0207DCValue, TUnk7F0207DCComparator> TUnk7F0207DCMap;

template <>
T2RedBlackTree<TUnk7F0207DCMap::Pair, TUnk7F0207DCMap::Pair>::~T2RedBlackTree()
{
}

template <>
TUnk7F0207DCMap::~T2Map()
{
}

struct TUnk7F02087CKey {
    TINT m_iUnk00; // 0x00
};

struct TUnk7F02087CValue {
    TINT m_iUnk00; // 0x00
};

struct TUnk7F02087CComparator {
    static TINT Compare(const TUnk7F02087CKey &a, const TUnk7F02087CKey &b) { return a.m_iUnk00 - b.m_iUnk00; }
};

typedef T2Map<TUnk7F02087CKey, TUnk7F02087CValue, TUnk7F02087CComparator> TUnk7F02087CMap;

template <>
T2RedBlackTree<TUnk7F02087CMap::Pair, TUnk7F02087CMap::Pair>::~T2RedBlackTree()
{
}

template <>
TUnk7F02087CMap::~T2Map()
{
}
