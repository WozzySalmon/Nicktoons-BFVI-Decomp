#ifndef TOSHI_TMODELANIMINTERFACE_H
#define TOSHI_TMODELANIMINTERFACE_H

#include "toshi/Defines.h"

class AAnimationPose;
class TAnimation;
class TSkeletonInstance;

class TModelAnimInterface {
public:
    TModelAnimInterface() __asm__("fn_7F0285E0");
    ~TModelAnimInterface();

    TINT Unk7F028700(const TCHAR *a_szName) __asm__("fn_7F028700");
    TAnimation *Unk7F028614(TINT16 a_iSequence, TFLOAT a_fTime, TFLOAT a_fBlendIn, TFLOAT a_fUnk) __asm__("fn_7F028614");
    void Unk7F028674(TINT16 a_iSequence, TFLOAT a_fTime) __asm__("fn_7F028674");
    // The animation that plays this sequence, or TNULL.
    TAnimation *Unk7F0286CC(TINT16 a_iSequence) __asm__("fn_7F0286CC");
    // Has it ended?
    TBOOL Unk7F028888(TINT16 a_iSequence) __asm__("fn_7F028888");
    // Blends out what is playing.
    void Unk7F02885C(TFLOAT a_fTime) __asm__("fn_7F02885C");
    // Plays a pose (OpenToshi's SetPose), or none.
    void Unk7F028748(AAnimationPose *a_pPose, TFLOAT a_fBlendTime, TFLOAT a_fSpeed) __asm__("fn_7F028748");
    void Unk7F028814() __asm__("fn_7F028814");
    // How long an animation or a pose is.
    TFLOAT Unk7F0288DC(TINT16 a_iSequence) __asm__("fn_7F0288DC");
    TFLOAT Unk7F028910(AAnimationPose *a_pPose) __asm__("fn_7F028910");
    void Unk7F028740(TSkeletonInstance *a_pSkeleton) __asm__("fn_7F028740");

    // How many animations it is playing.
    TINT GetAnimationCount() const TSTRIPPED;

    TSkeletonInstance *m_pSkeleton; // 0x0
};

#endif
