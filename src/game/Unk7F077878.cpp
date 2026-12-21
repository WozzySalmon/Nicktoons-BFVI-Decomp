// Seeded unit game/Unk7F077878.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"
#include "toshi/TVector4.h"
#include "toshi/T2Vector.h"
#include "toshi/T2DList.h"
#include "toshi/TStack.h"

class TUnk7F077C0CData {
public:
    TUINT8 m_aUnk00[0x13C];
    TFLOAT m_fUnk13C;
};

class TUnk7F077878 {
public:
    void Unk7F07A8F4(TUINT32 a_uiVal) __asm__("fn_7F07A8F4");
    void Unk7F0782AC();
    void Unk7F0797AC();
    TFLOAT Unk7F077C0C() __asm__("fn_7F077C0C");
    TUINT32 m_uiUnk00;
    TUINT8 m_aUnk04[0x58];
    TUnk7F077C0CData *m_pUnk5C;
};

void TUnk7F077878::Unk7F07A8F4(TUINT32 a_uiVal) { m_uiUnk00 = a_uiVal; }
void TUnk7F077878::Unk7F0782AC() {}
void TUnk7F077878::Unk7F0797AC() {}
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

template <>
T2DList<TUnk7F082750>::Iterator T2DList<TUnk7F082750>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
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

class TUnk7F07E208 {
public:
    void Reset() __asm__("fn_7F07ECAC");
    TUINT8 m_aUnk00[0x14];
    TINT m_iUnk14;
    TUINT8 m_aUnk18[0xC];
};

void TUnk7F07E208::Reset() { m_iUnk14 = 0; }
