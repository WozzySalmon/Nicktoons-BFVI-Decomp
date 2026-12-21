// Seeded unit game/Unk7F0CF19C.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/Defines.h"
#include "toshi/T2DList.h"

class TUnk7F0CF19C {
public:
    TUINT32 Unk7F0D26D4() const __asm__("fn_7F0D26D4");
    void Unk7F0CF250();
    void Unk7F0D17C0(TINT a_iUnk);
    void Unk7F0D2794(void *a_pUnk1, void *a_pUnk2, TINT a_iUnk3, TINT a_iUnk4);
    static void Unk7F0D278C(void *a_pUnk);
    void Unk7F15EF00(TFLOAT a_f) __asm__("fn_7F15EF00");
    void Unk7F0CF3C8(TFLOAT a_f);
    TINT Unk7F0D2B04();
    void *Unk7F0D2B0C();
    TINT Unk7F0D2B14();
    TINT Unk7F0D2B1C();

    TUINT32 m_uiUnk00;
    TUINT8 m_aUnk04[0xD8];
    TINT m_iUnkDC;
};

extern void *lbl_8013555C __asm__("lbl_8013555C");
extern void *lbl_80136950 __asm__("lbl_80136950");

class TUnk7F0AEBDCNode : public T2DList<TUnk7F0AEBDCNode>::Node {
public:
    void *m_pUnk08; // 0x8
    TINT m_iUnk0C;  // 0xC
    TFLOAT m_fUnk10; // 0x10
};

class AEnemyBehaviourTask : public T2DList<AEnemyBehaviourTask>::Node {
public:
    TINT m_iUnk08; // 0x8
    TINT m_iUnk0C; // 0xC
};

TUINT32 TUnk7F0CF19C::Unk7F0D26D4() const { return m_uiUnk00; }

void TUnk7F0CF19C::Unk7F0CF250()
{
}

void TUnk7F0CF19C::Unk7F0D17C0(TINT a_iUnk)
{
    m_iUnkDC = a_iUnk;
}

void TUnk7F0CF19C::Unk7F0D2794(void *a_pUnk1, void *a_pUnk2, TINT a_iUnk3, TINT a_iUnk4)
{
}

void TUnk7F0CF19C::Unk7F0D278C(void *a_pUnk)
{
    lbl_8013555C = a_pUnk;
}

void TUnk7F0CF19C::Unk7F0CF3C8(TFLOAT a_f)
{
    Unk7F15EF00(a_f);
}

TINT TUnk7F0CF19C::Unk7F0D2B04()
{
    return 0;
}

void *TUnk7F0CF19C::Unk7F0D2B0C()
{
    return lbl_80136950;
}

TINT TUnk7F0CF19C::Unk7F0D2B14()
{
    return 5;
}

TINT TUnk7F0CF19C::Unk7F0D2B1C()
{
    return 0;
}

template <>
TBOOL T2DList<TUnk7F0AEBDCNode>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <>
TBOOL T2DList<AEnemyBehaviourTask>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <>
T2DList<TUnk7F0AEBDCNode>::Iterator T2DList<TUnk7F0AEBDCNode>::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

template <>
T2DList<TUnk7F0AEBDCNode>::Iterator T2DList<TUnk7F0AEBDCNode>::RBegin() const
{
    return Iterator(m_oRoot.m_pPrev);
}

template <>
T2DList<AEnemyBehaviourTask>::Iterator T2DList<AEnemyBehaviourTask>::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

template <>
T2DList<TUnk7F0AEBDCNode>::Iterator T2DList<TUnk7F0AEBDCNode>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}

template <>
T2DList<TUnk7F0AEBDCNode>::Iterator T2DList<TUnk7F0AEBDCNode>::REnd() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}

template <>
TUnk7F0AEBDCNode *T2DList<TUnk7F0AEBDCNode>::Front() const
{
    return static_cast<TUnk7F0AEBDCNode *>(m_oRoot.m_pNext);
}

template <>
AEnemyBehaviourTask *T2DList<AEnemyBehaviourTask>::Back() const
{
    return static_cast<AEnemyBehaviourTask *>(m_oRoot.m_pPrev);
}

template <>
AEnemyBehaviourTask *T2DList<AEnemyBehaviourTask>::Front() const
{
    return static_cast<AEnemyBehaviourTask *>(m_oRoot.m_pNext);
}

template <>
T2DList<AEnemyBehaviourTask>::Iterator T2DList<AEnemyBehaviourTask>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}
