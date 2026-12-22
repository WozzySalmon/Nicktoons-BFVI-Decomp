#ifndef TOSHI_TMODELMANAGER_H
#define TOSHI_TMODELMANAGER_H

#include "toshi/Defines.h"

class AModelInstance;

class TModelManager {
public:
    AModelInstance *CreateModelInstance(const TCHAR *a_szName, TINT a_iFlags) __asm__("fn_7F025B30");
    void DestroyModelInstance(AModelInstance *a_pModel) __asm__("fn_7F025DB0");
};

#endif
