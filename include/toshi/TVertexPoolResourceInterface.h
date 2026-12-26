#ifndef TOSHI_TVERTEXPOOLRESOURCEINTERFACE_H
#define TOSHI_TVERTEXPOOLRESOURCEINTERFACE_H

#include "toshi/TResource.h"

class TVertexFactoryResourceInterface;

// The base of the renderer's vertex buffers (0x38 bytes).
class TVertexPoolResourceInterface : public TResource {
    TDECLARE_CLASS();

public:
    // OpenBarnyard's names: one buffer, two that take turns, and a ring
    enum {
        FLAGS_STATIC = 1,
        FLAGS_DYNAMIC = 2,
        FLAGS_DYNAMIC_APPEND = 4
    };

    struct LockBuffer {
        LockBuffer()
        {
            uiNumStreams = 0;
            uiOffset = 0;
            for (TUINT i = 0; i < 8; i++)
                apStreams[i] = TNULL;
        }

        TUINT uiNumStreams;   // 0x0
        TUINT32 uiOffset;     // 0x4
        TUINT8 *apStreams[8]; // 0x8
    };

    TVertexPoolResourceInterface();
    virtual ~TVertexPoolResourceInterface();

    virtual void OnDestroy();
    virtual TBOOL Lock(LockBuffer *a_pLockBuffer) = 0;
    virtual void Unlock(TUINT16 a_uiNewNumVertices) = 0;
    virtual TBOOL Create(TVertexFactoryResourceInterface *a_pFactory, TUINT16 a_uiMaxVertices,
                         TUINT16 a_uiFlags);

    TVertexFactoryResourceInterface *m_pFactory; // 0x2C
    TUINT16 m_uiFlags;                           // 0x30
    TUINT16 m_uiMaxVertices;                     // 0x32
    TUINT16 m_uiNumVertices;                     // 0x34
    TUINT16 m_uiLockCount;                       // 0x36
};

#endif
