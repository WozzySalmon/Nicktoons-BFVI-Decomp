#ifndef GAME_AVORTEXLOOKAT_H
#define GAME_AVORTEXLOOKAT_H

#include "game/AInvisibleEntity.h"
#include "game/TUnk7F0CB7D4.h"

// A place that the vortex monster looks at while it is at a point of its path
// (0xC0 bytes). Code in game/AVortexLookAt.cpp.
class AVortexLookAt : public AInvisibleEntity, public TUnk7F0CB7D4 {
    TDECLARE_CLASS();

public:
    AVortexLookAt();
    virtual ~AVortexLookAt();

    virtual void ProcessParams(AEntityParams *a_pParams);

    TINT m_iPath;  // 0xB0: the path's number, or -1
    TINT m_iPoint; // 0xB4: the point's, or -1
};

#endif
