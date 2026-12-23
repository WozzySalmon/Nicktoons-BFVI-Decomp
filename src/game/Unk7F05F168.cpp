// The keys of the cheat screen.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "game/GUICommon.h"
#include "game/SoundFunctions.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk7F05F168.h"
#include "game/TUnk80135098.h"
#include "game/TUnk80135224.h"

TUnk7F05F168::TUnk7F05F168()
    : m_pFrameStyle(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC)
{
    Init();
}

TUnk7F05F168::~TUnk7F05F168()
{
}

void TUnk7F05F168::Select()
{
    TUnk7F0683D0::Select();
}

void TUnk7F05F168::Deselect()
{
    TUnk7F0683D0::Deselect();
}

void TUnk7F05F168::SetEnabled(TBOOL a_bEnabled)
{
    if (a_bEnabled == TTRUE) {
        m_oNormal.RemoveSelf();
        AddChildHead(&m_oOver);
    } else {
        m_oOver.RemoveSelf();
        AddChildHead(&m_oNormal);
    }
    TUnk7F0683D0::SetEnabled(a_bEnabled);
}

void TUnk7F05F168::Init()
{
    T2GUITextureSection *pNormal = T2GUITextureSectionManager::GetTextureSection("CheatNormal");
    T2GUITextureSection *pOver = T2GUITextureSectionManager::GetTextureSection("CheatOver");
    m_oNormal.Unk7F18DCA0(pNormal, TFALSE);
    m_oOver.Unk7F18DCA0(pOver, TFALSE);
    m_oNormal.SetDimensions(pNormal->GetWidth(), pNormal->GetHeight());
    m_oOver.SetDimensions(pOver->GetWidth(), pOver->GetHeight());
    AddChildHead(&m_oNormal);
    UpdateSize();
}

void TUnk7F05F168::SetKeyText(const TWCHAR *a_wszText)
{
    SetText(a_wszText);
    SetStyle(m_pFrameStyle);
    UpdateSize();
}

void TUnk7F05F168::UpdateSize()
{
    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    SetDimensions(pData->m_vUnk6DC.x, pData->m_vUnk6DC.y);
}

TUnk7F05F4C0::TUnk7F05F4C0()
    : m_oTable(NUM_ROWS, NUM_COLUMNS, TUnk80135224::ms_pSingleton->m_pUnk58->m_fUnk6E4, TUnk80135224::ms_pSingleton->m_pUnk58->m_fUnk6E8)
{
    Reset();
    Init();
}

TUnk7F05F4C0::~TUnk7F05F4C0()
{
    for (TINT iRow = 0; iRow < NUM_ROWS; iRow++) {
        for (TINT iColumn = 0; iColumn < NUM_COLUMNS; iColumn++)
            m_oTable.RemoveElement(&m_aKeys[iRow * NUM_COLUMNS + iColumn].m_oButton);
    }
    m_oTable.RemoveSelf();
}

void TUnk7F05F4C0::Init()
{
    TStringManager::String16Copy(m_aKeys[0].m_awText, TS16_LITERAL("\0001\000"), -1);
    TStringManager::String16Copy(m_aKeys[1].m_awText, TS16_LITERAL("\0002\000"), -1);
    TStringManager::String16Copy(m_aKeys[2].m_awText, TS16_LITERAL("\0003\000"), -1);
    TStringManager::String16Copy(m_aKeys[3].m_awText, TS16_LITERAL("\0004\000"), -1);
    TStringManager::String16Copy(m_aKeys[4].m_awText, TS16_LITERAL("\0005\000"), -1);
    TStringManager::String16Copy(m_aKeys[5].m_awText, TS16_LITERAL("\0006\000"), -1);
    TStringManager::String16Copy(m_aKeys[6].m_awText, TS16_LITERAL("\0007\000"), -1);
    TStringManager::String16Copy(m_aKeys[7].m_awText, TS16_LITERAL("\0008\000"), -1);
    TStringManager::String16Copy(m_aKeys[8].m_awText, TS16_LITERAL("\0009\000"), -1);
    for (TINT i = 0; i < NUM_KEYS; i++)
        m_aKeys[i].m_oButton.SetKeyText(m_aKeys[i].m_awText);
    for (TINT iRow = 0; iRow < NUM_ROWS; iRow++) {
        for (TINT iColumn = 0; iColumn < NUM_COLUMNS; iColumn++)
            m_oTable.AddElement(&m_aKeys[iRow * NUM_COLUMNS + iColumn].m_oButton, iRow, iColumn);
    }
    m_oTable.Tick(0.0f);
    TFLOAT fWidth, fHeight;
    m_oTable.GetDimensions(fWidth, fHeight);
    SetDimensions(fWidth, fHeight);
    AddChildTail(&m_oTable);
    UpdatePosition();
    TUnk80135098::ms_pSingleton->Unk7F00A374(9);
    m_oInput.Unk7F00976C(2, TFALSE, -1.0f);
    m_oInput.Unk7F00976C(3, TFALSE, -1.0f);
    m_oInput.Unk7F00976C(4, TFALSE, -1.0f);
    m_oInput.Unk7F00976C(5, TFALSE, -1.0f);
    m_oInput.Unk7F00976C(1, TFALSE, -1.0f);
    UpdateKeys();
}

void TUnk7F05F4C0::Tick(TFLOAT a_fDeltaTime)
{
    UpdateInput(a_fDeltaTime);
    UpdateKeys();
    TUnk7F18BD34::Tick(a_fDeltaTime);
}

void TUnk7F05F4C0::UpdateKeys()
{
    for (TINT iRow = 0; iRow < NUM_ROWS; iRow++) {
        for (TINT iColumn = 0; iColumn < NUM_COLUMNS; iColumn++) {
            if (iRow == m_iRow && iColumn == m_iColumn) {
                if (!m_aKeys[iRow * NUM_COLUMNS + iColumn].m_oButton.m_bEnabled)
                    m_aKeys[iRow * NUM_COLUMNS + iColumn].m_oButton.SetEnabled(TTRUE);
            } else {
                m_aKeys[iRow * NUM_COLUMNS + iColumn].m_oButton.SetEnabled(TFALSE);
            }
        }
    }
}

void TUnk7F05F4C0::UpdateInput(TFLOAT a_fDeltaTime)
{
    m_oInput.Unk7F008E50(a_fDeltaTime);
    if (m_oInput.Unk7F0097D0(2) == TTRUE) {
        m_iRow--;
        m_iRow = TMath::Max(0, m_iRow);
        PlayMoveSound();
    } else if (m_oInput.Unk7F0097D0(3) == TTRUE) {
        m_iRow++;
        m_iRow = TMath::Min(NUM_ROWS - 1, m_iRow);
        PlayMoveSound();
    } else if (m_oInput.Unk7F0097D0(4) == TTRUE) {
        m_iColumn--;
        m_iColumn = TMath::Max(0, m_iColumn);
        PlayMoveSound();
    } else if (m_oInput.Unk7F0097D0(5) == TTRUE) {
        m_iColumn++;
        m_iColumn = TMath::Min(NUM_COLUMNS - 1, m_iColumn);
        PlayMoveSound();
    }
    if (m_oInput.Unk7F0097D0(1) == TTRUE)
        m_iPressed = m_iRow * NUM_COLUMNS + m_iColumn + 1;
    else
        m_iPressed = -1;
}

void TUnk7F05F4C0::UpdatePosition()
{
    m_oTable.Tick(0.0f);
    TFLOAT fWidth, fHeight;
    m_oTable.GetDimensions(fWidth, fHeight);
    TFLOAT fKeyWidth, fKeyHeight;
    m_aKeys[0].m_oButton.GetDimensions(fKeyWidth, fKeyHeight);
    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    TFLOAT fX = -fWidth * 0.5f + fKeyWidth * 0.5f + pData->m_fUnk6E8 * 0.5f;
    TFLOAT fY = -fHeight * 0.5f + fKeyHeight * 0.5f + pData->m_fUnk6E4 * 0.5f;
    m_oTable.m_oTransform.SetTranslation(fX, fY);
}

void TUnk7F05F4C0::PlayMoveSound()
{
    fn_7F015A34(2, -1);
}

void TUnk7F05F4C0::Reset()
{
    m_iRow = 0;
    m_iColumn = 0;
    m_iPressed = -1;
}
