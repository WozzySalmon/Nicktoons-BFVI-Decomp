// An animation of GUI elements.
#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F069FD0.h"
#include "game/T2GUIElement.h"

TUnk7F069FD0::TUnk7F069FD0(T2GUIElement *a_pElement)
    : m_bPlaying(TFALSE)
{
    if (a_pElement)
        m_oElements.PushBack(a_pElement);
}

TUnk7F069FD0::~TUnk7F069FD0()
{
    m_oElements.Clear();
}

void TUnk7F069FD0::AddElement(T2GUIElement *a_pElement)
{
    if (a_pElement) {
        if (m_oElements.End() == m_oElements.Find(a_pElement))
            m_oElements.PushBack(a_pElement);
    }
}

T2GUIElement *TUnk7F069FD0::GetElement(TINT a_iIndex)
{
    if (m_oElements.Size() == 0)
        return TNULL;
    return m_oElements.At(a_iIndex);
}

void TUnk7F069FD0::RemoveElement(T2GUIElement *a_pElement)
{
    T2Vector<T2GUIElement *, 10>::Iterator it = m_oElements.Find(a_pElement);
    if (it != m_oElements.End())
        m_oElements.Erase(T2Vector<T2GUIElement *, 10>::Iterator(it));
}
