#ifndef TOSHI_TMODELANIMINTERFACE_H
#define TOSHI_TMODELANIMINTERFACE_H

#include "toshi/Defines.h"

class TSkeletonInstance;

class TModelAnimInterface {
public:
    TINT Unk7F028700(const TCHAR *a_szName) __asm__("fn_7F028700");
    void Unk7F028740(TSkeletonInstance *a_pSkeleton) __asm__("fn_7F028740");

    TSkeletonInstance *m_pSkeleton; // 0x0
};

#endif
