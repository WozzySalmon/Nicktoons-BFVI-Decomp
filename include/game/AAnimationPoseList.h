#ifndef GAME_AANIMATIONPOSELIST_H
#define GAME_AANIMATIONPOSELIST_H

#include "toshi/Defines.h"

class AAnimationPose;

// The poses of an entity type by number (OpenToshi's); its size and the rest of
// it are unknown.
class AAnimationPoseList {
public:
    AAnimationPose *GetPose(TINT a_iPose) const TSTRIPPED;

    TUINT8 m_aUnk00[0x14];
    AAnimationPose *m_apPoses[1]; // 0x14
};

inline AAnimationPose *AAnimationPoseList::GetPose(TINT a_iPose) const { return m_apPoses[a_iPose]; }

#endif
