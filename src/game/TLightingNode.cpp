// Registers class TLightingNode.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TSceneObject.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "toshi/TVector3.h"
#include "toshi/TVector2.h"
#include "toshi/TRenderInterface.h"

class TModel;

class TLightingNode : public TSceneObject {
    TDECLARE_CLASS();

public:
    virtual ~TLightingNode();

    TLightingNode();

    virtual TBOOL Render(TScene &a_rScene);

    TMatrix44 m_oLightDirection; // 0x30
    TMatrix44 m_oLightColour;    // 0x70
    TVector4 m_vAmbientColour;   // 0xb0
    TVector4 m_vLighting1;           // 0xc0
    TVector3 m_vLighting2;           // 0xd0
    TVector2 m_vLighting3;           // 0xdc
};

TClass *TLightingNode::GetClass() const { return &ms_oClass; }
TObject *TLightingNode::CreateTObject() { return (TObject *)new TLightingNode(); }
TObject *TLightingNode::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TLightingNode(); }
void TLightingNode::InitialiseClass() {}
void TLightingNode::DeinitialiseClass() {}
TClass TLightingNode::ms_oClass("TLightingNode", &TSceneObject::ms_oClass, TLightingNode::CreateTObject, TLightingNode::CreateTObjectInPlace,
                       TLightingNode::InitialiseClass, TLightingNode::DeinitialiseClass, 0x10000,
                       sizeof(TLightingNode), 16);

TLightingNode::TLightingNode()
{
    m_vAmbientColour.Set(0.0f, 0.0f, 0.0f, 1.0f);
    m_vLighting1.Set(0.5f, 0.5f, 0.5f, 1.0f);
    m_vLighting2.Set(1.0f, 1.0f, 1.0f);
    m_vLighting3.Set(0.6f, 0.4f);
}

TLightingNode::~TLightingNode() {}

TBOOL TLightingNode::Render(TScene &a_rScene)
{
    if (m_uiFlags & 2) {
        TRenderInterface *pRenderer = GetRenderer();
        TRenderContext *pContext = GetRenderer()->GetCurrentContext();
        TMatrix44 oOldDirection;
        TMatrix44 oOldColour;
        oOldDirection = pRenderer->m_LightDirection;
        oOldColour = pRenderer->m_LightColour;
        TVector4 vOldAmbient = pContext->m_AmbientColor;
        TVector4 vOld1 = pContext->m_vLighting1;
        TVector3 vOld2 = pContext->m_vLighting2;
        TVector2 vOld3 = pContext->m_vLighting3;

        pRenderer->SetLightDirectionMatrix(m_oLightDirection);
        pRenderer->SetLightColourMatrix(m_oLightColour);
        pContext->SetAmbientColour(m_vAmbientColour);
        pContext->SetLighting1(m_vLighting1);
        pContext->SetLighting2(m_vLighting2);
        pContext->SetLighting3(m_vLighting3);

        TBOOL bResult = TSceneObject::Render(a_rScene);

        pRenderer->SetLightDirectionMatrix(oOldDirection);
        pRenderer->SetLightColourMatrix(oOldColour);
        pContext->SetAmbientColour(vOldAmbient);
        pContext->SetLighting1(vOld1);
        pContext->SetLighting2(vOld2);
        pContext->SetLighting3(vOld3);
        return bResult;
    }
    return TTRUE;
}
