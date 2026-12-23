// Unit 0x7F18B994-0x7F18BC70: the GUI (include/game/TUnk80135760.h) and its root
// element.

#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk80135760.h"

TUnk80135760::TUnk80135760()
{
    m_pRenderer = TNULL;
    m_pRoot = TNULL;
    m_pDefaultRoot = TNULL;
    m_pRoot = m_pDefaultRoot = new TUnk7F18BB70(this);
}

TUnk80135760::~TUnk80135760()
{
    if (m_pDefaultRoot)
        delete m_pDefaultRoot;
}

TUnk80135760 *TUnk80135760::CreateSingleton()
{
    return lbl_80135760 = new TUnk80135760();
}

void TUnk80135760::DestroySingleton()
{
    if (lbl_80135760)
        delete lbl_80135760;
    lbl_80135760 = TNULL;
}

void TUnk80135760::SetRenderer(T2GUIRenderer *a_pRenderer)
{
    m_pRenderer = a_pRenderer;
}

T2GUIRenderer *TUnk80135760::Unk7F18BAC4() const
{
    return m_pRenderer;
}

void TUnk80135760::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pRoot)
        m_pRoot->Tick(a_fDeltaTime);
}

void TUnk80135760::Render()
{
    if (m_pRoot) {
        Unk7F18BAC4()->BeginScene();
        m_pRoot->Render();
        Unk7F18BAC4()->EndScene();
    }
}

TUnk7F18BB70::TUnk7F18BB70(TUnk80135760 *a_pGUI)
{
    m_oElement.SetDimensions(640.0f, 480.0f);
    m_oElement.SetTransform(0.0f, 0.0f, 0.0f);
}

TUnk7F18BB70::~TUnk7F18BB70()
{
}

void TUnk7F18BB70::Tick(TFLOAT a_fDeltaTime)
{
    m_oElement.Tick(a_fDeltaTime);
}

void TUnk7F18BB70::Render()
{
    m_oElement.PreRender();
    m_oElement.Render();
    m_oElement.PostRender();
}
