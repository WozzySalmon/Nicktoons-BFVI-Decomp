// The lines around the viewports.
#include <new>
#include "toshi/TEmptyName.h"
#include "toshi/TMemory.h"
#include "toshi/TViewport.h"
#include "game/AXYZViewportManager.h"
#include "game/AViewportBorders.h"
#include "toshi/T2GUI.h"

AViewportBorders::AViewportBorders(AXYZViewportManager *a_pViewports)
    : m_pViewports(a_pViewports), m_iUnused58(1)
{
    m_iAnchor = T2GUIATTACHMENT_TOPLEFT;
    m_iPivot = T2GUIATTACHMENT_TOPLEFT;
}

void AViewportBorders::Tick(TFLOAT a_fDeltaTime)
{
    SetDimensions(640.0f, 480.0f);
}

void AViewportBorders::Render()
{
    T2GUIRenderer *pRenderer = g_pGUI->GetRenderer();

    for (TINT i = 0; i < 4; i++) {
        TViewport *pViewport = m_pViewports->GetViewport(i);
        TFLOAT fX1 = pViewport->GetX();
        TFLOAT fY1 = pViewport->GetY();
        TFLOAT fX2 = fX1 + pViewport->GetWidth();
        TFLOAT fY2 = fY1 + pViewport->GetHeight();
        pRenderer->ScaleCoords(fX1, fY1);
        pRenderer->ScaleCoords(fX2, fY2);
        fX1 -= 320.0f;
        fX2 -= 320.0f;
        fY1 -= 240.0f;
        fY2 -= 240.0f;
        pRenderer->SetColour(0xFFFFFFFF);
        pRenderer->RenderLine(fX1, fY1, fX2, fY1);
        pRenderer->RenderLine(fX1, fY2, fX2, fY2);
        pRenderer->RenderLine(fX1, fY1, fX1, fY2);
        pRenderer->RenderLine(fX2, fY1, fX2, fY2);
    }
}
