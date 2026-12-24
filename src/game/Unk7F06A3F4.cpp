// A list of values one of which is chosen.
#include <new>
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/PoolBlocks.h"
#include "game/SoundFunctions.h"
#include "game/AFontManager.h"
#include "game/TUnk7F0665A4.h"
#include "game/TUnk7F06A4D8.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk7F0726C4.h"
#include "game/AGUIManager.h"

extern T2GlobalAllocator lbl_80136388;

TUnk7F06A4D8::TUnk7F06A4D8(TINT a_iNumVisible, const TUnk7F06A4D8Style *a_pStyle)
    : m_aVisible(&lbl_80136388, a_iNumVisible, a_iNumVisible), m_aEntries(&lbl_80136388, 40, 40), m_pStyle(a_pStyle),
      m_iChosen(-1), m_pLastController(TNULL), m_bActive(TTRUE)
{
    Init();
}

TUnk7F06A4D8::~TUnk7F06A4D8()
{
    TINT iNumEntries = m_aEntries.Size();
    m_oValues.RemoveSelf();
    for (TINT i = 0; i < iNumEntries; i++) {
        m_aEntries.At(i).m_pElement->RemoveSelf();
        delete m_aEntries.At(i).m_pElement;
    }
    for (TINT i = 0; i < NUM_ARROWS; i++)
        m_aArrows[i].RemoveSelf();
}

void TUnk7F06A4D8::Init()
{
    TINT iNumVisible = m_aVisible.Capacity();
    for (TINT i = 0; i < iNumVisible; i++) {
        TINT iValue = i;
        m_aVisible.PushBack(iValue);
    }
    m_oValues.SetAnchors(4, 4);
    AddChildTail(&m_oValues);
}

void TUnk7F06A4D8::SetActive(TBOOL a_bActive)
{
    m_bActive = a_bActive;
    UpdateColours();
}

void TUnk7F06A4D8::Tick(TFLOAT a_fDeltaTime)
{
    if (m_bActive) {
        m_oInput.Update(a_fDeltaTime);
        Layout();
        UpdateInput(a_fDeltaTime);
        UpdateColours();
        T2GUIElement::Tick(a_fDeltaTime);
    }
}

void TUnk7F06A4D8::ChoosePrevious()
{
    if (!m_aVisible.IsEmpty()) {
        TINT iNumVisible = m_aVisible.Size();
        TINT iNumEntries = m_aEntries.Size();
        if (IsFirst() == TTRUE) {
            // Shows the ones before.
            for (TINT i = 0; i < iNumVisible; i++) {
                m_aEntries.At(m_aVisible.At(i)).m_pElement->RemoveSelf();
                m_aVisible.At(i)--;
                TMath::Wrap(m_aVisible[i], 0, iNumEntries - 1);
                m_oValues.AddChildTail(m_aEntries.At(m_aVisible.At(i)).m_pElement);
            }
        } else {
            do {
                m_iChosen--;
                TMath::Wrap(m_iChosen, 0, iNumVisible - 1);
            } while (!m_aEntries.At(m_aVisible.At(m_iChosen)).m_bEnabled);
        }
        if (!m_aEntries.At(m_aVisible.At(m_iChosen)).m_bEnabled)
            ChoosePrevious();
        else
            fn_7F015A34(7, -1);
        Layout();
    }
}

void TUnk7F06A4D8::ChooseNext(TBOOL a_bSound)
{
    if (!m_aVisible.IsEmpty()) {
        TINT iNumVisible = m_aVisible.Size();
        TINT iNumEntries = m_aEntries.Size();
        if (IsLast() == TTRUE) {
            // Shows the ones after.
            for (TINT i = 0; i < iNumVisible; i++) {
                m_aEntries.At(m_aVisible.At(i)).m_pElement->RemoveSelf();
                m_aVisible.At(i)++;
                TMath::Wrap(m_aVisible[i], 0, iNumEntries - 1);
                m_oValues.AddChildTail(m_aEntries.At(m_aVisible.At(i)).m_pElement);
            }
        } else {
            do {
                m_iChosen++;
                TMath::Wrap(m_iChosen, 0, iNumVisible - 1);
            } while (!m_aEntries.At(m_aVisible.At(m_iChosen)).m_bEnabled);
        }
        if (!m_aEntries.At(m_aVisible.At(m_iChosen)).m_bEnabled)
            ChooseNext(TTRUE);
        else if (a_bSound == TTRUE)
            fn_7F015A34(7, -1);
        Layout();
    }
}

TBOOL TUnk7F06A4D8::IsFirst()
{
    if (m_iChosen == 0)
        return TTRUE;
    for (TINT i = 0; i < m_iChosen; i++) {
        if (m_aEntries.At(m_aVisible.At(i)).m_bEnabled == TTRUE)
            return TFALSE;
    }
    return TTRUE;
}

TBOOL TUnk7F06A4D8::IsLast()
{
    TINT iNumVisible = m_aVisible.Size();
    if (iNumVisible == 1) {
        if (m_iChosen == -1)
            m_iChosen = 0;
    } else {
        TINT iChosen = m_iChosen;
        if (iChosen == -1)
            iChosen = 0;
        for (TINT i = iChosen + 1; i < iNumVisible; i++) {
            if (m_aEntries.At(m_aVisible.At(i)).m_bEnabled == TTRUE)
                return TFALSE;
        }
    }
    return TTRUE;
}

void TUnk7F06A4D8::UpdateColours()
{
    if (m_aEntries.Size() != 0) {
        TINT iNumVisible = m_aVisible.Size();
        for (TINT i = 0; i < iNumVisible; i++) {
            TINT iValue = m_aVisible.At(i);
            TUnk7F06A4D8Entry &rEntry = m_aEntries.At(iValue);
            T2GUIElement *pElement = rEntry.m_pElement;
            if (m_bActive == TTRUE) {
                if (!rEntry.m_bOwnColour) {
                    if (m_iChosen == i)
                        pElement->SetColour(PackColour(m_pStyle->m_afSelectedChosenColour[0], m_pStyle->m_afSelectedChosenColour[1], m_pStyle->m_afSelectedChosenColour[2], 1.0f));
                    else if (rEntry.m_bEnabled == TTRUE)
                        pElement->SetColour(PackColour(m_pStyle->m_afHighlightedColour[0], m_pStyle->m_afHighlightedColour[1], m_pStyle->m_afHighlightedColour[2], 1.0f));
                    else
                        pElement->SetColour(PackColour(m_pStyle->m_afSelectedDisabledColour[0], m_pStyle->m_afSelectedDisabledColour[1], m_pStyle->m_afSelectedDisabledColour[2], 1.0f));
                }
                for (TINT j = 0; j < NUM_ARROWS; j++)
                    m_aArrows[j].SetColour(PackColour(m_pStyle->m_afSelectedChosenColour[0], m_pStyle->m_afSelectedChosenColour[1], m_pStyle->m_afSelectedChosenColour[2], 1.0f));
            } else {
                if (!rEntry.m_bOwnColour) {
                    if (m_iChosen == i)
                        pElement->SetColour(PackColour(m_pStyle->m_afChosenColour[0], m_pStyle->m_afChosenColour[1], m_pStyle->m_afChosenColour[2], 1.0f));
                    else if (rEntry.m_bEnabled == TTRUE)
                        pElement->SetColour(PackColour(m_pStyle->m_afColour[0], m_pStyle->m_afColour[1], m_pStyle->m_afColour[2], 1.0f));
                    else
                        pElement->SetColour(PackColour(m_pStyle->m_afDisabledColour[0], m_pStyle->m_afDisabledColour[1], m_pStyle->m_afDisabledColour[2], 1.0f));
                }
                for (TINT j = 0; j < NUM_ARROWS; j++)
                    m_aArrows[j].SetColour(PackColour(m_pStyle->m_afChosenColour[0], m_pStyle->m_afChosenColour[1], m_pStyle->m_afChosenColour[2], 1.0f));
            }
        }
    }
}

void TUnk7F06A4D8::AddValue(const TWCHAR *a_wszText, TBOOL a_bEnabled)
{
    TUnk7F071B74 *pText = new (g_apPoolBlocks[0]) TUnk7F071B74(&AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk04);
    T2GUIFont *pFont = AFontManager::GetFont(m_pStyle->m_iFont);
    pText->SetFont(pFont, pFont->GetTextWidth(a_wszText, 1.0f));
    pText->ShowText(a_wszText, TTRUE);
    TUnk7F06A4D8Entry oEntry;
    oEntry.m_pElement = pText;
    oEntry.m_bOwnColour = TFALSE;
    m_aEntries.PushBack(oEntry);
    SetValueEnabled(a_bEnabled, m_aEntries.Size() - 1);
}

void TUnk7F06A4D8::AddValue(const TWCHAR *a_wszText1, const TWCHAR *a_wszText2, TBOOL a_bEnabled)
{
    TUnk7F0726C4 *pTexts = new (g_apPoolBlocks[0]) TUnk7F0726C4();
    pTexts->SetTexts(a_wszText1, a_wszText2);
    TUnk7F06A4D8Entry oEntry;
    oEntry.m_pElement = pTexts;
    oEntry.m_bOwnColour = TFALSE;
    m_aEntries.PushBack(oEntry);
    SetValueEnabled(a_bEnabled, m_aEntries.Size() - 1);
}

void TUnk7F06A4D8::SetValueEnabled(TBOOL a_bEnabled, TINT a_iValue)
{
    m_aEntries.Size();
    m_aEntries.At(a_iValue).m_bEnabled = a_bEnabled;
}

void TUnk7F06A4D8::Choose(TINT a_iValue)
{
    do {
        ChooseNext(TFALSE);
    } while (m_aVisible.At(m_iChosen) != a_iValue);
}
