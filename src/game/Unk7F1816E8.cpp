// Stub written by tools/gen_class_stubs.py: only the registration of
// class TVertexPoolResourceInterface: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TResource.h"

class TVertexFactoryResourceInterface : public TResource {
public:
    TUINT m_uiNumPools; // 0x2C
    TUINT8 m_aUnk[0x4C];
};

class TVertexPoolResourceInterface : public TResource {
    TDECLARE_CLASS();

public:
    struct LockBuffer;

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

TDEFINE_CLASS_NORUNTIME(TVertexPoolResourceInterface, TResource, 0x10000, 1);

TVertexPoolResourceInterface::TVertexPoolResourceInterface()
{
    m_pFactory = TNULL;
    m_uiFlags = 0;
    m_uiMaxVertices = 0;
    m_uiNumVertices = 0;
    m_uiLockCount = 0;
}

TVertexPoolResourceInterface::~TVertexPoolResourceInterface() {}

TBOOL TVertexPoolResourceInterface::Create(TVertexFactoryResourceInterface *a_pFactory,
                                           TUINT16 a_uiMaxVertices, TUINT16 a_uiFlags)
{
    m_pFactory = a_pFactory;
    m_uiMaxVertices = a_uiMaxVertices;
    m_uiFlags = a_uiFlags;
    return TResource::Create();
}

void TVertexPoolResourceInterface::OnDestroy()
{
    m_pFactory->m_uiNumPools -= 1;
    TResource::OnDestroy();
}
