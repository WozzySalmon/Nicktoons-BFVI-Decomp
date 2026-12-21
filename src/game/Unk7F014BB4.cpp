// Unit 0x7F014BB4: Audio manager and its free wrapper helpers.
// Seeded with verified free wrapper functions; remaining functions still
// original bytes until matched.

#include <new>
#include "toshi/Defines.h"
#include "toshi/T2DList.h"
#include "toshi/T2Vector.h"
#include "toshi/T2ObjectPool.h"

class TUnk801350D0 {
public:
    void Unk7F01AF7C(TINT a_iArg) __asm__("fn_7F01AF7C");
    TINT Unk7F01AFA0(TINT a_iArg) __asm__("fn_7F01AFA0");
    void Unk7F01B38C(TINT a_iArg) __asm__("fn_7F01B38C");
    void Unk7F01B4C8() __asm__("fn_7F01B4C8");

    TUINT8 m_aUnk00[0x7f38];
    TINT m_iUnk7F38;
};

extern TUnk801350D0 *lbl_801350D0 __asm__("lbl_801350D0");

TINT fn_7F015AA4(TINT a_iArg) __asm__("fn_7F015AA4");
void fn_7F015B5C(TINT a_iArg) __asm__("fn_7F015B5C");
void fn_7F015CA8(TINT a_iArg) __asm__("fn_7F015CA8");
void fn_7F016090() __asm__("fn_7F016090");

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

    TUINT8 m_aUnk00[0x3c0]; // 0x0
    TUnk7F014E10 *m_pUnk3C0; // 0x3c0
};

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
class ASoundVoice : public T2DList<ASoundVoice>::Node {};
class ASoundCallback : public T2DList<ASoundCallback>::Node {};
class ASoundCommand : public T2DList<ASoundCommand>::Node {};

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
