#ifndef TOSHI_T2OBJECTPOOL_H
#define TOSHI_T2OBJECTPOOL_H

#include "toshi/T2Allocator.h"

// Toshi's object pool allocator (as in OpenBarnyard): a free list of
// fixed-size objects, with the head at 0x4 after the vtable.
class T2GenericObjectPool : public T2Allocator {
public:
    struct UnusedObject {
        UnusedObject *pNextObject; // 0x0
    };

    TUINT GetNumFreeObjects() const;

protected:
    void Initialise(UnusedObject *a_pObjects, TUINT a_uiMaxNumber, TUINT a_uiObjectSize);
    UnusedObject *GetObject();
    void ReturnObject(UnusedObject *a_pObject);

    UnusedObject *m_pHead; // 0x4
};

#endif
