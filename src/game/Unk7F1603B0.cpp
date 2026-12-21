// Seeded unit game/Unk7F1603B0.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/Defines.h"
#include "toshi/T2Map.h"

class TUnk7F1603B0 {
public:
    TUINT32 Unk7F161A20() const __asm__("fn_7F161A20");
    TUINT32 m_uiUnk00;
};

TUINT32 TUnk7F1603B0::Unk7F161A20() const { return m_uiUnk00; }

struct TScheduleTask {
    TINT m_iTask;
    TFLOAT m_fTime;
};

struct TScheduleEntry {
    const TScheduleTask *m_pTasks;
    TINT m_iNumTasks;
    TINT m_iUnk8;
    const TCHAR *m_pName;

    void Set(TINT a_iId, const TScheduleTask *a_pTasks, TINT a_iNumTasks, TINT a_iUnk8, const TCHAR *a_pName) __asm__("fn_7F161D44");
};

class TScheduleTable {
public:
    TINT m_iBase;
    TScheduleEntry m_aEntries[10];

    TScheduleEntry *Get(TINT a_iId) { return m_aEntries + (a_iId - m_iBase); }
};

TScheduleTable s_aSchedules __asm__("lbl_800CF9EC");

class AAIScheduleManager {
public:
    TINT m_iTask;      // 0x00
    void *m_pList;     // 0x04
    TINT m_eSchedule;  // 0x08
    TFLOAT m_fTime;    // 0x0C
};

struct AAIScheduleComparator {
    static TINT Compare(TINT a_iA, TINT a_iB) { return a_iA - a_iB; }
};

template <class T, TINT MaxSize>
struct AAIScheduleInterruptList {
    TINT Size() const;

    TINT m_iNumElements;
    T m_aItems[MaxSize];
};

class AAISchedule {
public:
    struct CustomInterrupt {
        const TINT *m_pSchedules;
        TINT m_iNumSchedules;
    };

    typedef AAIScheduleInterruptList<CustomInterrupt, 10> CustomInterruptList;
    typedef T2Map<TINT, CustomInterruptList, AAIScheduleComparator> CustomInterruptMap;

    TScheduleEntry *TranslateSchedule(TINT a_iSchedule);
    void OverrideTaskTime(TFLOAT a_fTime);
    TINT GetActiveSchedule() const;

    TUINT32 m_uiUnk00;                       // 0x00
    TUINT32 m_uiUnk04;                       // 0x04
    TUINT32 m_uiUnk08;                       // 0x08
    AAIScheduleManager *m_pScheduleManager;  // 0x0C
    TBOOL m_bScheduleActive;                 // 0x10
    void *m_pBehaviour;                      // 0x14
    void *m_pNavigator;                      // 0x18
    TFLOAT m_fTaskTimeOverride;              // 0x1C
    TFLOAT m_fGotoAttackTimer;               // 0x20
    CustomInterruptMap m_oCustomInterrupts;  // 0x24
    void *m_pGroundGoalJob;                  // 0x3C
};

typedef AAISchedule::CustomInterruptMap InterruptMap;
typedef InterruptMap::Tree InterruptTree;
typedef AAISchedule::CustomInterruptList InterruptList;

template <> InterruptTree::~T2RedBlackTree();
template <> InterruptMap::~T2Map();
template <> InterruptMap::Iterator InterruptMap::End();
template <> TINT InterruptList::Size() const;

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
