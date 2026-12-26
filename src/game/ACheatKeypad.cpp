// The keys of the cheat screen.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "game/AInputMap.h"
#include "game/GUICommon.h"
#include "game/SoundFunctions.h"
#include "toshi/T2GUITextureSectionManager.h"
#include "game/ACheatKey.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"

ACheatKey::ACheatKey()
    : m_pFrameStyle(&AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame)
{
    Init();
}

ACheatKey::~ACheatKey()
{
}

void ACheatKey::Select()
{
    AGUIButton::Select();
}

void ACheatKey::Deselect()
{
    AGUIButton::Deselect();
}

void ACheatKey::SetEnabled(TBOOL a_bEnabled)
{
    if (a_bEnabled == TTRUE) {
        m_oNormal.RemoveSelf();
        AddChildHead(&m_oOver);
    } else {
        m_oOver.RemoveSelf();
        AddChildHead(&m_oNormal);
    }
    AGUIButton::SetEnabled(a_bEnabled);
}

void ACheatKey::Init()
{
    T2GUITextureSection *pNormal = T2GUITextureSectionManager::GetTextureSection("CheatNormal");
    T2GUITextureSection *pOver = T2GUITextureSectionManager::GetTextureSection("CheatOver");
    m_oNormal.SetMaterial(pNormal, TFALSE);
    m_oOver.SetMaterial(pOver, TFALSE);
    m_oNormal.SetDimensions(pNormal->GetWidth(), pNormal->GetHeight());
    m_oOver.SetDimensions(pOver->GetWidth(), pOver->GetHeight());
    AddChildHead(&m_oNormal);
    UpdateSize();
}

void ACheatKey::SetKeyText(const TWCHAR *a_wszText)
{
    SetText(a_wszText);
    SetStyle(m_pFrameStyle);
    UpdateSize();
}

void ACheatKey::UpdateSize()
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    SetDimensions(pData->m_vCheatKeySize.x, pData->m_vCheatKeySize.y);
}

ACheatKeypad::ACheatKeypad()
    : m_oTable(NUM_ROWS, NUM_COLUMNS, AGUIManager::ms_pSingleton->m_pData->m_fCheatKeyGap, AGUIManager::ms_pSingleton->m_pData->m_fCheatKeyColumnGap)
{
    Reset();
    Init();
}

ACheatKeypad::~ACheatKeypad()
{
    for (TINT iRow = 0; iRow < NUM_ROWS; iRow++) {
        for (TINT iColumn = 0; iColumn < NUM_COLUMNS; iColumn++)
            m_oTable.RemoveElement(&m_aKeys[iRow * NUM_COLUMNS + iColumn].m_oButton);
    }
    m_oTable.RemoveSelf();
}

void ACheatKeypad::Init()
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
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_CheatEntry);
    m_oInput.AddMapping(AInputMap::ACTION_Up, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_Down, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_Left, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_Right, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_Confirm, TFALSE, -1.0f);
    UpdateKeys();
}

void ACheatKeypad::Tick(TFLOAT a_fDeltaTime)
{
    UpdateInput(a_fDeltaTime);
    UpdateKeys();
    T2GUIElement::Tick(a_fDeltaTime);
}

void ACheatKeypad::UpdateKeys()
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

void ACheatKeypad::UpdateInput(TFLOAT a_fDeltaTime)
{
    m_oInput.Update(a_fDeltaTime);
    if (m_oInput.IsJustDown(2) == TTRUE) {
        m_iRow--;
        m_iRow = TMath::Max(0, m_iRow);
        PlayMoveSound();
    } else if (m_oInput.IsJustDown(3) == TTRUE) {
        m_iRow++;
        m_iRow = TMath::Min(NUM_ROWS - 1, m_iRow);
        PlayMoveSound();
    } else if (m_oInput.IsJustDown(4) == TTRUE) {
        m_iColumn--;
        m_iColumn = TMath::Max(0, m_iColumn);
        PlayMoveSound();
    } else if (m_oInput.IsJustDown(5) == TTRUE) {
        m_iColumn++;
        m_iColumn = TMath::Min(NUM_COLUMNS - 1, m_iColumn);
        PlayMoveSound();
    }
    if (m_oInput.IsJustDown(1) == TTRUE)
        m_iPressed = m_iRow * NUM_COLUMNS + m_iColumn + 1;
    else
        m_iPressed = -1;
}

void ACheatKeypad::UpdatePosition()
{
    m_oTable.Tick(0.0f);
    TFLOAT fWidth, fHeight;
    m_oTable.GetDimensions(fWidth, fHeight);
    TFLOAT fKeyWidth, fKeyHeight;
    m_aKeys[0].m_oButton.GetDimensions(fKeyWidth, fKeyHeight);
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    TFLOAT fX = -fWidth * 0.5f + fKeyWidth * 0.5f + pData->m_fCheatKeyColumnGap * 0.5f;
    TFLOAT fY = -fHeight * 0.5f + fKeyHeight * 0.5f + pData->m_fCheatKeyGap * 0.5f;
    m_oTable.m_oTransform.SetTranslation(fX, fY);
}

void ACheatKeypad::PlayMoveSound()
{
    PlaySound(2, -1);
}

void ACheatKeypad::Reset()
{
    m_iRow = 0;
    m_iColumn = 0;
    m_iPressed = -1;
}
