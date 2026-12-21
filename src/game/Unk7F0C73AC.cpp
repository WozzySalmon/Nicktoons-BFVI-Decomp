// Stub written by tools/gen_class_stubs.py: only the registration of
// class AInvisibleEntity: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/T2DList.h"

class ABaseEntity {
public:
    static TClass ms_oClass;
};

class AInvisibleEntity {
    TDECLARE_CLASS();

public:
    void *Unk7F0C9A40();

private:
    TUINT8 m_aUnk90[0x90];
    void *m_pUnk90;
    TUINT8 m_aUnk94[0x8];
};

TDEFINE_CLASS_NORUNTIME(AInvisibleEntity, ABaseEntity, 0x0, 1);

class TUnk7F0C73AC0;
class TUnk7F0C73AC1;

template <>
void T2DList<TUnk7F0C73AC0>::Unk7F05EC1C()
{
    T2GenericDList::Clear();
}

template <>
void T2DList<TUnk7F0C73AC1>::Unk7F05EC1C()
{
    T2GenericDList::Clear();
}

template <>
TBOOL T2DList<TUnk7F0C73AC0>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <>
T2DList<TUnk7F0C73AC0>::Iterator::Iterator(const T2DList *a_pList)
    : m_pNode(a_pList->m_oRoot.m_pNext)
{
}

template <>
TBOOL T2DList<TUnk7F0C73AC1>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <>
T2DList<TUnk7F0C73AC1>::Iterator::Iterator(const T2DList *a_pList)
    : m_pNode(a_pList->m_oRoot.m_pNext)
{
}

void *AInvisibleEntity::Unk7F0C9A40()
{
    return m_pUnk90;
}
