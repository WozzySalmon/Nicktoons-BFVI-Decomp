// Stub written by tools/gen_class_stubs.py: only the registration of
// class TIndexFactoryResourceInterface: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TCameraObject.h"
#include "toshi/TManagedModel.h"

class TResource : public TObject {
public:
    virtual ~TResource();
    static TClass ms_oClass;
};

class TIndexFactoryResourceInterface : public TResource {
    TDECLARE_CLASS();

public:
    virtual ~TIndexFactoryResourceInterface();

    TUINT8 m_aUnk[0x38];
};

TDEFINE_CLASS_NORUNTIME(TIndexFactoryResourceInterface, TResource, 0x10000, 1);

TIndexFactoryResourceInterface::~TIndexFactoryResourceInterface() {}

TFLOAT TCameraObject::SetNear(TFLOAT a_fNear)
{
    TFLOAT fOld = m_fNear;
    m_fNear = a_fNear;
    return fOld;
}

TFLOAT TCameraObject::SetFar(TFLOAT a_fFar)
{
    TFLOAT fOld = m_fFar;
    m_fFar = a_fFar;
    return fOld;
}

TFLOAT TCameraObject::GetNear()
{
    return m_fNear;
}

TFLOAT TCameraObject::GetFar()
{
    return m_fFar;
}

TINT TCameraObject::GetScaling()
{
    return m_eScaling;
}

TFLOAT TCameraObject::GetFOV()
{
    return m_fFOV;
}

TFLOAT TCameraObject::GetProjectionCentreX()
{
    return m_fCentreX;
}

TFLOAT TCameraObject::GetProjectionCentreY()
{
    return m_fCentreY;
}

TTransformObject &TCameraObject::GetTransformObject()
{
    return m_TransformObject;
}

TManagedModel::TManagedModel()
{
    m_pModel = TNULL;
}

TBOOL TManagedModel::SetModel(TModel *a_pModel)
{
    m_pModel = a_pModel;
    return TTRUE;
}
