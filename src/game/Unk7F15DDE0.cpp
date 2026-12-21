// Seeded unit game/Unk7F15DDE0.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"
#include "toshi/T2DList.h"
#include "toshi/T2ObjectPool.h"

class TUnk7F15EB88 {
public:
    TUnk7F15EB88 *Unk7F15ECDC() __asm__("fn_7F15ECDC");

    void *m_pObjects;
    TUINT m_uiCount;
};

class TUnk7F15EB28 {
public:
    TUINT32 m_uiUnk00;
    TUnk7F15EB88 *m_apUnk[24];
    TUnk7F15EB88 *Unk7F15EAFC(TINT a_iIndex) __asm__("fn_7F15EAFC");
};

TUnk7F15EB88 *TUnk7F15EB28::Unk7F15EAFC(TINT a_iIndex)
{
    return m_apUnk[a_iIndex]->Unk7F15ECDC();
}

class TUnk7F15DDE0 {
public:
    TUINT32 Unk7F15F584() const __asm__("fn_7F15F584");
    TBOOL Unk7F15FBAC() const __asm__("fn_7F15FBAC");
    void Unk7F15F900() __asm__("fn_7F15F900");
    void Unk7F15F928(void *a_pUnk, TBOOL a_bUnk) __asm__("fn_7F15F928");
    void Unk7F15FE00();
    void Unk7F15FE04();
    void Unk7F15FE08();
    void Unk7F15FE0C();
    void Unk7F15FE10(void *a_pUnk);
    TINT Unk7F15FE18();
    void Unk7F15FE20();
    TBOOL Unk7F15FE24();
    void Unk7F15FE50();

    TUINT32 m_uiUnk00;
    TUINT8 m_aUnk04[0x10];
    TUINT32 m_uiUnk14;
    TUINT8 m_aUnk18[0x8];
    void *m_pUnk20;
};

TUINT32 TUnk7F15DDE0::Unk7F15F584() const { return m_uiUnk00; }

TBOOL TUnk7F15DDE0::Unk7F15FBAC() const
{
    TBOOL bSet = TTRUE;
    if (!(m_uiUnk14 & 0x2))
        bSet = TFALSE;
    return bSet;
}

void TUnk7F15DDE0::Unk7F15F900()
{
    Unk7F15F928(m_pUnk20, TFALSE);
}

void TUnk7F15DDE0::Unk7F15FE00() {}
void TUnk7F15DDE0::Unk7F15FE04() {}
void TUnk7F15DDE0::Unk7F15FE08() {}
void TUnk7F15DDE0::Unk7F15FE0C() {}
void TUnk7F15DDE0::Unk7F15FE10(void *a_pUnk) { m_pUnk20 = a_pUnk; }
TINT TUnk7F15DDE0::Unk7F15FE18() { return 0; }
void TUnk7F15DDE0::Unk7F15FE20() {}
TBOOL TUnk7F15DDE0::Unk7F15FE24() { return TFALSE; }
void TUnk7F15DDE0::Unk7F15FE50() {}

T2GenericDList::Node *T2GenericDList::Unk7F15FD98() const { return m_oRoot.m_pPrev; }

struct TUnk7F15DDE0PoolObject {
    TUINT8 m_aUnk[0x1c];
};

class TUnk7F15DDE0Pool : public T2GenericObjectPool {
public:
    void *Unk7F15FE88(TUINT a_uiSize) __asm__("fn_7F15FE88");
    void *Unk7F15FEA8(TUINT a_uiSize, TUINT a_uiAlignment) __asm__("fn_7F15FEA8");
    void Unk7F15FEB0(void *a_pMem) __asm__("fn_7F15FEB0");
    TBOOL Unk7F15FED0(TUINT a_uiSize) const __asm__("fn_7F15FED0");
    void *Unk7F15FEE8(TUINT a_uiSize) __asm__("fn_7F15FEE8");
    void *Unk7F15FF30(TUINT a_uiSize, TUINT a_uiAlignment) __asm__("fn_7F15FF30");
    TUINT Unk7F15FF38() const __asm__("fn_7F15FF38");
    TUINT Unk7F15FF60() const __asm__("fn_7F15FF60");
    TBOOL Unk7F15FF68(const void *a_pAddress) const __asm__("fn_7F15FF68");

    TBOOL HasFreeObjects() const
    {
        TBOOL bSet = TTRUE;
        if (m_pHead == TNULL)
            bSet = TFALSE;
        return bSet;
    }

    TUINT8 m_aPad08[8];
    TUnk7F15DDE0PoolObject m_aObjects[5];
};

void *TUnk7F15DDE0Pool::Unk7F15FE88(TUINT a_uiSize)
{
    return GetObject();
}

void *TUnk7F15DDE0Pool::Unk7F15FEA8(TUINT a_uiSize, TUINT a_uiAlignment)
{
    return TNULL;
}

void TUnk7F15DDE0Pool::Unk7F15FEB0(void *a_pMem)
{
    ReturnObject((UnusedObject *)a_pMem);
}

TBOOL TUnk7F15DDE0Pool::Unk7F15FED0(TUINT a_uiSize) const
{
    return m_pHead != TNULL;
}

void *TUnk7F15DDE0Pool::Unk7F15FEE8(TUINT a_uiSize)
{
    if (HasFreeObjects())
        return GetObject();
    return TNULL;
}

void *TUnk7F15DDE0Pool::Unk7F15FF30(TUINT a_uiSize, TUINT a_uiAlignment)
{
    return TNULL;
}

TUINT TUnk7F15DDE0Pool::Unk7F15FF38() const
{
    return (5 - GetNumFreeObjects()) * sizeof(TUnk7F15DDE0PoolObject);
}

TUINT TUnk7F15DDE0Pool::Unk7F15FF60() const
{
    return 5 * sizeof(TUnk7F15DDE0PoolObject);
}

TBOOL TUnk7F15DDE0Pool::Unk7F15FF68(const void *a_pAddress) const
{
    return (TUINT)a_pAddress >= (TUINT)m_aObjects &&
           (TUINT)a_pAddress < (TUINT)m_aObjects + sizeof(m_aObjects);
}
