// Unit 0x7F1537D0-0x7F153938: AAIWaypoint, as in OpenToshi.
#include <new>
#include "toshi/TMemory.h"
#include "game/AAIWaypoint.h"

T2DList<AAIWaypoint> AAIWaypoint::sm_FreeList;

AAIWaypoint::AAIWaypoint()
    : m_fRadius(0.0f), m_pNode(TNULL), m_vPosition(TVector4::VEC_ZERO), m_uiFlags(0)
{
}

AAIWaypoint::~AAIWaypoint()
{
}

void AAIWaypoint::FillFreeList()
{
    for (TINT i = 0; i < 64; i++)
        sm_FreeList.PushBack(new AAIWaypoint());
}
