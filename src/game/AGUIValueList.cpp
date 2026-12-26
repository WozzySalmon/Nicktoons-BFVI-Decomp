// A list of values one of which is chosen.
#include <new>
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/PoolBlocks.h"
#include "game/SoundFunctions.h"
#include "game/AFontManager.h"
#include "game/GUIHelpers.h"
#include "game/AGUIValueList.h"
#include "game/AGUIText.h"
#include "game/AGUIDoubleText.h"
#include "game/AGUIManager.h"


AGUIValueList::AGUIValueList(TINT a_iNumVisible, const AGUIValueListStyle *a_pStyle)
    : m_aVisible(&g_oGlobalAllocator, a_iNumVisible, a_iNumVisible), m_aEntries(&g_oGlobalAllocator, 40, 40), m_pStyle(a_pStyle),
      m_iChosen(-1), m_pLastController(TNULL), m_bActive(TTRUE)
{
    Init();
}

AGUIValueList::~AGUIValueList()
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

void AGUIValueList::Init()
{
    TINT iNumVisible = m_aVisible.Capacity();
    for (TINT i = 0; i < iNumVisible; i++) {
        TINT iValue = i;
        m_aVisible.PushBack(iValue);
    }
    m_oValues.SetAnchors(T2GUIATTACHMENT_MIDDLECENTER, T2GUIATTACHMENT_MIDDLECENTER);
    AddChildTail(&m_oValues);
}

void AGUIValueList::SetActive(TBOOL a_bActive)
{
    m_bActive = a_bActive;
    UpdateColours();
}

void AGUIValueList::Tick(TFLOAT a_fDeltaTime)
{
    if (m_bActive) {
        m_oInput.Update(a_fDeltaTime);
        Layout();
        UpdateInput(a_fDeltaTime);
        UpdateColours();
        T2GUIElement::Tick(a_fDeltaTime);
    }
}

void AGUIValueList::ChoosePrevious()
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
            PlaySound(7, -1);
        Layout();
    }
}

void AGUIValueList::ChooseNext(TBOOL a_bSound)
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
            PlaySound(7, -1);
        Layout();
    }
}

TBOOL AGUIValueList::IsFirst()
{
    if (m_iChosen == 0)
        return TTRUE;
    for (TINT i = 0; i < m_iChosen; i++) {
        if (m_aEntries.At(m_aVisible.At(i)).m_bEnabled == TTRUE)
            return TFALSE;
    }
    return TTRUE;
}

TBOOL AGUIValueList::IsLast()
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

void AGUIValueList::UpdateColours()
{
    if (m_aEntries.Size() != 0) {
        TINT iNumVisible = m_aVisible.Size();
        for (TINT i = 0; i < iNumVisible; i++) {
            TINT iValue = m_aVisible.At(i);
            AGUIValueListEntry &rEntry = m_aEntries.At(iValue);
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

void AGUIValueList::AddValue(const TWCHAR *a_wszText, TBOOL a_bEnabled)
{
    AGUIText *pText = new (g_apPoolBlocks[0]) AGUIText(&AGUIManager::ms_pSingleton->m_pData->m_oDefaultText);
    T2GUIFont *pFont = AFontManager::GetFont(m_pStyle->m_iFont);
    pText->SetFont(pFont, pFont->GetTextWidth(a_wszText, 1.0f));
    pText->ShowText(a_wszText, TTRUE);
    AGUIValueListEntry oEntry;
    oEntry.m_pElement = pText;
    oEntry.m_bOwnColour = TFALSE;
    m_aEntries.PushBack(oEntry);
    SetValueEnabled(a_bEnabled, m_aEntries.Size() - 1);
}

void AGUIValueList::AddValue(const TWCHAR *a_wszText1, const TWCHAR *a_wszText2, TBOOL a_bEnabled)
{
    AGUIDoubleText *pTexts = new (g_apPoolBlocks[0]) AGUIDoubleText();
    pTexts->SetTexts(a_wszText1, a_wszText2);
    AGUIValueListEntry oEntry;
    oEntry.m_pElement = pTexts;
    oEntry.m_bOwnColour = TFALSE;
    m_aEntries.PushBack(oEntry);
    SetValueEnabled(a_bEnabled, m_aEntries.Size() - 1);
}

void AGUIValueList::SetValueEnabled(TBOOL a_bEnabled, TINT a_iValue)
{
    m_aEntries.Size();
    m_aEntries.At(a_iValue).m_bEnabled = a_bEnabled;
}

void AGUIValueList::Choose(TINT a_iValue)
{
    do {
        ChooseNext(TFALSE);
    } while (m_aVisible.At(m_iChosen) != a_iValue);
}
