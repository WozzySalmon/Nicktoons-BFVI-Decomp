// Decompiled unit game/Unk7F15DDE0.cpp.

#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/Defines.h"
#include "toshi/T2DList.h"
#include "toshi/T2ObjectPool.h"
#include "toshi/TVector4.h"
#include "toshi/TTRB.h"

class TUnk7F15EB88 {
public:
    virtual ~TUnk7F15EB88();
    TUnk7F15EB88 *Unk7F15ECDC() __asm__("fn_7F15ECDC");
    void Unk7F15EC50(TFLOAT a_fDelta) __asm__("fn_7F15EC50");

    void *m_pObjects;
    TUINT m_uiCount;
};

class TUnk7F005200;

class TUnk7F15EB28 {
public:
    void Unk7F15EB28(TFLOAT a_fDelta) __asm__("fn_7F15EB28");
    void Unk7F15DEC8(const TCHAR *a_szName) __asm__("fn_7F15DEC8");
    void Unk7F15E008() __asm__("fn_7F15E008");
    TUnk7F15EB88 *Unk7F15EAFC(TINT a_iIndex) __asm__("fn_7F15EAFC");

    TUINT32 m_uiUnk00;
    TUnk7F15EB88 *m_apUnk[24];
    TUnk7F005200 *m_pUnk64;
};

TUnk7F15EB88 *TUnk7F15EB28::Unk7F15EAFC(TINT a_iIndex)
{
    return m_apUnk[a_iIndex]->Unk7F15ECDC();
}

class TUnk7F005200 {
public:
    void Unk7F0063A0(TTRB *a_pResource, const TCHAR *a_szName) __asm__("fn_7F0063A0");
};

class TUnk80135080 {
public:
    TUnk7F005200 *Unk7F005464(TINT a_iUnk) __asm__("fn_7F005464");
    void Unk7F005838(TUnk7F005200 *a_pUnk) __asm__("fn_7F005838");
};

extern TUnk80135080 *lbl_80135080 __asm__("lbl_80135080");

void TUnk7F15EB28::Unk7F15E008()
{
    for (TUINT i = 0; i < 24; i++) {
        if (m_apUnk[i]) {
            delete m_apUnk[i];
            m_apUnk[i] = TNULL;
        }
    }
}

void TUnk7F15EB28::Unk7F15EB28(TFLOAT a_fDelta)
{
    for (TUINT i = 0; i < 24; i++) {
        if (m_apUnk[i])
            m_apUnk[i]->Unk7F15EC50(a_fDelta);
    }
}

struct TUnk7F15Entity {
    TUINT8 m_aUnk00[0x40];
    TVector4 m_vPos; // 0x40
    TUINT8 m_aUnk50[0xD0];
    TINT m_iUnk120; // 0x120
};

class TUnk7F0AEBDCNode : public T2DList<TUnk7F0AEBDCNode>::Node {
public:
    void *m_pUnk08; // 0x8
};

struct TUnk7F15DDE0PoolObject {
    TUINT8 m_aUnk[0x1c];
};

class TUnk7F15DDE0Pool : public T2GenericObjectPool {
public:
    virtual void *Malloc(TUINT a_uiSize) __asm__("fn_7F15FE88");
    virtual void *Malloc(TUINT a_uiSize, TUINT a_uiAlignment) __asm__("fn_7F15FEA8");
    virtual void Free(void *a_pMem) __asm__("fn_7F15FEB0");
    virtual TBOOL CanAllocate(TUINT a_uiSize) const __asm__("fn_7F15FED0");
    virtual void *TryMalloc(TUINT a_uiSize) __asm__("fn_7F15FEE8");
    virtual void *TryMalloc(TUINT a_uiSize, TUINT a_uiAlignment) __asm__("fn_7F15FF30");
    virtual TUINT GetUsedSize() const __asm__("fn_7F15FF38");
    virtual TUINT GetCapacity() const __asm__("fn_7F15FF60");
    virtual TBOOL IsAddressInPool(const void *a_pAddress) const __asm__("fn_7F15FF68");
    virtual ~TUnk7F15DDE0Pool();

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

struct TUnk7F15DDE0Base {
    TUINT32 m_uiUnk00; // 0x0
    TUINT32 m_uiUnk04; // 0x4

    virtual void UnkSlot00() = 0;
    virtual void UnkSlot01() = 0;
    virtual void UnkSlot02() = 0;
    virtual void UnkSlot03() = 0;
    virtual void Unk7F15FE08() = 0;
    virtual void Unk7F15FE00() = 0;
    virtual void UnkSlot06() = 0;
    virtual void UnkSlot07() = 0;
    virtual void Unk7F15FE04() = 0;
    virtual void Unk7F15FE0C() = 0;
    virtual void Unk7F15FE10(void *a_pUnk) = 0;
    virtual void UnkSlot11() = 0;
    virtual void UnkSlot12() = 0;
    virtual void UnkSlot13() = 0;
    virtual void Unk7F15EF58(TFLOAT a_fDelta) = 0;
    virtual TINT Unk7F15FE18() = 0;
    virtual void Unk7F15FE20() = 0;
    virtual void UnkSlot17() = 0;
    virtual void UnkSlot18() = 0;
    virtual TBOOL Unk7F15FE24() = 0;
    virtual void UnkSlot20() = 0;
    virtual TFLOAT UnkSlot21() = 0;
    virtual void UnkSlot22() = 0;
    virtual void UnkSlot23() = 0;
    virtual void Unk7F15FE50() = 0;
    virtual void UnkSlot25() = 0;
    virtual void UnkSlot26() = 0;
    virtual void UnkSlot27() = 0;
    virtual TINT Unk7F15F760(TINT a_iType) = 0;
};

class TUnk7F15DDE0 : public TUnk7F15DDE0Base {
public:
    virtual void Unk7F15FE08();
    virtual void Unk7F15FE00();
    virtual void Unk7F15FE04();
    virtual void Unk7F15FE0C();
    virtual void Unk7F15FE10(void *a_pUnk);
    virtual void Unk7F15EF58(TFLOAT a_fDelta) __asm__("fn_7F15EF58");
    virtual TINT Unk7F15FE18();
    virtual void Unk7F15FE20();
    virtual TBOOL Unk7F15FE24();
    virtual void Unk7F15FE50();
    virtual TINT Unk7F15F760(TINT a_iType) __asm__("fn_7F15F760");

    TUINT32 Unk7F15F584() const __asm__("fn_7F15F584");
    TBOOL Unk7F15FBAC() const __asm__("fn_7F15FBAC");
    void Unk7F15F900() __asm__("fn_7F15F900");
    void Unk7F15F928(void *a_pUnk, TBOOL a_bUnk) __asm__("fn_7F15F928");
    void Unk7F15EE3C() __asm__("fn_7F15EE3C");
    void Unk7F15F3F0(TUnk7F0AEBDCNode *a_pNode) __asm__("fn_7F15F3F0");
    void Unk7F15F470() __asm__("fn_7F15F470");
    TBOOL Unk7F15F840(const TVector4 &a_rVec, TFLOAT a_fMin, TFLOAT a_fMax) __asm__("fn_7F15F840");

    TFLOAT m_fUnk0C; // 0xC
    TINT m_iUnk10; // 0x10
    TUINT32 m_uiUnk14; // 0x14
    T2DList<TUnk7F0AEBDCNode> m_oList; // 0x18
    void *m_pUnk20; // 0x20
    TINT m_iUnk24; // 0x24
    TFLOAT m_fUnk28; // 0x28
    TUnk7F15DDE0Pool m_oPool; // 0x30
};

template <>
TBOOL T2DList<TUnk7F0AEBDCNode>::IsEmpty() const;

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

TINT TUnk7F15DDE0::Unk7F15F760(TINT a_iType)
{
    switch (a_iType) {
    case 1:
    case 3:
    case 5:
    case 7:
        return 0;
    case 2:
    case 6:
        return 1;
    case 4:
        return 2;
    default:
        return -1;
    }
}

void *TUnk7F15DDE0Pool::Malloc(TUINT a_uiSize)
{
    return GetObject();
}

void *TUnk7F15DDE0Pool::Malloc(TUINT a_uiSize, TUINT a_uiAlignment)
{
    return TNULL;
}

void TUnk7F15DDE0Pool::Free(void *a_pMem)
{
    ReturnObject((UnusedObject *)a_pMem);
}

TBOOL TUnk7F15DDE0Pool::CanAllocate(TUINT a_uiSize) const
{
    return m_pHead != TNULL;
}

void *TUnk7F15DDE0Pool::TryMalloc(TUINT a_uiSize)
{
    if (HasFreeObjects())
        return GetObject();
    return TNULL;
}

void *TUnk7F15DDE0Pool::TryMalloc(TUINT a_uiSize, TUINT a_uiAlignment)
{
    return TNULL;
}

TUINT TUnk7F15DDE0Pool::GetUsedSize() const
{
    return (5 - GetNumFreeObjects()) * sizeof(TUnk7F15DDE0PoolObject);
}

TUINT TUnk7F15DDE0Pool::GetCapacity() const
{
    return 5 * sizeof(TUnk7F15DDE0PoolObject);
}

TBOOL TUnk7F15DDE0Pool::IsAddressInPool(const void *a_pAddress) const
{
    return (TUINT)a_pAddress >= (TUINT)m_aObjects &&
           (TUINT)a_pAddress < (TUINT)m_aObjects + sizeof(m_aObjects);
}
