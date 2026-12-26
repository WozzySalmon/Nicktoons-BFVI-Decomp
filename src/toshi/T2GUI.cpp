// Unit 0x7F18B994-0x7F18BC70: the GUI (include/toshi/T2GUI.h) and its root
// element.

#include <new>
#include "toshi/TMemory.h"
#include "toshi/T2GUI.h"

T2GUI *g_pGUI = TNULL;

T2GUI::T2GUI()
{
    m_pRenderer = TNULL;
    m_pRoot = TNULL;
    m_pDefaultRoot = TNULL;
    m_pRoot = m_pDefaultRoot = new T2GUIContext(this);
}

T2GUI::~T2GUI()
{
    if (m_pDefaultRoot)
        delete m_pDefaultRoot;
}

T2GUI *T2GUI::CreateSingleton()
{
    return g_pGUI = new T2GUI();
}

void T2GUI::DestroySingleton()
{
    if (g_pGUI)
        delete g_pGUI;
    g_pGUI = TNULL;
}

void T2GUI::SetRenderer(T2GUIRenderer *a_pRenderer)
{
    m_pRenderer = a_pRenderer;
}

T2GUIRenderer *T2GUI::GetRenderer() const
{
    return m_pRenderer;
}

void T2GUI::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pRoot)
        m_pRoot->Tick(a_fDeltaTime);
}

void T2GUI::Render()
{
    if (m_pRoot) {
        GetRenderer()->BeginScene();
        m_pRoot->Render();
        GetRenderer()->EndScene();
    }
}

T2GUIContext::T2GUIContext(T2GUI *a_pGUI)
{
    m_oElement.SetDimensions(640.0f, 480.0f);
    m_oElement.SetTransform(0.0f, 0.0f, 0.0f);
}

T2GUIContext::~T2GUIContext()
{
}

void T2GUIContext::Tick(TFLOAT a_fDeltaTime)
{
    m_oElement.Tick(a_fDeltaTime);
}

void T2GUIContext::Render()
{
    m_oElement.PreRender();
    m_oElement.Render();
    m_oElement.PostRender();
}
