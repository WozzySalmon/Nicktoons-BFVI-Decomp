#ifndef GAME_AOBBTESTS_H
#define GAME_AOBBTESTS_H

#include "toshi/TObject.h"

class ACollisionObject;

class AOBBTests : public TObject {
    TDECLARE_CLASS();

public:
    AOBBTests();
    virtual ~AOBBTests();

    void RunTests();

    ACollisionObject *m_pObject;
};

#endif
