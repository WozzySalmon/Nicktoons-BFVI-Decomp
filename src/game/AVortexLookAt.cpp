// AVortexLookAt, a place that the vortex monster looks at.
#include <new>
#include "game/AEntityParams.h"
#include "game/AVortexLookAt.h"

TDEFINE_CLASS(AVortexLookAt, AInvisibleEntity, 0x10000, 16);

AVortexLookAt::AVortexLookAt() : m_iPath(-1), m_iPoint(-1) {}

AVortexLookAt::~AVortexLookAt() {}

void AVortexLookAt::ProcessParams(AEntityParams *a_pParams)
{
    AInvisibleEntity::ProcessParams(a_pParams);
    ATriggerUtil::ProcessParams(a_pParams);
    m_iPath = a_pParams->m_pPairs->m_iPath;
    m_iPoint = a_pParams->m_pPairs->m_iPoint;
}
