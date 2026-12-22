#ifndef TOSHI_TINDEXPOOLRESOURCE_H
#define TOSHI_TINDEXPOOLRESOURCE_H

#include "toshi/TIndexPoolResourceInterface.h"
#include "toshi/TObject.h"

class TIndexFactoryResourceInterface;
class TUnk7F184240;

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

    void *Unk7F1836F4();
    TIndexFactoryResourceInterface *Unk7F18372C() const;

    TUnk7F184240 *m_pUnk38; // 0x38
};

#endif
