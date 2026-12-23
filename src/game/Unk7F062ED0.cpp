// The message that a costume can be bought.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TString16.h"
#include "toshi/TStringManager.h"
#include "game/GUICommon.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk7F062698.h"
#include "game/TUnk7F062ED0.h"
#include "game/TUnk7F077878.h"
#include "game/TUnk80135224.h"

// The texts of the message; the number has none.
extern const TINT g_aiCostumeTexts[TUnk7F062ED0::NUM_TEXTS] = { 0x178, -1, 0x179, 0x17A };

TUnk7F062ED0::TUnk7F062ED0()
    : TUnk7F07347C(TFALSE, TFALSE, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374)
{
}

TUnk7F062ED0::~TUnk7F062ED0()
{
    for (TINT i = 0; i < NUM_ICONS; i++)
        m_aIcons[i].RemoveSelf();
    for (TINT i = 0; i < NUM_TEXTS; i++)
        m_aTexts[i].RemoveSelf();
    for (TINT i = 0; i < NUM_ROWS; i++)
        m_aRows[i].RemoveSelf();
}

void TUnk7F062ED0::Show(TINT a_iCount, TINT a_iPickup, TINT a_iTrophy)
{
    SetValues(a_iCount, a_iPickup, a_iTrophy);
    AddToRow(ROW_First, &m_aTexts[0], TTRUE, 0.0f);
    AddToRow(ROW_First, &m_aTexts[1], TFALSE, 7.0f);
    AddToRow(ROW_First, &m_aTexts[2], TFALSE, 7.0f);
    AddToRow(ROW_First, &m_aIcons[0], TFALSE, TUnk80135224::ms_pSingleton->m_pUnk58->m_fUnk888);
    AddToRow(ROW_Second, &m_aTexts[3], TTRUE, 0.0f);
    AddToRow(ROW_Second, &m_aIcons[1], TFALSE, TUnk80135224::ms_pSingleton->m_pUnk58->m_fUnk888);
    UpdateLayout();
}

void TUnk7F062ED0::SetValues(TINT a_iCount, TINT a_iPickup, TINT a_iTrophy)
{
    for (TINT i = 0; i < NUM_TEXTS; i++) {
        if (g_aiCostumeTexts[i] != -1)
            m_aTexts[i].ShowText(T2Locale::ms_pSingleton->GetString(g_aiCostumeTexts[i]), TTRUE);
    }
    TString16 strCount;
    strCount.Format(TS16_LITERAL("\000%\000d\000"), a_iCount);
    m_aTexts[1].ShowText(strCount.GetString(), TTRUE);
    TStringManager::String16Length(strCount.GetString());
    TStringManager::String16Copy(m_awCount, strCount.GetString(), 10);
    m_aTexts[1].ShowText(m_awCount, TTRUE);

    T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection(GetPickupPicture(a_iPickup, 0));
    m_aIcons[0].Unk7F18DCA0(pSection, TTRUE);
    pSection = T2GUITextureSectionManager::GetTextureSection(lbl_8013524C->GetFacePicture(a_iTrophy, 0));
    m_aIcons[1].Unk7F18DCA0(pSection, TTRUE);
    TFLOAT fWidth, fHeight;
    m_aIcons[1].GetDimensions(fWidth, fHeight);
    m_aIcons[1].SetDimensions(fWidth * TUnk80135224::ms_pSingleton->m_pUnk58->m_fUnk880, fHeight * TUnk80135224::ms_pSingleton->m_pUnk58->m_fUnk880);
    m_aTexts[1].GetDimensions(fWidth, fHeight);
    m_aTexts[1].SetFixedSize(TTRUE, fWidth * TUnk80135224::ms_pSingleton->m_pUnk58->m_fUnk884, fHeight * TUnk80135224::ms_pSingleton->m_pUnk58->m_fUnk884);
    m_aTexts[1].SetScale(TUnk80135224::ms_pSingleton->m_pUnk58->m_fUnk884);
}

void TUnk7F062ED0::AddToRow(TINT a_iRow, TUnk7F18BD34 *a_pElement, TBOOL a_bFirst, TFLOAT a_fGap)
{
    if (a_bFirst)
        m_aRows[a_iRow].SetDimensions(0.0f, 0.0f);
    m_aRows[a_iRow].AddChildTail(a_pElement);
    TFLOAT fWidth, fHeight;
    m_aRows[a_iRow].GetDimensions(fWidth, fHeight);
    TFLOAT fElementWidth, fElementHeight;
    a_pElement->GetDimensions(fElementWidth, fElementHeight);
    TFLOAT fX = fWidth;
    a_pElement->m_oTransform.SetTranslation(fX + a_fGap, 0.0f);
    a_pElement->SetAnchors(3, 3);
    m_aRows[a_iRow].SetDimensions(fX + fElementWidth + a_fGap, TMath::Max(fHeight, fElementHeight));
}

void TUnk7F062ED0::UpdateLayout()
{
    m_aRows[ROW_First].SetAnchors(1, 1);
    m_aRows[ROW_Second].SetAnchors(7, 7);
    SetAnchors(7, 7);
    m_aRows[ROW_Both].AddChildTail(&m_aRows[ROW_First]);
    m_aRows[ROW_Both].AddChildTail(&m_aRows[ROW_Second]);
    AddChildTail(&m_aRows[ROW_Both]);
    TFLOAT afWidths[NUM_ROWS];
    TFLOAT afHeights[NUM_ROWS];
    for (TINT i = 0; i < NUM_ROWS; i++)
        m_aRows[i].GetDimensions(afWidths[i], afHeights[i]);
    m_aRows[ROW_Both].SetDimensions(TMath::Max(afWidths[0], afWidths[1]), afHeights[0] + afHeights[1]);

    const TUnk7F06B4D4Style &rStyle = TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk580;
    m_aRows[ROW_Both].GetDimensions(afWidths[0], afHeights[0]);
    TUnk80135224::ms_pSingleton->GetRootElement()->GetDimensions(afWidths[1], afHeights[1]);
    SetDimensions(afWidths[1] * TUnk80135224::ms_pSingleton->m_pUnk58->m_fUnk88C + rStyle.m_fMargin, afHeights[0] + rStyle.m_fBottom + rStyle.m_fTop);
    SetStyle(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk464);
    TUnk80135224::ms_pSingleton->GetRootElement()->AddChildTail(this);
}

void TUnk7F062ED0::SetAlpha(TFLOAT a_fAlpha)
{
    for (TINT i = 0; i < NUM_ICONS; i++)
        m_aIcons[i].SetAlpha(a_fAlpha);
    for (TINT i = 0; i < NUM_TEXTS; i++)
        m_aTexts[i].SetAlpha(a_fAlpha);
    for (TINT i = 0; i < NUM_ROWS; i++)
        m_aRows[i].SetAlpha(a_fAlpha);
}
