#ifndef TOSHI_TMODELANIMINTERFACE_H
#define TOSHI_TMODELANIMINTERFACE_H

#include "toshi/Defines.h"

class AAnimationPose;
class TAnimation;
class TSkeletonInstance;

class TModelAnimInterface {
public:
    TModelAnimInterface();
    ~TModelAnimInterface();

    TINT GetAnimID(const TCHAR *a_szName);
    TAnimation *AddAnim(TINT16 a_iSequence, TFLOAT a_fTime, TFLOAT a_fBlendIn, TFLOAT a_fBlendOut);
    void StopAnim(TINT16 a_iSequence, TFLOAT a_fTime);
    // The animation that plays this sequence, or TNULL.
    TAnimation *GetAnimation(TINT16 a_iSequence);
    // Has it ended?
    TBOOL IsAnimationFinished(TINT16 a_iSequence);
    // Blends out what is playing.
    void StopAllAnims(TFLOAT a_fTime);
    // Plays a pose (OpenToshi's SetPose), or none.
    void SetPose(AAnimationPose *a_pPose, TFLOAT a_fBlendTime, TFLOAT a_fSpeed);
    void SetInvalidPose();
    // How long an animation or a pose is.
    TFLOAT GetAnimationLength(TINT16 a_iSequence);
    TFLOAT GetPoseLength(AAnimationPose *a_pPose);
    void SetSkeletonInstance(TSkeletonInstance *a_pSkeleton);

    // How many animations it is playing.
    TINT GetAnimationCount() const TSTRIPPED;

    TSkeletonInstance *m_pSkeleton; // 0x0
};

#endif
