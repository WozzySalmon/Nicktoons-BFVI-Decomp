// Seeded unit game/Unk7F005200.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"
#include "toshi/T2Vector.h"

class TUnk7F005200 {
public:
    void Unk7F005AE0(TUINT32 a_uiVal) __asm__("fn_7F005AE0");
    TUINT32 m_uiUnk00;
};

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
};

TINT TUnk7F005B34::Unk7F0064B0() { return 1; }
void TUnk7F005B34::Unk7F005B8C() {}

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
};

TINT TUnk7F006308::Unk7F0064C8() { return 3; }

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
