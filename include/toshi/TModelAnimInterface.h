#ifndef TOSHI_TMODELANIMINTERFACE_H
#define TOSHI_TMODELANIMINTERFACE_H

#include "toshi/Defines.h"

class TAnimation;
class TSkeletonInstance;

class TModelAnimInterface {
public:
    TINT Unk7F028700(const TCHAR *a_szName) __asm__("fn_7F028700");
    TAnimation *Unk7F028614(TINT16 a_iSequence, TFLOAT a_fTime, TFLOAT a_fBlendIn, TFLOAT a_fUnk) __asm__("fn_7F028614");
    void Unk7F028674(TINT16 a_iSequence, TFLOAT a_fTime) __asm__("fn_7F028674");
    // The animation that plays this sequence, or TNULL.
    TAnimation *Unk7F0286CC(TINT16 a_iSequence) __asm__("fn_7F0286CC");
    // Blends out what is playing.
    void Unk7F02885C(TFLOAT a_fTime) __asm__("fn_7F02885C");
    void Unk7F028740(TSkeletonInstance *a_pSkeleton) __asm__("fn_7F028740");

    TSkeletonInstance *m_pSkeleton; // 0x0
};

#endif
