// Seeded unit game/Unk7F1603B0.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/Defines.h"
#include "toshi/T2Map.h"
#include "toshi/TScheduleTask.h"
#include "toshi/TScheduleEntry.h"
#include "toshi/TScheduleTable.h"
#include "game/AAISchedule.h"

// AAIBaseSchedules' table (game/Unk7F15FFE8.cpp).
extern TScheduleTable<10> s_aSchedules __asm__("lbl_800CF9EC");

typedef AAISchedule::CustomInterruptMap InterruptMap;
typedef InterruptMap::Tree InterruptTree;
typedef AAISchedule::CustomInterruptList InterruptList;

template <> InterruptTree::~T2RedBlackTree();
template <> InterruptMap::~T2Map();
template <> InterruptMap::Iterator InterruptMap::End();
template <> TINT InterruptList::Size() const;

ACharEntity *AAISchedule::GetCharOwner() const
{
    return (ACharEntity *)m_pOwner;
}

TScheduleEntry *AAISchedule::TranslateSchedule(TINT a_iSchedule)
{
    return s_aSchedules.Get(a_iSchedule);
}

void AAISchedule::OverrideTaskTime(TFLOAT a_fTime)
{
    m_pScheduleManager->m_fTime = -1.0f;
    m_fTaskTimeOverride = a_fTime;
}

TINT AAISchedule::GetActiveSchedule() const
{
    return m_pScheduleManager->m_pList ? m_pScheduleManager->m_eSchedule : -1;
}

template <> InterruptTree::~T2RedBlackTree()
{
}

template <> InterruptMap::~T2Map()
{
}

template <> InterruptMap::Iterator InterruptMap::End()
{
    return Tree::End();
}

template <> TINT InterruptList::Size() const
{
    return m_iNumElements;
}
