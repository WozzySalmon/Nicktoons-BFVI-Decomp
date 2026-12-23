#ifndef GAME_TUNKROOTDATA_H
#define GAME_TUNKROOTDATA_H

#include "toshi/Defines.h"

class AEnemy;

class TUnkRootData {
public:
    AEnemy *m_pOwner; // each class using it knows which enemy this is
    TINT m_iUnk04;
};

#endif
