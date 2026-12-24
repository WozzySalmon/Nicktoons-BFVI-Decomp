// A list of values one below the other.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/TUnk7F06A4D8.h"

TUnk7F0728C4::TUnk7F0728C4(TINT a_iNumVisible, const TUnk7F06A4D8Style *a_pStyle)
    : TUnk7F06A4D8(a_iNumVisible, a_pStyle)
{
    Init();
}

TUnk7F0728C4::~TUnk7F0728C4()
{
}

void TUnk7F0728C4::Init()
{
    m_oInput.Unk7F00976C(2, TTRUE, g_fRepeatTime);
    m_oInput.Unk7F00976C(3, TTRUE, g_fRepeatTime);
    m_oInput.Unk7F008E50(0.0f);

    m_aArrows[0].Unk7F18DA20(3);
    TVector2 *pPoints0 = m_aArrows[0].GetPoints();
    m_aArrows[0].SetAnchors(1, 1);
    pPoints0[0].Set(-5.0f, 0.0f);
    pPoints0[1].Set(0.0f, -10.0f);
    pPoints0[2].Set(5.0f, 0.0f);

    m_aArrows[1].Unk7F18DA20(3);
    TVector2 *pPoints1 = m_aArrows[1].GetPoints();
    m_aArrows[1].SetAnchors(7, 7);
    pPoints1[0].Set(-5.0f, -10.0f);
    pPoints1[1].Set(0.0f, 0.0f);
    pPoints1[2].Set(5.0f, -10.0f);

    for (TINT i = 0; i < NUM_ARROWS; i++)
        AddChildTail(&m_aArrows[i]);
}

void TUnk7F0728C4::Layout()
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
        pElement->SetAnchors(1, 4);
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

void TUnk7F0728C4::UpdateInput(TFLOAT a_fDeltaTime)
{
    TINT iNumVisible = m_aVisible.Size();
    TINT iNumEntries = m_aEntries.Size();
    if (m_oInput.Unk7F0097D0(2) == TTRUE) {
        if (m_iChosen > 0 || m_aVisible.At(0) != 0)
            ChoosePrevious();
    }
    if (m_oInput.Unk7F0097D0(3) == TTRUE) {
        if (m_iChosen < iNumVisible - 1 || m_aVisible.Data()[iNumVisible - 1] < iNumEntries - 1)
            ChooseNext(TTRUE);
    }
}

void TUnk7F0728C4::UpdateColours()
{
    const TFLOAT fAlpha = 0.2f;
    TUnk7F06A4D8::UpdateColours();
    TINT iNumVisible = m_aVisible.Size();
    TINT iNumEntries = m_aEntries.Size();
    // There is nothing more this way.
    if (m_aVisible.At(0) == 0)
        m_aArrows[ARROW_Previous].SetAlpha(fAlpha);
    if (m_aVisible.Data()[iNumVisible - 1] == iNumEntries - 1)
        m_aArrows[ARROW_Next].SetAlpha(fAlpha);
}
