#ifndef GAME_AANIMATIONPOSEFACTORY_H
#define GAME_AANIMATIONPOSEFACTORY_H

#include "game/TUnkSingletonBase.h"
#include "toshi/TStack.h"

class AAnimationPoseList;
class AModel;

// The pose lists of the entity types (0x20C bytes; OpenToshi's), kept in
// lbl_80135120. Code in game/AAnimationPose.cpp.
class AAnimationPoseFactory : public TUnkSingletonBase<AAnimationPoseFactory> {
public:
    struct PoseList {
        AModel *m_pModel;                // 0x0
        AAnimationPoseList *m_pPoseList; // 0x4
        TBOOL m_bSeqIDsPatched;          // 0x8: with the model's skeleton
    };

    AAnimationPoseFactory();
    virtual ~AAnimationPoseFactory();

    // The pose list of a type; it is made and loaded the first time.
    AAnimationPoseList *GetPoseList(const TCHAR *a_szName, AModel *a_pModel);
    void Update();

    static AAnimationPoseFactory *ms_pSingleton __asm__("lbl_80135120");

    TStack<PoseList *, 128> m_oPoseLists; // 0x4
};

#endif
