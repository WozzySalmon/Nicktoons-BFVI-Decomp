// Unit 0x7F110A9C-0x7F110EAC: APlayerDebugDisplay (include/game/APlayerDebugDisplay.h).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/APlayerEntity.h"
#include "toshi/T2GUIFont.h"
#include "game/APlayer.h"
#include "game/APlayerDebugDisplay.h"
#include "game/APlayerManager.h"
#include "game/AFontManager.h"


APlayerDebugDisplay *APlayerDebugDisplay::ms_pSingleton = TNULL;

APlayerDebugDisplay::APlayerDebugDisplay()
{
    for (TINT i = 0; i < NUM_LINES; i++) {
        m_aTexts[i].SetFont(g_pRekordFont, 0.0f);
        m_aTexts[i].SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
        m_aTexts[i].SetAlign(T2GUIFont::ALIGN_Center);
        m_aTexts[i].SetHeight(g_pRekordFont->GetLineHeight());
        m_aTexts[i].SetColour(-1);
        m_aTexts[i].SetVisible(TTRUE);
        m_aTexts[i].SetTransform(0.0f, g_pRekordFont->GetLineHeight() * (TFLOAT)(i + 1), 0.0f);
        AddChildTail(&m_aTexts[i]);
    }
    SetGroups(1);
}

APlayerDebugDisplay::~APlayerDebugDisplay() {}

void APlayerDebugDisplay::Tick(TFLOAT a_fDeltaTime)
{
    TINT iMaxHealth = APlayerEntity::ms_pData->m_iMaxHealth;
    TINT iController = -1;
    for (TINT i = 0; i < NUM_LINES; i++) {
        APlayer *pPlayer = APlayerManager::ms_pSingleton->GetPlayerAt(i);
        if (pPlayer) {
            TFLOAT fMaxEnergy = pPlayer->GetMaxEnergy();
            // "Player %d: Health %d/%d : Power %.1f/%.0f"
            m_aStrings[i].Format(TS16_LITERAL("\000P\000l\000a\000y\000e\000r\000 \000%\000d\000:\000 \000H\000e\000a\000l\000t\000h\000 \000%\000d\000/\000%\000d\000 \000:\000 \000P\000o\000w\000e\000r\000 \000%\000.\0001\000f\000/\000%\000.\0000\000f\000"), i + 1, pPlayer->m_iHealth, iMaxHealth, pPlayer->m_fEnergy,
                                 fMaxEnergy);
            m_aTexts[i].SetText(m_aStrings[i].GetBuffer());
            m_aTexts[i].SetWidth(g_pRekordFont->GetTextWidth(m_aStrings[i].GetBuffer(), 1.0f));
            iController = pPlayer->GetController().GetIndex();
        } else {
            // "Player %d: Controller %d Press Start"
            m_aStrings[i].Format(TS16_LITERAL("\000P\000l\000a\000y\000e\000r\000 \000%\000d\000:\000 \000C\000o\000n\000t\000r\000o\000l\000l\000e\000r\000 \000%\000d\000 \000P\000r\000e\000s\000s\000 \000S\000t\000a\000r\000t\000"), i + 1, iController == 0 ? 2 : 1);
            m_aTexts[i].SetText(m_aStrings[i].GetBuffer());
            m_aTexts[i].SetWidth(g_pRekordFont->GetTextWidth(m_aStrings[i].GetBuffer(), 1.0f));
        }
    }
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT APlayerDebugDisplay_Stripped()
{
    return -1.0f;
}
