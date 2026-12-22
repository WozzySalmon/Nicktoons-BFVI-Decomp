#ifndef TOSHI_TMODELINSTANCE_H
#define TOSHI_TMODELINSTANCE_H

#include "toshi/Defines.h"

class TAnimation;

class TModelInstance {
public:
    TUINT8 m_aUnk00[0xC];
    TAnimation *m_pAnimation;
};

#endif
