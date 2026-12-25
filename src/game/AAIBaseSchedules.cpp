// Registers class AAIBaseSchedules.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TScheduleTask.h"
#include "toshi/TScheduleEntry.h"
#include "toshi/TScheduleTable.h"

class AAIBaseSchedules : public TObject {
    TDECLARE_CLASS();

public:
    // Named after the schedules' own names ("BASE_Idle"...).
    static const TScheduleTask ms_aIdle[];
    static const TScheduleTask ms_aFidget[];
    static const TScheduleTask ms_aPatrol[];
    static const TScheduleTask ms_aRecoil[];
    static const TScheduleTask ms_aAttack[];
    static const TScheduleTask ms_aBlock[];
    static const TScheduleTask ms_aGotoLeader[];
    static const TScheduleTask ms_aGotoGoal[];
    static const TScheduleTask ms_aFlee[];
    static const TScheduleTask ms_aDeath[];
};

TClass *AAIBaseSchedules::GetClass() const { return &ms_oClass; }
TObject *AAIBaseSchedules::CreateTObject() { return (TObject *)new AAIBaseSchedules(); }
TObject *AAIBaseSchedules::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAIBaseSchedules(); }
extern TScheduleTable<10> g_oBaseSchedules;

// Each schedule's tasks: the task's number and its time (-1: no limit).
const TScheduleTask AAIBaseSchedules::ms_aIdle[] = { { 13, 0.3f } };
const TScheduleTask AAIBaseSchedules::ms_aFidget[] = { { 15, -1.0f } };
const TScheduleTask AAIBaseSchedules::ms_aPatrol[] = { { 0, 0.0f }, { 4, 2.0f }, { 13, 2.3f } };
const TScheduleTask AAIBaseSchedules::ms_aRecoil[] = { { 5, 0.0f }, { 6, -1.0f }, { 7, 0.5f } };
const TScheduleTask AAIBaseSchedules::ms_aAttack[] = { { 10, 0.0f }, { 8, -1.0f }, { 9, 0.05f }, { 11, -1.0f }, { 12, -1.0f } };
const TScheduleTask AAIBaseSchedules::ms_aBlock[] = { { 5, 0.0f }, { 16, -1.0f } };
const TScheduleTask AAIBaseSchedules::ms_aGotoLeader[] = { { 1, -1.0f } };
const TScheduleTask AAIBaseSchedules::ms_aGotoGoal[] = { { 4, 2.5f } };
const TScheduleTask AAIBaseSchedules::ms_aFlee[] = { { 2, 3.0f }, { 12, 0.5f } };
const TScheduleTask AAIBaseSchedules::ms_aDeath[] = { { 5, 0.0f }, { 17, -1.0f } };

void AAIBaseSchedules::InitialiseClass()
{
    g_oBaseSchedules.m_iBase = 1;
    g_oBaseSchedules.m_aEntries[1 - g_oBaseSchedules.m_iBase].Set(1, ms_aIdle, 1, 0, "BASE_Idle");
    g_oBaseSchedules.m_aEntries[2 - g_oBaseSchedules.m_iBase].Set(2, ms_aFidget, 1, 0, "BASE_Fidget");
    g_oBaseSchedules.m_aEntries[3 - g_oBaseSchedules.m_iBase].Set(3, ms_aPatrol, 3, 1, "BASE_Patrol");
    g_oBaseSchedules.m_aEntries[4 - g_oBaseSchedules.m_iBase].Set(4, ms_aRecoil, 3, 4, "BASE_Recoil");
    g_oBaseSchedules.m_aEntries[5 - g_oBaseSchedules.m_iBase].Set(5, ms_aAttack, 5, 2, "BASE_Attack");
    g_oBaseSchedules.m_aEntries[6 - g_oBaseSchedules.m_iBase].Set(6, ms_aBlock, 2, 5, "BASE_Block");
    g_oBaseSchedules.m_aEntries[7 - g_oBaseSchedules.m_iBase].Set(7, ms_aGotoLeader, 1, 1, "BASE_GotoLeader");
    g_oBaseSchedules.m_aEntries[8 - g_oBaseSchedules.m_iBase].Set(8, ms_aGotoGoal, 1, 1, "BASE_GotoGoal");
    g_oBaseSchedules.m_aEntries[9 - g_oBaseSchedules.m_iBase].Set(9, ms_aFlee, 2, 1, "BASE_Flee");
    g_oBaseSchedules.m_aEntries[10 - g_oBaseSchedules.m_iBase].Set(10, ms_aDeath, 2, 6, "BASE_Death");
}

void AAIBaseSchedules::DeinitialiseClass() {}
TClass AAIBaseSchedules::ms_oClass("AAIBaseSchedules", &TObject::ms_oClass, AAIBaseSchedules::CreateTObject, AAIBaseSchedules::CreateTObjectInPlace,
                       AAIBaseSchedules::InitialiseClass, AAIBaseSchedules::DeinitialiseClass, 0x10000,
                       sizeof(AAIBaseSchedules), 4);

TScheduleTable<10> g_oBaseSchedules;
