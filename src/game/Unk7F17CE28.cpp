// Stub written by tools/gen_class_stubs.py: only the registration of
// class TRenderInterface: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TRenderInterface {
    TDECLARE_CLASS();

public:
    void DumpStats();
    TBOOL IsCreated();
    TBOOL IsDisplayCreated();
    void ConnectDefaultViewportHandlers(void *a_pViewport);
    void RenderIndexPrimitive(TINT a_ePrimitiveType, TINT a_iNumVertices, TINT a_iNumPrimitives,
                              TINT a_pIndices, TINT a_pVertices, TINT a_iVertexStride);
    void OnInitializationFailureDevice();
    void OnInitializationFailureDisplay();
    TBOOL CreateSystemResources();

    TUINT8 m_aUnk[0x10];     // 0x0
    TBOOL m_bCreated;        // 0x10
    TBOOL m_bDisplayCreated; // 0x14
    TUINT8 m_aUnk18[0x674];  // 0x18
};

class TModel {
public:
    TBOOL Unk7F17D0B4();
    TBOOL Unk7F17D0BC();

    TUINT8 m_aUnk[0xE0];
};

TDEFINE_CLASS_NORUNTIME(TRenderInterface, TObject, 0x10000, 1);

TBOOL TRenderInterface::IsCreated()
{
    return m_bCreated;
}

TBOOL TRenderInterface::IsDisplayCreated()
{
    return m_bDisplayCreated;
}

void TRenderInterface::DumpStats()
{
}

void TRenderInterface::RenderIndexPrimitive(TINT a_ePrimitiveType, TINT a_iNumVertices, TINT a_iNumPrimitives,
                                            TINT a_pIndices, TINT a_pVertices, TINT a_iVertexStride)
{
}

void TRenderInterface::ConnectDefaultViewportHandlers(void *a_pViewport)
{
}

void TRenderInterface::OnInitializationFailureDevice()
{
}

void TRenderInterface::OnInitializationFailureDisplay()
{
}

TBOOL TRenderInterface::CreateSystemResources()
{
    return TTRUE;
}

TBOOL TModel::Unk7F17D0B4()
{
    return TFALSE;
}

TBOOL TModel::Unk7F17D0BC()
{
    return TFALSE;
}
