// AVortexLookAt, a place that the vortex monster looks at.
#include <new>
#include "game/AEntityParams.h"
#include "game/AInvisibleEntity.h"
#include "game/TUnk7F0CB7D4.h"

class AVortexLookAt : public AInvisibleEntity, public TUnk7F0CB7D4 {
    TDECLARE_CLASS();

public:
    AVortexLookAt();
    virtual ~AVortexLookAt();

    virtual void ProcessParams(AEntityParams *a_pParams);

    TINT m_iUnkB0; // 0xB0
    TINT m_iUnkB4; // 0xB4
};

TDEFINE_CLASS(AVortexLookAt, AInvisibleEntity, 0x10000, 16);

AVortexLookAt::AVortexLookAt() : m_iUnkB0(-1), m_iUnkB4(-1) {}

AVortexLookAt::~AVortexLookAt() {}

void AVortexLookAt::ProcessParams(AEntityParams *a_pParams)
{
    AInvisibleEntity::ProcessParams(a_pParams);
    TUnk7F0CB7D4::ProcessParams(a_pParams);
    m_iUnkB0 = a_pParams->m_pPairs->m_iUnk0;
    m_iUnkB4 = a_pParams->m_pPairs->m_iUnk4;
}
