// The message that a costume can be bought.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TString16.h"
#include "toshi/TStringManager.h"
#include "game/ALocaleString.h"
#include "game/GUICommon.h"
#include "toshi/T2GUITextureSectionManager.h"
#include "game/APickupCount.h"
#include "game/ACostumeCostMessage.h"
#include "game/APlayerHud.h"
#include "game/AGUIManager.h"

// The texts of the message; the number has none.
extern const TINT g_aiCostumeTexts[ACostumeCostMessage::NUM_TEXTS] = { ALocaleString::PICKUPPOPUP_Collect, -1, ALocaleString::PICKUPPOPUP_More, ALocaleString::PICKUPPOPUP_Unlock };

ACostumeCostMessage::ACostumeCostMessage()
    : AGUIFrame(TFALSE, TFALSE, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame)
{
}

ACostumeCostMessage::~ACostumeCostMessage()
{
    for (TINT i = 0; i < NUM_ICONS; i++)
        m_aIcons[i].RemoveSelf();
    for (TINT i = 0; i < NUM_TEXTS; i++)
        m_aTexts[i].RemoveSelf();
    for (TINT i = 0; i < NUM_ROWS; i++)
        m_aRows[i].RemoveSelf();
}

void ACostumeCostMessage::Show(TINT a_iCount, TINT a_iPickup, TINT a_iTrophy)
{
    SetValues(a_iCount, a_iPickup, a_iTrophy);
    AddToRow(ROW_First, &m_aTexts[0], TTRUE, 0.0f);
    AddToRow(ROW_First, &m_aTexts[1], TFALSE, 7.0f);
    AddToRow(ROW_First, &m_aTexts[2], TFALSE, 7.0f);
    AddToRow(ROW_First, &m_aIcons[0], TFALSE, AGUIManager::ms_pSingleton->m_pData->m_fCounterGap);
    AddToRow(ROW_Second, &m_aTexts[3], TTRUE, 0.0f);
    AddToRow(ROW_Second, &m_aIcons[1], TFALSE, AGUIManager::ms_pSingleton->m_pData->m_fCounterGap);
    UpdateLayout();
}

void ACostumeCostMessage::SetValues(TINT a_iCount, TINT a_iPickup, TINT a_iTrophy)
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
    m_aIcons[0].SetMaterial(pSection, TTRUE);
    pSection = T2GUITextureSectionManager::GetTextureSection(APlayerHud::ms_pSingleton->GetFacePicture(a_iTrophy, 0));
    m_aIcons[1].SetMaterial(pSection, TTRUE);
    TFLOAT fWidth, fHeight;
    m_aIcons[1].GetDimensions(fWidth, fHeight);
    m_aIcons[1].SetDimensions(fWidth * AGUIManager::ms_pSingleton->m_pData->m_fCounterPictureScale, fHeight * AGUIManager::ms_pSingleton->m_pData->m_fCounterPictureScale);
    m_aTexts[1].GetDimensions(fWidth, fHeight);
    m_aTexts[1].SetFixedSize(TTRUE, fWidth * AGUIManager::ms_pSingleton->m_pData->m_fCounterNumberScale, fHeight * AGUIManager::ms_pSingleton->m_pData->m_fCounterNumberScale);
    m_aTexts[1].SetScale(AGUIManager::ms_pSingleton->m_pData->m_fCounterNumberScale);
}

void ACostumeCostMessage::AddToRow(TINT a_iRow, T2GUIElement *a_pElement, TBOOL a_bFirst, TFLOAT a_fGap)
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
    a_pElement->SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLELEFT);
    m_aRows[a_iRow].SetDimensions(fX + fElementWidth + a_fGap, TMath::Max(fHeight, fElementHeight));
}

void ACostumeCostMessage::UpdateLayout()
{
    m_aRows[ROW_First].SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_TOPCENTER);
    m_aRows[ROW_Second].SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_BOTTOMCENTER);
    SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_BOTTOMCENTER);
    m_aRows[ROW_Both].AddChildTail(&m_aRows[ROW_First]);
    m_aRows[ROW_Both].AddChildTail(&m_aRows[ROW_Second]);
    AddChildTail(&m_aRows[ROW_Both]);
    TFLOAT afWidths[NUM_ROWS];
    TFLOAT afHeights[NUM_ROWS];
    for (TINT i = 0; i < NUM_ROWS; i++)
        m_aRows[i].GetDimensions(afWidths[i], afHeights[i]);
    m_aRows[ROW_Both].SetDimensions(TMath::Max(afWidths[0], afWidths[1]), afHeights[0] + afHeights[1]);

    const AGUIMenuStyle &rStyle = AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle;
    m_aRows[ROW_Both].GetDimensions(afWidths[0], afHeights[0]);
    AGUIManager::ms_pSingleton->GetSafeArea()->GetDimensions(afWidths[1], afHeights[1]);
    SetDimensions(afWidths[1] * AGUIManager::ms_pSingleton->m_pData->m_fCounterWidth + rStyle.m_fMargin, afHeights[0] + rStyle.m_fBottom + rStyle.m_fTop);
    SetStyle(&AGUIManager::ms_pSingleton->m_pData->m_oMessageFrame);
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(this);
}

void ACostumeCostMessage::SetAlpha(TFLOAT a_fAlpha)
{
    for (TINT i = 0; i < NUM_ICONS; i++)
        m_aIcons[i].SetAlpha(a_fAlpha);
    for (TINT i = 0; i < NUM_TEXTS; i++)
        m_aTexts[i].SetAlpha(a_fAlpha);
    for (TINT i = 0; i < NUM_ROWS; i++)
        m_aRows[i].SetAlpha(a_fAlpha);
}
