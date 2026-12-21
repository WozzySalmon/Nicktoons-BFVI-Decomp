// Seeded unit game/Unk7F10D2DC.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/T2DList.h"

class APlayerEntity;

class TUnk7F10E30CEntry : public T2DList<TUnk7F10E30CEntry>::Node {
public:
    TUINT8 m_aUnk08[0x128];
};

class TUnk7F10D2DC {
public:
    APlayerEntity *Unk7F10E400(TINT a_iIndex);
    void Unk7F10EBF4();

    TUINT8 m_aUnk00[4];
    T2DynamicVector<TUnk7F10E30CEntry *> m_vec04;
    T2DList<TUnk7F10E30CEntry> m_oList1C;
    T2DynamicVector<APlayerEntity *> m_vec24;
    TINT m_iUnk3C;
    TFLOAT m_fUnk40;
    TFLOAT m_fUnk44;
    TINT m_iUnk48;
    TINT m_iUnk4C;
    TINT m_iUnk50;
};

APlayerEntity *TUnk7F10D2DC::Unk7F10E400(TINT a_iIndex)
{
    return m_vec24.At(a_iIndex);
}

void TUnk7F10D2DC::Unk7F10EBF4()
{
    m_iUnk50 = !m_iUnk50;
}

template <>
TUINT T2DList<TUnk7F10E30CEntry>::Size() const
{
    return T2GenericDList::UnkSizeSList();
}

template void T2DynamicVector<TUnk7F10E30CEntry *>::Clear();
template void T2DynamicVector<APlayerEntity *>::Clear();
template void T2DynamicVector<TUnk7F10E30CEntry *>::PopBack();
template TUnk7F10E30CEntry *&T2DynamicVector<TUnk7F10E30CEntry *>::Back();
template void T2DList<TUnk7F10E30CEntry>::PushBack(TUnk7F10E30CEntry *);
template T2DynamicVector<TUnk7F10E30CEntry *>::Iterator T2DynamicVector<TUnk7F10E30CEntry *>::Begin();
template T2DynamicVector<TUnk7F10E30CEntry *>::Iterator T2DynamicVector<TUnk7F10E30CEntry *>::End();
template T2DynamicVector<APlayerEntity *>::Iterator T2DynamicVector<APlayerEntity *>::Begin();
template T2DynamicVector<APlayerEntity *>::Iterator T2DynamicVector<APlayerEntity *>::End();
