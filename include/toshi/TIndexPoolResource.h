#ifndef TOSHI_TINDEXPOOLRESOURCE_H
#define TOSHI_TINDEXPOOLRESOURCE_H

#include "toshi/TIndexPoolResourceInterface.h"
#include "toshi/TObject.h"

class TIndexFactoryResourceInterface;
class TGCBuffer;

class TIndexPoolResource : public TIndexPoolResourceInterface {
    TDECLARE_CLASS();

public:
    TIndexPoolResource();
    virtual ~TIndexPoolResource();

    virtual TBOOL Validate();
    virtual void Invalidate();
    virtual void OnDestroy();
    virtual TBOOL Lock(LockBuffer *a_pLockBuffer);
    virtual void Unlock(TUINT16 a_uiNewNumIndices);
    virtual TBOOL Create(TIndexFactoryResourceInterface *a_pFactory, TUINT16 a_uiMaxIndices, TUINT16 a_uiFlags);

    void *GetIndices();
    TIndexFactoryResourceInterface *GetFactory() const;

    TGCBuffer *m_pBuffer; // 0x38
};

#endif
