// A list of values one below the other.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/AInputMap.h"
#include "game/GUICommon.h"
#include "game/AGUIValueList.h"

AGUIVerticalList::AGUIVerticalList(TINT a_iNumVisible, const AGUIValueListStyle *a_pStyle)
    : AGUIValueList(a_iNumVisible, a_pStyle)
{
    Init();
}

AGUIVerticalList::~AGUIVerticalList()
{
}

void AGUIVerticalList::Init()
{
    m_oInput.AddMapping(AInputMap::ACTION_Up, TTRUE, g_fRepeatTime);
    m_oInput.AddMapping(AInputMap::ACTION_Down, TTRUE, g_fRepeatTime);
    m_oInput.Update(0.0f);

    m_aArrows[0].CreateBuffers(3);
    TVector2 *pPoints0 = m_aArrows[0].GetPoints();
    m_aArrows[0].SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_TOPCENTER);
    pPoints0[0].Set(-5.0f, 0.0f);
    pPoints0[1].Set(0.0f, -10.0f);
    pPoints0[2].Set(5.0f, 0.0f);

    m_aArrows[1].CreateBuffers(3);
    TVector2 *pPoints1 = m_aArrows[1].GetPoints();
    m_aArrows[1].SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_BOTTOMCENTER);
    pPoints1[0].Set(-5.0f, -10.0f);
    pPoints1[1].Set(0.0f, 0.0f);
    pPoints1[2].Set(5.0f, -10.0f);

    for (TINT i = 0; i < NUM_ARROWS; i++)
        AddChildTail(&m_aArrows[i]);
}

void AGUIVerticalList::Layout()
{
    TFLOAT fMaxWidth = 0.0f;
    TFLOAT fY = 0.0f;
    if (m_pStyle)
        fY = m_pStyle->m_fMargin1;
    TINT iNumVisible = m_aVisible.Size();
    for (TINT i = 0; i < iNumVisible; i++) {
        m_aEntries.At(m_aVisible.At(i)).m_pElement->RemoveSelf();
        m_oValues.AddChildTail(m_aEntries.At(m_aVisible.At(i)).m_pElement);
        T2GUIElement *pElement = m_aEntries.At(m_aVisible.At(i)).m_pElement;
        TFLOAT fWidth, fHeight;
        pElement->GetDimensions(fWidth, fHeight);
        fY += fHeight * 0.5f;
        pElement->m_oTransform.SetTranslation(0.0f, fY);
        pElement->SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_MIDDLECENTER);
        fMaxWidth = TMath::Max(fWidth, fMaxWidth);
        fY += fHeight * 0.5f + m_pStyle->m_fGap;
    }
    if (m_pStyle)
        fY += m_pStyle->m_fMargin2;
    m_oValues.SetDimensions(fMaxWidth, fY);

    TFLOAT fWidth1, fHeight1;
    m_aArrows[0].GetDimensions(fWidth1, fHeight1);
    TFLOAT fWidth2, fHeight2;
    m_aArrows[1].GetDimensions(fWidth2, fHeight2);
    fY += fHeight1 + fHeight2;
    fMaxWidth = TMath::Max(fMaxWidth, fWidth1, fWidth2);
    SetDimensions(fMaxWidth, fY);
}

void AGUIVerticalList::UpdateInput(TFLOAT a_fDeltaTime)
{
    TINT iNumVisible = m_aVisible.Size();
    TINT iNumEntries = m_aEntries.Size();
    if (m_oInput.IsJustDown(2) == TTRUE) {
        if (m_iChosen > 0 || m_aVisible.At(0) != 0)
            ChoosePrevious();
    }
    if (m_oInput.IsJustDown(3) == TTRUE) {
        if (m_iChosen < iNumVisible - 1 || m_aVisible.Data()[iNumVisible - 1] < iNumEntries - 1)
            ChooseNext(TTRUE);
    }
}

void AGUIVerticalList::UpdateColours()
{
    const TFLOAT fAlpha = 0.2f;
    AGUIValueList::UpdateColours();
    TINT iNumVisible = m_aVisible.Size();
    TINT iNumEntries = m_aEntries.Size();
    // There is nothing more this way.
    if (m_aVisible.At(0) == 0)
        m_aArrows[ARROW_Previous].SetAlpha(fAlpha);
    if (m_aVisible.Data()[iNumVisible - 1] == iNumEntries - 1)
        m_aArrows[ARROW_Next].SetAlpha(fAlpha);
}
