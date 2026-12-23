#ifndef GAME_AANIMATIONPOSELIST_H
#define GAME_AANIMATIONPOSELIST_H

#include "toshi/TString8.h"

class TSkeleton;
class TTRB;

// A pose: the animations that a skeleton plays together (0xC bytes, in the
// data files; OpenToshi's AAnimationPose).
class AAnimationPose {
public:
    struct Component {
        TFLOAT m_fWeight;           // 0x0
        TFLOAT m_fSpeed;            // 0x4
        TFLOAT m_fTime;             // 0x8
        TINT m_iSequence;           // 0xC: below 0 it ends the pose
        const TCHAR *m_szSequence;  // 0x10
    };

    Component *m_pComponents; // 0x0
    TINT m_iNumComponents;    // 0x4
    TINT m_iPoseID;           // 0x8
};

// The poses of an entity type by their ID (0x114 bytes; OpenToshi's). Code in
// game/AAnimationPose.cpp.
class AAnimationPoseList {
public:
    enum { MAX_POSES = 64 };

    // The poses in the type's file.
    struct TRBInfo {
        TINT m_iNumPoses;         // 0x0
        AAnimationPose *m_pPoses; // 0x4
    };

    AAnimationPoseList(const TCHAR *a_szName);
    ~AAnimationPoseList();

    void Load();
    void Unload();
    void CreatePoseHash();
    // Finds the sequences of the poses' animations in a skeleton.
    void PatchSeqIDs(TSkeleton *a_pSkeleton);

    const TString8 &GetName() const { return m_strName; }
    AAnimationPose *GetPose(TINT a_iPose) const TSTRIPPED;

    TRBInfo *m_pTRBInfo;                  // 0x0
    TTRB *m_pTRB;                         // 0x4
    TString8 m_strName;                   // 0x8
    AAnimationPose *m_apPoses[MAX_POSES]; // 0x14
};

inline AAnimationPose *AAnimationPoseList::GetPose(TINT a_iPose) const { return m_apPoses[a_iPose]; }

#endif
