// Seeded unit game/Unk7F005200.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/Defines.h"
#include "toshi/T2Vector.h"
#include "toshi/T2DList.h"
#include "toshi/T2Map.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "game/PoolBlocks.h"
#include "game/TUnk7F009968.h"

class TUnk7F005200 {
public:
    TBOOL Unk7F007DF8() __asm__("fn_7F007DF8");
    void Unk7F005AE0(TUINT32 a_uiVal) __asm__("fn_7F005AE0");
    TUINT32 m_uiUnk00;
    TUINT8 m_aUnk04[0x30e0c];
    TINT m_iUnkE10;
    TINT m_iUnkE14;
};

TBOOL TUnk7F005200::Unk7F007DF8()
{
    m_iUnkE14 = 1;
    m_iUnkE10 = 0;
    return TTRUE;
}

void TUnk7F005200::Unk7F005AE0(TUINT32 a_uiVal) { m_uiUnk00 = a_uiVal; }

class TUnk7F006440 {
public:
    virtual TINT Unk7F006474();
};

TINT TUnk7F006440::Unk7F006474() { return 0; }

class TUnk7F005B34 : public TUnk7F006440 {
public:
    virtual TINT Unk7F0064B0();
    virtual void Unk7F005B8C();
    void Unk7F005B64(const TCHAR *a_szName);

    TUINT8 m_aUnk04[0x14];
    TCHAR m_acUnk18[0x40];
};

TINT TUnk7F005B34::Unk7F0064B0() { return 1; }
void TUnk7F005B34::Unk7F005B8C() {}

void TUnk7F005B34::Unk7F005B64(const TCHAR *a_szName)
{
    TStringManager::String8Copy(m_acUnk18, a_szName);
}

class TUnk7F005BDC : public TUnk7F006440 {
public:
    virtual TINT Unk7F0064B8();
};

TINT TUnk7F005BDC::Unk7F0064B8() { return 2; }

class TUnk7F005E50 : public TUnk7F006440 {
public:
    virtual TINT Unk7F0064C0();
};

TINT TUnk7F005E50::Unk7F0064C0() { return 0; }

class TUnk7F006308 : public TUnk7F006440 {
public:
    virtual TINT Unk7F0064C8();
    TBOOL Unk7F006428() __asm__("fn_7F006428");

    TUINT8 m_aUnk04[0x14];
    TBOOL m_bUnk18;
};

TINT TUnk7F006308::Unk7F0064C8() { return 3; }
TBOOL TUnk7F006308::Unk7F006428() { return m_bUnk18 != 0; }

class TUnk7F006504 : public TUnk7F006440 {
public:
    virtual TINT Unk7F006544();
};

TINT TUnk7F006504::Unk7F006544() { return 4; }

class TUnk7F005FCC : public TUnk7F006440 {
public:
    virtual TINT Unk7F00654C();
    virtual TINT Unk7F0061D0();
};

TINT TUnk7F005FCC::Unk7F00654C() { return 7; }
TINT TUnk7F005FCC::Unk7F0061D0() { return 1; }

class TUnk7F0061D8 {
public:
    void Unk7F006204(const TCHAR *a_szName);

    TUINT8 m_aUnk00[0x10];
    TCHAR m_acUnk10[0x40];
};

void TUnk7F0061D8::Unk7F006204(const TCHAR *a_szName)
{
    TStringManager::String8Copy(m_acUnk10, a_szName);
}

class TUnk7F009764Entry {
public:
    TUINT8 m_aUnk[0x10];
};

template <>
TINT T2Vector<TUnk7F009764Entry, 10>::Size() const
{
    return m_iNumElements;
}

class TKeyframeLibrary;
class AModelInstance;
class TUnk7F031668;

#include "toshi/TStack.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/TUnk80135098.h"

extern TUnk800AEA30 g_aPoolAllocators[2] __asm__("lbl_800ADA48");

T2Allocator *Unk7F00872C()
{
    return &g_aPoolAllocators[0];
}

void TUnk80135098::Unk7F00A374(TINT a_iUnk)
{
    m_iUnk134 = a_iUnk;
}

template <>
TBOOL TStack<AModelInstance *, 255>::IsEmpty() const
{
    return m_iTop < 0;
}

template <>
TBOOL TStack<TKeyframeLibrary *, 255>::IsEmpty() const
{
    return m_iTop < 0;
}

template <>
TBOOL TStack<TUnk7F031668 *, 255>::IsEmpty() const
{
    return m_iTop < 0;
}

template <>
TINT TStack<TUnk7F005200 *, 255>::Count() const
{
    return m_iTop + 1;
}

template <>
TINT TStack<TUnk7F006308 *, 255>::Count() const
{
    return m_iTop + 1;
}

template <>
TINT TStack<AModelInstance *, 255>::Count() const
{
    return m_iTop + 1;
}

template <>
TBOOL TStack<TUnk7F005200 *, 255>::IsEmpty() const
{
    return m_iTop < 0;
}

template <>
TBOOL TStack<TUnk7F006308 *, 255>::IsEmpty() const
{
    return m_iTop < 0;
}

template <>
TUnk7F005200 *&TStack<TUnk7F005200 *, 255>::AtUnsafe(TINT a_iIndex)
{
    return m_aItems[a_iIndex];
}

template <>
TUnk7F006308 *&TStack<TUnk7F006308 *, 255>::AtUnsafe(TINT a_iIndex)
{
    return m_aItems[a_iIndex];
}

template <>
AModelInstance *&TStack<AModelInstance *, 255>::AtUnsafe(TINT a_iIndex)
{
    return m_aItems[a_iIndex];
}

template <>
AModelInstance *&TStack<AModelInstance *, 255>::Pop()
{
    return m_aItems[m_iTop--];
}

template <>
TKeyframeLibrary *&TStack<TKeyframeLibrary *, 255>::Pop()
{
    return m_aItems[m_iTop--];
}

template <>
TUnk7F031668 *&TStack<TUnk7F031668 *, 255>::Pop()
{
    return m_aItems[m_iTop--];
}

template <>
TUnk7F005200 *&TStack<TUnk7F005200 *, 255>::Pop()
{
    return m_aItems[m_iTop--];
}

template <>
void TStack<AModelInstance *, 255>::Push(AModelInstance *const &a_rItem)
{
    m_iTop++;
    if (m_iTop > 255)
        return;
    m_aItems[m_iTop] = a_rItem;
}

template <>
void TStack<TKeyframeLibrary *, 255>::Push(TKeyframeLibrary *const &a_rItem)
{
    m_iTop++;
    if (m_iTop > 255)
        return;
    m_aItems[m_iTop] = a_rItem;
}

template <>
void TStack<TUnk7F031668 *, 255>::Push(TUnk7F031668 *const &a_rItem)
{
    m_iTop++;
    if (m_iTop > 255)
        return;
    m_aItems[m_iTop] = a_rItem;
}

template <>
void TStack<TUnk7F005200 *, 255>::Push(TUnk7F005200 *const &a_rItem)
{
    m_iTop++;
    if (m_iTop > 255)
        return;
    m_aItems[m_iTop] = a_rItem;
}

template <>
TUnk7F006308 *&TStack<TUnk7F006308 *, 255>::Pop()
{
    return m_aItems[m_iTop--];
}

template <>
T2DList<TUnk7F005200>::Iterator T2DList<TUnk7F005200>::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

void TUnk80135098::Unk7F00A444(TINT a_iIndex, TINT a_iValue)
{
    m_aUnk148[a_iIndex] = a_iValue;
}

TINT TUnk80135098::Unk7F00A454(TINT a_iIndex)
{
    return m_aUnk148[a_iIndex];
}

TUnk80135098Slot *TUnk80135098::Unk7F00A4B0(TINT a_iIndex)
{
    return &m_aUnk4[a_iIndex];
}

void TUnk80135098::Unk7F00A464()
{
    for (TINT i = 0; i < 2; i++) {
        m_aUnk148[i] = m_iUnk144;
    }
}

void TUnk80135098::Unk7F00A0E4()
{
    m_aUnk14.Unk7F00A6A0();
}

struct TUnk7F009764Comparator {
    static TINT Compare(TINT a_iA, TINT a_iB) { return a_iA - a_iB; }
};

typedef T2Map<TINT, T2Vector<TUnk7F009764Entry, 10>, TUnk7F009764Comparator> TUnk7F008A70Map;

template <>
TUnk7F008A70Map::Iterator TUnk7F008A70Map::Begin();
template <>
TUnk7F008A70Map::Iterator TUnk7F008A70Map::End();
template <>
TUnk7F008A70Map::~T2Map();
template <>
void TUnk7F008A70Map::Clear();

template <>
T2RedBlackTree<TUnk7F008A70Map::Pair, TUnk7F008A70Map::Pair>::~T2RedBlackTree();
template <>
void T2RedBlackTree<TUnk7F008A70Map::Pair, TUnk7F008A70Map::Pair>::DeleteNodes(
    TUnk7F008A70Map::Iterator *a_pIt, TUnk7F008A70Map::Iterator *a_pEnd);

class TUnk7F008A70 {
public:
    TUINT32 Unk7F008D74(TUINT32 a_uiHigh, TUINT32 a_uiLow);
    void Unk7F008B20();

    TINT m_iUnk0;
    TUnk7F008A70Map m_oMap;
};

TUINT32 TUnk7F008A70::Unk7F008D74(TUINT32 a_uiHigh, TUINT32 a_uiLow)
{
    return (a_uiHigh << 16) | a_uiLow;
}

void TUnk7F008A70::Unk7F008B20()
{
    m_oMap.Clear();
}

template <>
TUnk7F008A70Map::Iterator TUnk7F008A70Map::Begin()
{
    return Tree::Begin();
}

template <>
TUnk7F008A70Map::Iterator TUnk7F008A70Map::End()
{
    return Tree::End();
}

template <>
TUnk7F008A70Map::~T2Map()
{
}

template <>
void TUnk7F008A70Map::Clear()
{
    Iterator it = Begin();
    Iterator end = End();
    DeleteNodes(&it, &end);
}

template <>
T2RedBlackTree<TUnk7F008A70Map::Pair, TUnk7F008A70Map::Pair>::~T2RedBlackTree()
{
}

template <>
void T2RedBlackTree<TUnk7F008A70Map::Pair, TUnk7F008A70Map::Pair>::DeleteNodes(
    TUnk7F008A70Map::Iterator *a_pIt, TUnk7F008A70Map::Iterator *a_pEnd)
{
    Iterator it = *a_pIt;
    while (it != *a_pEnd) {
        Node *pNode = it.GetNode();
        ++it;
        Delete(pNode);
    }
}

TUnk7F009968::TUnk7F009968()
{
    m_pEntries = TNULL;
    m_iCount = 0;
    m_iCapacity = 0;
    m_pDevice = TNULL;
}

TUnk7F009968::TUnk7F009968(TINT a_iCapacity, TInputDevice *a_pDevice)
{
    m_iCount = 0;
    m_iCapacity = a_iCapacity;
    m_pDevice = a_pDevice;
    m_pEntries = (Entry *)TMalloc(sizeof(Entry) * a_iCapacity, g_apPoolBlocks[0], TNULL, -1);
    TUtil::MemSet(m_pEntries, 0, sizeof(Entry) * a_iCapacity);
}

TUnk7F009968::~TUnk7F009968()
{
    TFree(m_pEntries);
}

void TUnk7F009968::Unk7F009A88(TINT a_iDoodad)
{
    m_pEntries[m_iCount++].m_iDoodad = a_iDoodad;
}

struct TUnk7F008B44MapValue {
    TUINT8 m_aUnk[0x14];
};

struct TUnk7F008B44MapComparator {
    static TINT Compare(TINT a_iA, TINT a_iB) { return a_iA - a_iB; }
};

typedef T2Map<TINT, TUnk7F008B44MapValue, TUnk7F008B44MapComparator> TUnk7F008B44Map;

template <>
TUnk7F008B44Map::Iterator TUnk7F008B44Map::End()
{
    return Tree::End();
}
