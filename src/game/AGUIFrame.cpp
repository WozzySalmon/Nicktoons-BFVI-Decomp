// A box with a frame.
#include <new>
#include "toshi/Helpers.h"
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/PoolBlocks.h"
#include "toshi/T2GUITextureSectionManager.h"
#include "game/GUIHelpers.h"
#include "game/AGUIFrame.h"
#include "toshi/T2GUIPolygon.h"
#include "game/AGUIManager.h"
#include "toshi/T2GUI.h"

AGUIFrame::AGUIFrame(TBOOL a_bSlanted, TBOOL a_bFillParent, const AGUIFrameStyle *a_pStyle)
{
    m_bSlanted = a_bSlanted;
    m_bFillParent = a_bFillParent;
    m_pStyle = a_pStyle;
    m_fSlant = 1.0f;
    m_iUnusedC4 = 0;
    m_bFrameShown = TTRUE;
    m_bUseSmallSections = TFALSE;
    m_bSmallSections = TFALSE;
    m_bEnabled = TTRUE;
    m_bClipContent = TFALSE;

    TMemory::MemBlock *pOldBlock = TMemory::GetSingleton()->GetGlobalBlock();
    TMemory::GetSingleton()->SetGlobalBlock(g_apPoolBlocks[0]);

    m_pFill = new (g_apPoolBlocks[0]) T2GUIPolygon();
    m_pFill->CreateBuffers(8);
    m_pFill->SetColour(PackColour(m_pStyle->m_afFillColour[0], m_pStyle->m_afFillColour[1], m_pStyle->m_afFillColour[2],
                                  m_pStyle->m_afFillColour[3]));
    m_pFill->SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_MIDDLECENTER);
    AddChildHead(m_pFill);

    TUINT32 uiColour = PackColour(m_pStyle->m_afColour[0], m_pStyle->m_afColour[1], m_pStyle->m_afColour[2], 1.0f);
    for (TINT i = 0; i < NUM_PICTURES; i++) {
        m_apSections[i] = T2GUITextureSectionManager::GetTextureSection(m_pStyle->m_aszSections[i]);
        m_apPictures[i] = new (g_apPoolBlocks[0]) T2GUIPolygon();
        m_apPictures[i]->CreateBuffers(4);
        m_apPictures[i]->SetMaterial(m_apSections[i]->m_pMaterial);
        m_apPictures[i]->SetAnchors(m_pStyle->m_aiAnchors[i], 4);
        m_apPictures[i]->SetColour(uiColour);
        AddChildTail(m_apPictures[i]);
    }
    for (TINT i = 0; i < 4; i++)
        m_apSmallSections[i] = T2GUITextureSectionManager::GetTextureSection(m_pStyle->m_aszSmallSections[i]);

    m_pContent = new (g_apPoolBlocks[0]) T2GUIElement();
    AddChildTail(m_pContent);

    TMemory::GetSingleton()->SetGlobalBlock(pOldBlock);
}

AGUIFrame::~AGUIFrame()
{
    m_pFill->RemoveSelf();
    delete m_pFill;
    m_pContent->RemoveSelf();
    delete m_pContent;
    for (TINT i = 0; i < NUM_PICTURES; i++) {
        m_apPictures[i]->RemoveSelf();
        delete m_apPictures[i];
    }
}

void AGUIFrame::ShowFrame(TBOOL a_bShow)
{
    m_bFrameShown = a_bShow;
    if (m_pFill)
        m_pFill->SetVisible(a_bShow);
    if (m_pContent)
        m_pContent->SetVisible(a_bShow);
    for (TINT i = 0; i < NUM_PICTURES; i++) {
        if (m_apPictures[i])
            m_apPictures[i]->SetVisible(a_bShow);
    }
}

void AGUIFrame::UpdateHorizontal(TINT a_iPicture, TINT a_iLeft, TINT a_iRight, TBOOL a_bTop, TBOOL a_bSlanted,
                                    TFLOAT a_fWidth)
{
    T2GUITextureSection *pSection;
    if (m_bUseSmallSections == TTRUE && a_fWidth < AGUIManager::ms_pSingleton->m_pData->m_fSmallFrameWidth) {
        pSection = m_apSmallSections[a_iPicture];
        if (!m_bSmallSections)
            m_apPictures[a_iPicture]->SetMaterial(pSection->m_pMaterial);
        m_bSmallSections = TTRUE;
    } else {
        pSection = m_apSections[a_iPicture];
        if (m_bSmallSections == TTRUE)
            m_apPictures[a_iPicture]->SetMaterial(pSection->m_pMaterial);
        m_bSmallSections = TFALSE;
    }

    TFLOAT fHeight = pSection->GetHeight();
    TFLOAT fLeftWidth = m_apSections[a_iLeft]->GetWidth();
    TFLOAT fRightWidth = m_apSections[a_iRight]->GetWidth();
    TFLOAT fBottom = 0.0f;
    TFLOAT fTop = 0.0f;
    TFLOAT fHalfWidth = a_fWidth * 0.5f;
    if (a_bSlanted)
        fHalfWidth -= m_fSlant * 10.0f;
    if (a_bTop)
        fBottom = fHeight;
    else
        fTop = -fHeight;
    if (a_bTop) {
        fTop += m_pStyle->m_fOffsetY;
        fBottom += m_pStyle->m_fOffsetY;
    } else {
        fTop -= m_pStyle->m_fOffsetY;
        fBottom -= m_pStyle->m_fOffsetY;
    }
    TVector2 *pPoints = m_apPictures[a_iPicture]->m_pPoints;
    TFLOAT fLeft = fLeftWidth - fHalfWidth;
    TFLOAT fRight = fHalfWidth - fRightWidth;
    pPoints[0].Set(fLeft, fTop);
    pPoints[1].Set(fRight, fTop);
    pPoints[2].Set(fLeft, fBottom);
    pPoints[3].Set(fRight, fBottom);
    TVector2 *pUVs = m_apPictures[a_iPicture]->m_pUVs;
    pUVs[0].Set(pSection->m_afUV[0], pSection->m_afUV[1]);
    pUVs[1].Set(pSection->m_afUV[2], pSection->m_afUV[3]);
    pUVs[2].Set(pSection->m_afUV[6], pSection->m_afUV[7]);
    pUVs[3].Set(pSection->m_afUV[4], pSection->m_afUV[5]);
    if (!a_bTop) {
        TSwapValues(pUVs[0], pUVs[2]);
        TSwapValues(pUVs[1], pUVs[3]);
    }
}

void AGUIFrame::UpdateVertical(TINT a_iPicture, TINT a_iTop, TINT a_iBottom, TBOOL a_bLeft, TBOOL a_bSlanted, TFLOAT a_fHeight)
{
    T2GUITextureSection *pSection;
    if (m_bUseSmallSections == TTRUE && a_fHeight < AGUIManager::ms_pSingleton->m_pData->m_fSmallFrameWidth) {
        pSection = m_apSmallSections[a_iPicture];
        if (!m_bSmallSections)
            m_apPictures[a_iPicture]->SetMaterial(pSection->m_pMaterial);
        m_bSmallSections = TTRUE;
    } else {
        pSection = m_apSections[a_iPicture];
        if (m_bSmallSections == TTRUE)
            m_apPictures[a_iPicture]->SetMaterial(pSection->m_pMaterial);
        m_bSmallSections = TFALSE;
    }

    TFLOAT fHeight = pSection->GetHeight();
    TFLOAT fTopHeight = m_apSections[a_iTop]->GetHeight();
    TFLOAT fBottomHeight = m_apSections[a_iBottom]->GetHeight();
    TFLOAT fRight = 0.0f;
    TFLOAT fLeft = 0.0f;
    TFLOAT fHalfHeight = a_fHeight * 0.5f;
    if (a_bLeft)
        fRight = fHeight;
    else
        fLeft = -fHeight;
    if (a_bLeft) {
        fLeft += m_pStyle->m_fOffsetX;
        fRight += m_pStyle->m_fOffsetX;
    } else {
        fLeft -= m_pStyle->m_fOffsetX;
        fRight -= m_pStyle->m_fOffsetX;
    }
    TFLOAT fSlant;
    if (a_bSlanted) {
        fSlant = m_fSlant * 10.0f;
        if (!a_bLeft)
            fSlant = -fSlant;
    } else {
        fSlant = 0.0f;
    }
    TVector2 *pPoints = m_apPictures[a_iPicture]->m_pPoints;
    TFLOAT fTop = fTopHeight - fHalfHeight;
    TFLOAT fBottom = fHalfHeight - fBottomHeight;
    pPoints[0].Set(fLeft, fTop);
    pPoints[1].Set(fRight, fTop);
    pPoints[2].Set(fLeft + fSlant, fBottom);
    pPoints[3].Set(fRight + fSlant, fBottom);
    TVector2 *pUVs = m_apPictures[a_iPicture]->m_pUVs;
    pUVs[0].Set(pSection->m_afUV[6], pSection->m_afUV[7]);
    pUVs[1].Set(pSection->m_afUV[0], pSection->m_afUV[1]);
    pUVs[2].Set(pSection->m_afUV[4], pSection->m_afUV[5]);
    pUVs[3].Set(pSection->m_afUV[2], pSection->m_afUV[3]);
    if (a_bLeft) {
        TSwapValues(pUVs[0], pUVs[1]);
        TSwapValues(pUVs[2], pUVs[3]);
    }
}

void AGUIFrame::UpdateCorner(TINT a_iPicture, TBOOL a_bLeft, TBOOL a_bTop, TBOOL a_bMirrorX, TBOOL a_bMirrorY, TBOOL a_bSlanted)
{
    TFLOAT fWidth = m_apSections[a_iPicture]->GetWidth();
    TFLOAT fHeight = m_apSections[a_iPicture]->GetHeight();
    TFLOAT fX0 = 0.0f;
    TFLOAT fY0 = 0.0f;
    TFLOAT fX1 = 0.0f;
    TFLOAT fY1 = 0.0f;
    if (a_bLeft)
        fX1 = fWidth;
    else
        fX0 = -fWidth;
    if (a_bTop)
        fY1 = fHeight;
    else
        fY0 = -fHeight;
    if (m_bFrameShown == TTRUE)
        m_apPictures[a_iPicture]->SetVisible(TTRUE);
    TVector2 *pPoints = m_apPictures[a_iPicture]->m_pPoints;
    TVector2 *pUVs = m_apPictures[a_iPicture]->m_pUVs;
    TFLOAT fSlant;
    if (a_bSlanted) {
        fSlant = m_fSlant * 10.0f;
        if (a_iPicture != PICTURE_BottomLeft)
            fSlant = -fSlant;
    } else {
        fSlant = 0.0f;
    }
    pPoints[0].Set(fX0 + fSlant, fY0);
    pPoints[1].Set(fX1 + fSlant, fY0);
    pPoints[2].Set(fX0 + fSlant, fY1);
    pPoints[3].Set(fX1 + fSlant, fY1);
    TVector2 avUVs[4];
    // DEADLOCAL: 8 bytes of the original's frame that no instruction touches (as
    // in Nicktoons Unite!'s version). The type and name are guesses.
    TVector2 vUnused;
    avUVs[0].Set(m_apSections[a_iPicture]->m_afUV[0], m_apSections[a_iPicture]->m_afUV[1]);
    avUVs[1].Set(m_apSections[a_iPicture]->m_afUV[2], m_apSections[a_iPicture]->m_afUV[3]);
    avUVs[2].Set(m_apSections[a_iPicture]->m_afUV[6], m_apSections[a_iPicture]->m_afUV[7]);
    avUVs[3].Set(m_apSections[a_iPicture]->m_afUV[4], m_apSections[a_iPicture]->m_afUV[5]);
    if (a_bMirrorX) {
        TSwapValues(avUVs[0], avUVs[1]);
        TSwapValues(avUVs[2], avUVs[3]);
    }
    if (a_bMirrorY) {
        TSwapValues(avUVs[0], avUVs[2]);
        TSwapValues(avUVs[1], avUVs[3]);
    }
    for (TINT i = 0; i < 4; i++)
        pUVs[i] = avUVs[i];
}

void AGUIFrame::GetCornerSize(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    a_rfHeight = 2.0f * m_apSections[0]->GetHeight();
    a_rfWidth = 2.0f * m_apSections[0]->GetHeight();
    if (m_bSlanted)
        a_rfWidth = m_fSlant * 10.0f + a_rfWidth;
}

void AGUIFrame::Render()
{
    TFLOAT fWidth;
    TFLOAT fHeight;
    if (m_pParent && m_bFillParent) {
        m_pParent->GetDimensions(fWidth, fHeight);
        SetDimensions(fWidth, fHeight);
    } else {
        GetDimensions(fWidth, fHeight);
    }
    TFLOAT fCornerWidth;
    TFLOAT fCornerHeight;
    GetCornerSize(fCornerWidth, fCornerHeight);
    m_pContent->SetDimensions(fWidth - 2.0f * fCornerWidth, fHeight - 2.0f * fCornerHeight);

    TFLOAT fCutX = 0.0f;
    TFLOAT fCutY = 0.0f;
    TBOOL bSlanted = m_bSlanted;
    TFLOAT fSlant;
    if (bSlanted)
        fSlant = m_fSlant * 10.0f;
    else
        fSlant = 0.0f;
    TFLOAT fBorder = m_pStyle->m_fBorder;
    TFLOAT fInnerWidth = fWidth - 2.0f * fBorder;
    TFLOAT fInnerHeight = fHeight - 2.0f * fBorder;
    TFLOAT fHalfCut = fCutX * 0.5f;
    TVector2 *pPoints = m_pFill->m_pPoints;
    pPoints[2].Set(fBorder + fHalfCut, fBorder);
    pPoints[4].Set(fBorder + fInnerWidth - fHalfCut, fBorder);
    pPoints[0].Set(fBorder, fBorder + fCutY);
    pPoints[6].Set(fBorder + fInnerWidth, fBorder + fCutY);
    pPoints[1].Set(fBorder + fSlant, fInnerHeight + fBorder - fCutY);
    pPoints[7].Set(fBorder - fSlant + fInnerWidth, fInnerHeight + fBorder - fCutY);
    pPoints[3].Set(fBorder + fSlant + fHalfCut, fInnerHeight + fBorder);
    pPoints[5].Set(fBorder - fSlant + fInnerWidth - fHalfCut, fInnerHeight + fBorder);

    UpdateHorizontal(PICTURE_Top, PICTURE_TopLeft, PICTURE_TopRight, TTRUE, TFALSE, fWidth);
    UpdateHorizontal(PICTURE_Bottom, PICTURE_BottomLeft, PICTURE_BottomRight, TFALSE, bSlanted, fWidth);
    UpdateVertical(PICTURE_Left, PICTURE_TopLeft, PICTURE_BottomLeft, TTRUE, bSlanted, fHeight);
    UpdateVertical(PICTURE_Right, PICTURE_TopRight, PICTURE_BottomRight, TFALSE, bSlanted, fHeight);
    UpdateCorner(PICTURE_TopLeft, TTRUE, TTRUE, TTRUE, TFALSE, TFALSE);
    UpdateCorner(PICTURE_TopRight, TFALSE, TTRUE, TFALSE, TFALSE, TFALSE);
    UpdateCorner(PICTURE_BottomRight, TFALSE, TFALSE, TFALSE, TTRUE, bSlanted);
    UpdateCorner(PICTURE_BottomLeft, TTRUE, TFALSE, TTRUE, TTRUE, bSlanted);

    for (T2GUIElement *pChild = GetFirstChild(); pChild; pChild = GetNextChild(pChild)) {
        if (pChild->IsVisible()) {
            pChild->PreRender();
            if (pChild == m_pContent && m_bClipContent) {
                TFLOAT fClipX = (fWidth - 2.0f * fCornerWidth) * 0.5f;
                TFLOAT fClipY = (fHeight - fCornerHeight) * 0.5f;
                g_pGUI->GetRenderer()->SetScissor(-fClipX, fClipY, fClipX, -fClipY);
            }
            pChild->Render();
            if (pChild == m_pContent && m_bClipContent)
                g_pGUI->GetRenderer()->ClearScissor();
            pChild->PostRender();
        }
    }
}

void AGUIFrame::SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    T2GUIElement::SetDimensions(a_fWidth, a_fHeight);
}

void AGUIFrame::SetStyle(const AGUIFrameStyle *a_pStyle)
{
    m_pStyle = a_pStyle;
    TUINT32 uiColour = PackColour(m_pStyle->m_afColour[0], m_pStyle->m_afColour[1], m_pStyle->m_afColour[2], 1.0f);
    for (TINT i = 0; i < NUM_PICTURES; i++) {
        m_apSections[i] = T2GUITextureSectionManager::GetTextureSection(m_pStyle->m_aszSections[i]);
        m_apPictures[i]->SetMaterial(m_apSections[i]->m_pMaterial);
        m_apPictures[i]->SetAnchors(m_pStyle->m_aiAnchors[i], 4);
        m_apPictures[i]->SetColour(uiColour);
    }
    for (TINT i = 0; i < 4; i++)
        m_apSmallSections[i] = T2GUITextureSectionManager::GetTextureSection(m_pStyle->m_aszSmallSections[i]);
    m_pFill->SetColour(PackColour(m_pStyle->m_afFillColour[0], m_pStyle->m_afFillColour[1], m_pStyle->m_afFillColour[2],
                                  m_pStyle->m_afFillColour[3]));
}

void AGUIFrame::SetAlpha(TFLOAT a_fAlpha)
{
    for (TINT i = 0; i < NUM_PICTURES; i++) {
        if (m_apPictures[i])
            m_apPictures[i]->SetAlpha(a_fAlpha);
    }
    if (m_pFill)
        m_pFill->SetAlpha(a_fAlpha * m_pStyle->m_afFillColour[3]);
    T2GUIElement::SetAlpha(a_fAlpha);
}
