// A list of values side by side.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/AInputMap.h"
#include "game/GUICommon.h"
#include "game/AGUIValueList.h"

AGUIHorizontalList::AGUIHorizontalList(TINT a_iNumVisible, const AGUIValueListStyle *a_pStyle)
    : AGUIValueList(a_iNumVisible, a_pStyle)
{
    Init();
}

AGUIHorizontalList::~AGUIHorizontalList()
{
}

void AGUIHorizontalList::Init()
{
    m_oInput.AddMapping(AInputMap::ACTION_Left, TTRUE, g_fRepeatTime);
    m_oInput.AddMapping(AInputMap::ACTION_Right, TTRUE, g_fRepeatTime);
    m_oInput.Update(0.0f);

    m_aArrows[0].CreateBuffers(3);
    TVector2 *pPoints0 = m_aArrows[0].GetPoints();
    m_aArrows[0].SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLELEFT);
    pPoints0[0].Set(-5.0f, -5.0f);
    pPoints0[1].Set(5.0f, 0.0f);
    pPoints0[2].Set(5.0f, -10.0f);

    m_aArrows[1].CreateBuffers(3);
    TVector2 *pPoints1 = m_aArrows[1].GetPoints();
    m_aArrows[1].SetAnchors(T2GUIATTACHMENT_MIDDLERIGHT, T2GUIATTACHMENT_MIDDLERIGHT);
    pPoints1[0].Set(5.0f, -5.0f);
    pPoints1[1].Set(-5.0f, 0.0f);
    pPoints1[2].Set(-5.0f, -10.0f);

    for (TINT i = 0; i < NUM_ARROWS; i++)
        AddChildTail(&m_aArrows[i]);
}

void AGUIHorizontalList::Layout()
{
    TFLOAT fX = 0.0f;
    TFLOAT fMaxHeight = 0.0f;
    if (m_pStyle)
        fX = m_pStyle->m_fMargin1;
    TINT iNumVisible = m_aVisible.Size();
    for (TINT i = 0; i < iNumVisible; i++) {
        m_aEntries.At(m_aVisible.At(i)).m_pElement->RemoveSelf();
        m_oValues.AddChildTail(m_aEntries.At(m_aVisible.At(i)).m_pElement);
        T2GUIElement *pElement = m_aEntries.At(m_aVisible.At(i)).m_pElement;
        TFLOAT fWidth, fHeight;
        pElement->GetDimensions(fWidth, fHeight);
        fX += fWidth * 0.5f;
        pElement->m_oTransform.SetTranslation(fX, 0.0f);
        pElement->SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLECENTER);
        fMaxHeight = TMath::Max(fHeight, fMaxHeight);
        fX += fWidth * 0.5f + m_pStyle->m_fGap;
    }
    if (m_pStyle)
        fX += m_pStyle->m_fMargin2;
    m_oValues.SetDimensions(fX, fMaxHeight);

    TFLOAT fWidth1, fHeight1;
    m_aArrows[0].GetDimensions(fWidth1, fHeight1);
    TFLOAT fWidth2, fHeight2;
    m_aArrows[1].GetDimensions(fWidth2, fHeight2);
    fX += fWidth1 + fWidth2;
    fMaxHeight = TMath::Max(fMaxHeight, fHeight1, fHeight2);
    if (m_pStyle->m_fWidth == -1.0f)
        SetDimensions(fX, fMaxHeight);
    else
        SetDimensions(m_pStyle->m_fWidth, fMaxHeight);
}

void AGUIHorizontalList::UpdateInput(TFLOAT a_fDeltaTime)
{
    AInputHelperResult oPrevious = m_oInput.IsJustDownWithResult(4);
    AInputHelperResult oNext = m_oInput.IsJustDownWithResult(5);
    if (oPrevious.m_iPressed == TTRUE) {
        m_pLastController = oPrevious.m_oController.m_pDevice;
        ChoosePrevious();
    }
    if (oNext.m_iPressed == TTRUE) {
        m_pLastController = oNext.m_oController.m_pDevice;
        ChooseNext(TTRUE);
    }
}
