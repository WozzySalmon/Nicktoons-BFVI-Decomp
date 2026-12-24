#ifndef TOSHI_TVERTEXPOOLRESOURCE_H
#define TOSHI_TVERTEXPOOLRESOURCE_H

#include "toshi/TVertexPoolResourceInterface.h"
#include "toshi/TVertexFactoryResourceInterface.h"
#include "toshi/TGCBuffer.h"

// The GameCube vertex pool (0x60 bytes).
class TVertexPoolResource : public TVertexPoolResourceInterface {
    TDECLARE_CLASS();

public:
    TVertexPoolResource();
    virtual ~TVertexPoolResource();

    virtual TBOOL Validate();
    virtual void Invalidate();
    virtual void OnDestroy();
    virtual TBOOL Lock(LockBuffer *a_pLockBuffer);
    virtual void Unlock(TUINT16 a_uiNewNumVertices);
    virtual TBOOL Create(TVertexFactoryResourceInterface *a_pFactory, TUINT16 a_uiMaxVertices,
                         TUINT16 a_uiFlags);

    TUINT8 *GetStream(TUINT a_uiStream);
    TVertexFactoryResourceInterface *GetFactory() const;

    TUINT8 m_aUnk38[4];       // 0x38
    TUINT32 m_auiStreamOffsets[8];      // 0x3C: offsets into the vertex buffer
    TGCBuffer *m_pBuffer;   // 0x5C
};

#endif
