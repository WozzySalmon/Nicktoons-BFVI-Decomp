// The button prompts' data.
#include <new>
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"
#include "game/GUICommon.h"
#include "game/AButtonPromptManager.h"

AButtonPromptManager *AButtonPromptManager::ms_pSingleton = TNULL;

extern const AButtonPromptManager::Prompt g_aButtonPrompts0[] = { { 0, 1, 0 } };
extern const AButtonPromptManager::Prompt g_aButtonPrompts1[] = { { 0, 1, 0 }, { 0, 0, 1 } };
extern const AButtonPromptManager::Prompt g_aButtonPrompts2[] = { { 0, 0, 2 } };
extern const AButtonPromptManager::Prompt g_aButtonPrompts3[] = { { 5, 0x26, 4 }, { 5, 0x25, 5 }, { 5, 0, 6 } };
extern const AButtonPromptManager::Prompt g_aButtonPrompts4[] = { { 6, 0, 6 } };
extern const AButtonPromptManager::Prompt g_aButtonPrompts5[] = { { 9, 0x2C, 0xC } };
extern const AButtonPromptManager::Prompt g_aButtonPrompts6[] = { { 9, 1, 0xD } };
extern const AButtonPromptManager::Prompt g_aButtonPrompts7[] = { { 9, 0x2D, 0xE } };
extern const AButtonPromptManager::Prompt g_aButtonPrompts8[] = { { 9, 0x2E, 0xF } };
extern const AButtonPromptManager::Prompt g_aButtonPrompts9[] = { { 9, 0, 1 } };
extern const AButtonPromptManager::Prompt g_aButtonPrompts10[] = { { 0, 1, 0x12 }, { 0, 0, 6 } };
extern const AButtonPromptManager::Prompt g_aButtonPrompts11[] = { { 2, 7, 0x13 } };

extern const AButtonPromptManager::Set g_aButtonPromptSets[] = {
    { g_aButtonPrompts0, sizeof(g_aButtonPrompts0) / sizeof(g_aButtonPrompts0[0]) },
    { g_aButtonPrompts1, sizeof(g_aButtonPrompts1) / sizeof(g_aButtonPrompts1[0]) },
    { g_aButtonPrompts2, sizeof(g_aButtonPrompts2) / sizeof(g_aButtonPrompts2[0]) },
    { g_aButtonPrompts3, sizeof(g_aButtonPrompts3) / sizeof(g_aButtonPrompts3[0]) },
    { g_aButtonPrompts4, sizeof(g_aButtonPrompts4) / sizeof(g_aButtonPrompts4[0]) },
    { g_aButtonPrompts5, sizeof(g_aButtonPrompts5) / sizeof(g_aButtonPrompts5[0]) },
    { g_aButtonPrompts6, sizeof(g_aButtonPrompts6) / sizeof(g_aButtonPrompts6[0]) },
    { g_aButtonPrompts7, sizeof(g_aButtonPrompts7) / sizeof(g_aButtonPrompts7[0]) },
    { g_aButtonPrompts8, sizeof(g_aButtonPrompts8) / sizeof(g_aButtonPrompts8[0]) },
    { g_aButtonPrompts9, sizeof(g_aButtonPrompts9) / sizeof(g_aButtonPrompts9[0]) },
    { g_aButtonPrompts10, sizeof(g_aButtonPrompts10) / sizeof(g_aButtonPrompts10[0]) },
    { g_aButtonPrompts11, sizeof(g_aButtonPrompts11) / sizeof(g_aButtonPrompts11[0]) },
};

AButtonPromptManager::AButtonPromptManager()
{
    LoadTRB();
}

AButtonPromptManager::~AButtonPromptManager()
{
    UnloadTRB();
}

void AButtonPromptManager::LoadTRB()
{
    TString8 strFile("data/gui/promptdisplaydata.trb");
    m_pTRB = new TTRB();
    if (m_pTRB->Load(strFile.GetBuffer(), 0) != TTRB::ERROR_OK)
        return;
    m_pData = static_cast<Data *>(m_pTRB->GetSymbolAddress("Main"));
}

void AButtonPromptManager::UnloadTRB()
{
    if (m_pTRB)
        delete m_pTRB;
    m_pTRB = TNULL;
    m_pData = TNULL;
}

const AButtonPromptManager::Set *GetButtonPromptSet(TINT a_iSet)
{
    return &g_aButtonPromptSets[a_iSet];
}
