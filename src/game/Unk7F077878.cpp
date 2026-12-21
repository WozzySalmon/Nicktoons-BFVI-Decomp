// Seeded unit game/Unk7F077878.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"
#include "toshi/TVector4.h"
#include "toshi/T2Vector.h"
#include "toshi/T2DList.h"
#include "toshi/TStack.h"

class TUnk7F077C0CData {
public:
    TUINT8 m_aUnk00[0xF8];
    const char *m_pUnkF8;
    const char *m_pUnkFC;
    TUINT8 m_aUnk100[0x24];
    const char *m_pUnk124;
    const char *m_pUnk128;
    TUINT8 m_aUnk12C[0x10];
    TFLOAT m_fUnk13C;
};

class TUnk7F077878 {
public:
    void Unk7F07A8F4(TUINT32 a_uiVal) __asm__("fn_7F07A8F4");
    void Unk7F0782AC();
    void Unk7F0797AC();
    const char *Unk7F0782B0();
    const char *Unk7F0782C0();
    const char *Unk7F079A78();
    const char *Unk7F079A88();
    TFLOAT Unk7F077C0C() __asm__("fn_7F077C0C");
    TUINT32 m_uiUnk00;
    TUINT8 m_aUnk04[0x58];
    TUnk7F077C0CData *m_pUnk5C;
};

extern TUnk7F077878 *lbl_8013524C __asm__("lbl_8013524C");

void TUnk7F077878::Unk7F07A8F4(TUINT32 a_uiVal) { m_uiUnk00 = a_uiVal; }
void TUnk7F077878::Unk7F0782AC() {}
void TUnk7F077878::Unk7F0797AC() {}
const char *TUnk7F077878::Unk7F0782B0() { return lbl_8013524C->m_pUnk5C->m_pUnk124; }
const char *TUnk7F077878::Unk7F0782C0() { return lbl_8013524C->m_pUnk5C->m_pUnk128; }
const char *TUnk7F077878::Unk7F079A78() { return lbl_8013524C->m_pUnk5C->m_pUnkF8; }
const char *TUnk7F077878::Unk7F079A88() { return lbl_8013524C->m_pUnk5C->m_pUnkFC; }
TFLOAT TUnk7F077878::Unk7F077C0C() { return m_pUnk5C->m_fUnk13C; }

void Unk7F07B40C() {}
void Unk7F07B410() {}

class TUnk7F07A97C {
public:
    virtual TINT Unk0();
    virtual TINT Unk1();
    virtual TINT Unk2();
    virtual TINT Unk3();
    virtual TINT Unk4() __asm__("fn_7F07A99C");
    virtual void Unk5();
    virtual TBOOL Unk6() = 0;
    virtual void Unk7();
};

TINT TUnk7F07A97C::Unk0() { return 0; }
TINT TUnk7F07A97C::Unk1() { return 0; }
TINT TUnk7F07A97C::Unk2() { return 0; }
TINT TUnk7F07A97C::Unk3() { return 0; }
TINT TUnk7F07A97C::Unk4() { return 0; }
void TUnk7F07A97C::Unk5() {}
void TUnk7F07A97C::Unk7() {}

class TUnk7F082750;
class TUnk7F07A048;

template <>
T2DList<TUnk7F082750>::Iterator T2DList<TUnk7F082750>::Begin() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(m_oRoot.m_pNext));
}

template <>
T2DList<TUnk7F082750>::Iterator T2DList<TUnk7F082750>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}

template <>
T2DList<TUnk7F07A048>::Iterator T2DList<TUnk7F07A048>::Begin() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(m_oRoot.m_pNext));
}

template <>
TBOOL TStack<TUnk7F082750 *, 32>::IsEmpty() const
{
    return m_iTop < 0;
}

template <>
TINT TStack<TUnk7F082750 *, 32>::Count() const
{
    return m_iTop + 1;
}

template <>
TUnk7F082750 *&TStack<TUnk7F082750 *, 32>::AtUnsafe(TINT a_iIndex)
{
    return m_aItems[a_iIndex];
}

struct TUnk7F07F25CRecord {
    TUINT32 m_uiUnk00;
    TUINT8 m_aUnk04[0xC];
    TVector4 m_vUnk10;
    TFLOAT m_fUnk20;
    void *m_pUnk24;
    void *m_pUnk28;
    void *m_pUnk2C;
};

struct TUnk7F080D24Record {
    TUINT32 m_uiUnk00;
    TUINT8 m_aUnk04[0xC];
    TVector4 m_vUnk10;
    TFLOAT m_fUnk20;
    void *m_pUnk24;
    void *m_pUnk28;
    void *m_pUnk2C;
};

template <>
TINT T2Vector<TUnk7F07F25CRecord, 100>::Size() const
{
    return m_iNumElements;
}

template <>
T2Vector<TUnk7F07F25CRecord, 100>::Iterator::Iterator(T2Vector *a_pVector, TINT a_iIndex)
    : m_iIndex(a_iIndex), m_pVector(a_pVector)
{
}

struct TUnk7F081930Item {
    TINT m_iUnk00;
    TINT m_iUnk04;
    TINT m_iUnk08;
    TFLOAT m_fUnk0C;
    TINT m_iUnk10;
};

template <>
T2Vector<TUnk7F081930Item, 256>::Iterator::Iterator(T2Vector *a_pVector, TINT a_iIndex)
    : m_iIndex(a_iIndex), m_pVector(a_pVector)
{
}

template <>
TINT T2Vector<TUnk7F080D24Record, 100>::Size() const
{
    return m_iNumElements;
}

struct TUnk7F07DDACItem {
    TFLOAT m_fUnk00;
    void *m_pUnk04;
};

template <>
TINT TStack<TUnk7F07DDACItem, 64>::Count() const
{
    return m_iTop + 1;
}

template <>
TUnk7F07DDACItem &TStack<TUnk7F07DDACItem, 64>::AtUnsafe(TINT a_iIndex)
{
    return m_aItems[a_iIndex];
}

class TUnk7F07E208 {
public:
    void Reset() __asm__("fn_7F07ECAC");
    TUINT8 m_aUnk00[0x14];
    TINT m_iUnk14;
    TUINT8 m_aUnk18[0xC];
};

void TUnk7F07E208::Reset() { m_iUnk14 = 0; }
