// Stub written by tools/gen_class_stubs.py: only the registration of
// class TTask: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TTask.h"

TDEFINE_CLASS_NORUNTIME(TTask, TObject, 0x10000, 1);

TBOOL TTask::IsActive() const
{
    return (m_State >> 1) & 1;
}

TBOOL TTask::IsDying() const
{
    return (m_State >> 2) & 1;
}

TBOOL TTask::OnCreate()
{
    return TTRUE;
}

TBOOL TTask::OnUpdate(TFLOAT a_fDeltaTime)
{
    return TTRUE;
}

void TTask::OnPreDestroy()
{
}

void TTask::OnDestroy()
{
}

TBOOL TTask::OnChildDying(TTask *a_pChild)
{
    return TTRUE;
}

void TTask::OnChildDied(TClass *a_pClass, TTask *a_pDeletedTask)
{
}

void TTask::OnActivate()
{
}

void TTask::OnDeactivate()
{
}
