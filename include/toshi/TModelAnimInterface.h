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

    TINT Unk7F028700(const TCHAR *a_szName);
    TAnimation *Unk7F028614(TINT16 a_iSequence, TFLOAT a_fTime, TFLOAT a_fBlendIn, TFLOAT a_fUnk);
    void Unk7F028674(TINT16 a_iSequence, TFLOAT a_fTime);
    // The animation that plays this sequence, or TNULL.
    TAnimation *Unk7F0286CC(TINT16 a_iSequence);
    // Has it ended?
    TBOOL Unk7F028888(TINT16 a_iSequence);
    // Blends out what is playing.
    void Unk7F02885C(TFLOAT a_fTime);
    // Plays a pose (OpenToshi's SetPose), or none.
    void Unk7F028748(AAnimationPose *a_pPose, TFLOAT a_fBlendTime, TFLOAT a_fSpeed);
    void Unk7F028814();
    // How long an animation or a pose is.
    TFLOAT Unk7F0288DC(TINT16 a_iSequence);
    TFLOAT Unk7F028910(AAnimationPose *a_pPose);
    void Unk7F028740(TSkeletonInstance *a_pSkeleton);

    // How many animations it is playing.
    TINT GetAnimationCount() const TSTRIPPED;

    TSkeletonInstance *m_pSkeleton; // 0x0
};

#endif
