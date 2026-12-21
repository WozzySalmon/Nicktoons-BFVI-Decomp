// Seeded unit game/Unk7F1462A8.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"
#include "toshi/T2DList.h"
#include "toshi/T2Vector.h"
#include "toshi/TVector4.h"

class TUnk7F1462A8 {
public:
    TUINT32 Unk7F147654() const;
    void Unk7F146AAC();
    void Unk7F146AB0();
    void Unk7F146AB4(TVector4 *a_pPosition, TINT a_iState);
    TUINT32 m_uiUnk00;
    TUINT32 m_uiUnk04;
};

TUINT32 TUnk7F1462A8::Unk7F147654() const { return m_uiUnk04; }

void TUnk7F1462A8::Unk7F146AAC() {}

void TUnk7F1462A8::Unk7F146AB0() {}

void TUnk7F1462A8::Unk7F146AB4(TVector4 *a_pPosition, TINT a_iState) {}

class TUnk7F1476D4 {
public:
    void Unk7F148DEC();
    TBOOL Unk7F147758(void *a_p0, void *a_p1, void *a_p2);
};

void TUnk7F1476D4::Unk7F148DEC() {}

TBOOL TUnk7F1476D4::Unk7F147758(void *a_p0, void *a_p1, void *a_p2)
{
    return TFALSE;
}

class TUnk7F148E00 {
public:
    void Unk7F149EE0();
    void *Unk7F148DF0() const;
    void *m_pUnk00;
};

void TUnk7F148E00::Unk7F149EE0() {}

void *TUnk7F148E00::Unk7F148DF0() const { return m_pUnk00; }

class TUnk7F14BF1C {
public:
    void Unk7F14D1D8(TBOOL a_bUnk);
};

void TUnk7F14BF1C::Unk7F14D1D8(TBOOL a_bUnk) {}

class TUnk7F1462A8Item : public T2DList<TUnk7F1462A8Item>::Node {};

template <>
T2DList<TUnk7F1462A8Item>::Iterator T2DList<TUnk7F1462A8Item>::Unk7F1BD934(TUnk7F1462A8Item *a_pItem) const
{
    return Iterator(a_pItem);
}

class TUnk7F148DF8Item {
public:
    TUINT32 m_uiUnk00;
    TUINT32 m_uiUnk04;
};

template <>
TINT T2Vector<TUnk7F148DF8Item, 8>::Size() const
{
    return m_iNumElements;
}
