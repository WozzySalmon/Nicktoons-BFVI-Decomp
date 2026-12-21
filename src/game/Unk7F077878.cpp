// Seeded unit game/Unk7F077878.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"
#include "toshi/TVector4.h"
#include "toshi/T2Vector.h"
#include "toshi/T2DList.h"
#include "toshi/TStack.h"
#include "toshi/TSingleton.h"
#include "toshi/TMemory.h"

TINT fn_7F00AA0C(void *a_pUnk) __asm__("fn_7F00AA0C");

class TUnk7F077C0CData {
public:
    TUINT8 m_aUnk00[0x1C];
    void *m_apUnk1C[33];
    void *m_apUnkA0[6];
    TUINT8 m_aUnkB8[0x40];
    const char *m_pUnkF8;
    const char *m_pUnkFC;
    TUINT8 m_aUnk100[0x24];
    const char *m_pUnk124;
    const char *m_pUnk128;
    TUINT8 m_aUnk12C[0x10];
    TFLOAT m_fUnk13C;
};

class TUnk7F10E2B8Result {
public:
    TUINT8 m_aUnk00[0x08];
    void *m_pUnk08;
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
    TINT Unk7F0781AC(TINT a_iArg);
    TINT Unk7F0781C0(TINT a_iArg);
    TINT Unk7F077E4C(TUnk7F10E2B8Result *a_pResult);
    void Unk7F078E98();
    void Unk7F078F14(TINT a_iArg) __asm__("fn_7F078F14");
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
TINT TUnk7F077878::Unk7F0781AC(TINT a_iArg) { return a_iArg == 0 ? 0 : 2; }
TINT TUnk7F077878::Unk7F0781C0(TINT a_iArg) { return a_iArg == 0 ? 0 : 2; }
TINT TUnk7F077878::Unk7F077E4C(TUnk7F10E2B8Result *a_pResult)
{
    return fn_7F00AA0C(a_pResult->m_pUnk08);
}
void TUnk7F077878::Unk7F078E98()
{
    Unk7F078F14(0);
}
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
class TUnk7F07A048 : public T2DList<TUnk7F07A048>::Node {
public:
    TUINT8 m_aUnk08[0x210];
};
class TUnk7F07E208;
class TUnk7F081608Container;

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
TBOOL T2DList<TUnk7F07A048>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <>
TUINT T2DList<TUnk7F07A048>::Size() const
{
    return UnkSizeSList();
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

template <>
TUnk7F082750 *&TStack<TUnk7F082750 *, 32>::Top()
{
    return m_aItems[m_iTop];
}

template <>
TUnk7F082750 *&TStack<TUnk7F082750 *, 32>::Pop()
{
    return m_aItems[m_iTop--];
}

template <>
TBOOL TStack<TUnk7F082750 *, 32>::IsFull() const
{
    return m_iTop > 30;
}

template <>
void TStack<TUnk7F082750 *, 32>::Push(TUnk7F082750 *const &a_rItem)
{
    m_iTop++;
    if (m_iTop < 32)
        m_aItems[m_iTop] = a_rItem;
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
T2Vector<TUnk7F081930Item, 256>::Iterator T2Vector<TUnk7F081930Item, 256>::Begin()
{
    return Iterator(0, this);
}

template <>
T2Vector<TUnk7F081930Item, 256>::Iterator T2Vector<TUnk7F081930Item, 256>::End()
{
    return Iterator(m_iNumElements, this);
}

template <>
TUnk7F081930Item &T2Vector<TUnk7F081930Item, 256>::Back()
{
    return m_aItems[m_iNumElements - 1];
}

template <>
TINT T2Vector<TUnk7F080D24Record, 100>::Size() const
{
    return m_iNumElements;
}

template <>
T2Vector<TUnk7F080D24Record, 100>::Iterator::Iterator(T2Vector *a_pVector, TINT a_iIndex)
    : m_iIndex(a_iIndex), m_pVector(a_pVector)
{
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

class TUnk7F18BD34Node {
public:
    void *m_pUnk00;
    void *m_pUnk04;
    virtual void Unk7F18C320() __asm__("fn_7F18C320");
};

class TUnk7F0785C0 : public TUnk7F18BD34Node {
public:
    void Unk7F18C320();
};

void TUnk7F0785C0::Unk7F18C320()
{
    TUnk7F18BD34Node::Unk7F18C320();
}

class TUnk7F07A9E0 {
public:
    void Unk7F07AAEC(void *a_pUnk);
    TUINT8 m_aUnk00[0xC4];
    void *m_pUnkC4;
    TUINT8 m_aUnkC8[0x08];
    TINT m_iUnkD0;
};

void TUnk7F07A9E0::Unk7F07AAEC(void *a_pUnk)
{
    if (m_pUnkC4 == TNULL)
        m_iUnkD0 = 1;
    m_pUnkC4 = a_pUnk;
}

class TUnk7F081608Item {
public:
    TUINT8 m_aUnk00[0x2C];
};

class TUnk7F081608Container {
public:
    TUINT8 m_aUnk00[0xD4];
    TUnk7F081608Item *m_pUnkD4;
};

class TUnk7F080D24 {
public:
    TUnk7F081608Item *Unk7F081608();
    TUINT8 m_aUnk00[0x14];
    TUnk7F081608Container *m_pUnk14;
    TINT m_iUnk18;
    void *m_pUnk1C;
};

TUnk7F081608Item *TUnk7F080D24::Unk7F081608()
{
    return &m_pUnk14->m_pUnkD4[m_iUnk18];
}

class TUnk7F07E208 {
public:
    void Reset() __asm__("fn_7F07ECAC");
    TUINT8 m_aUnk00[0x14];
    TINT m_iUnk14;
    TUINT8 m_aUnk18[0xC];
};

void TUnk7F07E208::Reset() { m_iUnk14 = 0; }

class TUnk7F082750Owner {
public:
    TUINT8 m_aUnk00[0x68];
    TFLOAT m_fUnk68;
};

class TUnk7F07DB04;
template <> class TSingleton<TUnk7F07DB04> {
public:
    TSingleton();
    ~TSingleton();
    static TUnk7F07DB04 *ms_pSingleton __asm__("lbl_80135258");
};

class TUnk7F07DB04 : public TSingleton<TUnk7F07DB04> {
public:
    TUnk7F07DB04();
    virtual ~TUnk7F07DB04();
    T2DList<TUnk7F082750> m_oList;
};

inline TSingleton<TUnk7F07DB04>::TSingleton()
{
    ms_pSingleton = static_cast<TUnk7F07DB04 *>(this);
}

inline TSingleton<TUnk7F07DB04>::~TSingleton()
{
    ms_pSingleton = TNULL;
}

TUnk7F07DB04::TUnk7F07DB04() {}
TUnk7F07DB04::~TUnk7F07DB04() {}

class TUnk7F082750 : public T2DList<TUnk7F082750>::Node {
public:
    void Unk7F085B8C();
    void Unk7F085BA8(TFLOAT a_fValue);
    TUINT8 m_aUnk00[0x78];
    TINT m_iFlags80;
    TUINT8 m_aUnk84[0x04];
    TUnk7F082750Owner *m_pUnk88;
    TUINT8 m_aUnk8C[0x08];
    TFLOAT m_fUnk94;
};

void TUnk7F082750::Unk7F085B8C()
{
    m_iFlags80 &= ~2;
    m_fUnk94 = m_pUnk88->m_fUnk68;
}

void TUnk7F082750::Unk7F085BA8(TFLOAT a_fValue)
{
    m_fUnk94 = a_fValue;
    m_iFlags80 &= ~2;
}

class TUnk7F081788 : public T2Vector<TUnk7F07E208 *, 32> {
public:
    TUnk7F081788();
    virtual ~TUnk7F081788();
    TUnk7F081608Container *m_pUnk84;
    TINT m_iUnk88;
    TINT m_iUnk8c;
};

TUnk7F081788::TUnk7F081788() : m_pUnk84(TNULL), m_iUnk88(0), m_iUnk8c(0) {}

class TUnk7F081F48 {
public:
    TUnk7F081F48() __asm__("fn_7F081F48");
    ~TUnk7F081F48();
    TUINT8 m_aUnk00[0x50];
};

TUnk7F081F48::~TUnk7F081F48() {}

template void T2DList<TUnk7F082750>::PushBack(TUnk7F082750 *);
template void T2DList<TUnk7F07A048>::PushBack(TUnk7F07A048 *);
template void T2DList<TUnk7F07A048>::InsertAfter(TUnk7F07A048 *);
template void T2Vector<TUnk7F07E208 *, 32>::PushBack(TUnk7F07E208 *const &);
