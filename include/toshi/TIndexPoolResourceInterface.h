#ifndef TOSHI_TINDEXPOOLRESOURCEINTERFACE_H
#define TOSHI_TINDEXPOOLRESOURCEINTERFACE_H

#include "toshi/TResource.h"

class TIndexFactoryResourceInterface;

// The base of the renderer's index buffers (0x38 bytes), as in OpenBarnyard.
class TIndexPoolResourceInterface : public TResource {
    TDECLARE_CLASS();

public:
    // OpenBarnyard's names: one buffer, two that take turns, and a ring
    enum {
        FLAGS_STATIC = 1,
        FLAGS_DYNAMIC = 2,
        FLAGS_DYNAMIC_APPEND = 4
    };

    // What Lock fills in (OpenBarnyard's). The constructor clears the
    // buffer before the offset.
    struct LockBuffer {
        LockBuffer()
        {
            pBuffer = TNULL;
            uiOffset = 0;
        }

        TUINT uiOffset;     // 0x0
        TUINT16 *pBuffer;   // 0x4
    };

    TIndexPoolResourceInterface();
    virtual ~TIndexPoolResourceInterface();

    virtual void OnDestroy();
    virtual TBOOL Lock(LockBuffer *a_pLockBuffer) = 0;
    virtual void Unlock(TUINT16 a_uiNewNumIndices) = 0;
    virtual TBOOL Create(TIndexFactoryResourceInterface *a_pFactory, TUINT16 a_uiMaxIndices, TUINT16 a_uiFlags);

    TIndexFactoryResourceInterface *m_pFactory; // 0x2C
    TUINT16 m_uiFlags;                          // 0x30
    TUINT16 m_uiMaxIndices;                     // 0x32
    TUINT16 m_uiNumIndices;                     // 0x34
    TUINT16 m_uiLockCount;                      // 0x36
};

#endif
