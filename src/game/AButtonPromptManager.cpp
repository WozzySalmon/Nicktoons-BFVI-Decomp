// The button prompts' data.
#include <new>
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"
#include "game/AInputMap.h"
#include "game/ALocaleString.h"
#include "game/GUICommon.h"
#include "game/AButtonPromptManager.h"

AButtonPromptManager *AButtonPromptManager::ms_pSingleton = TNULL;

extern const AButtonPromptManager::Prompt g_aButtonPrompts0[] = { { AInputMap::CONTEXT_Menu, AInputMap::ACTION_Confirm, ALocaleString::ButtonPrompt_Confirm } };
extern const AButtonPromptManager::Prompt g_aButtonPrompts1[] = { { AInputMap::CONTEXT_Menu, AInputMap::ACTION_Confirm, ALocaleString::ButtonPrompt_Confirm }, { AInputMap::CONTEXT_Menu, AInputMap::ACTION_Back, ALocaleString::ButtonPrompt_Cancel } };
extern const AButtonPromptManager::Prompt g_aButtonPrompts2[] = { { AInputMap::CONTEXT_Menu, AInputMap::ACTION_Back, ALocaleString::ButtonPrompt_Back } };
extern const AButtonPromptManager::Prompt g_aButtonPrompts3[] = { { AInputMap::CONTEXT_Art, AInputMap::ACTION_PreviousPicture, ALocaleString::ButtonPrompt_Previous }, { AInputMap::CONTEXT_Art, AInputMap::ACTION_NextPicture, ALocaleString::ButtonPrompt_Next }, { AInputMap::CONTEXT_Art, AInputMap::ACTION_Back, ALocaleString::ButtonPrompt_Exit } };
extern const AButtonPromptManager::Prompt g_aButtonPrompts4[] = { { AInputMap::CONTEXT_Credits, AInputMap::ACTION_Back, ALocaleString::ButtonPrompt_Exit } };
extern const AButtonPromptManager::Prompt g_aButtonPrompts5[] = { { AInputMap::CONTEXT_CheatEntry, AInputMap::ACTION_ChooseNumber, ALocaleString::ButtonPrompt_ChooseNumber } };
extern const AButtonPromptManager::Prompt g_aButtonPrompts6[] = { { AInputMap::CONTEXT_CheatEntry, AInputMap::ACTION_Confirm, ALocaleString::ButtonPrompt_EnterNumber } };
extern const AButtonPromptManager::Prompt g_aButtonPrompts7[] = { { AInputMap::CONTEXT_CheatEntry, AInputMap::ACTION_EraseNumber, ALocaleString::ButtonPrompt_EraseNumber } };
extern const AButtonPromptManager::Prompt g_aButtonPrompts8[] = { { AInputMap::CONTEXT_CheatEntry, AInputMap::ACTION_AcceptCode, ALocaleString::ButtonPrompt_AcceptCode } };
extern const AButtonPromptManager::Prompt g_aButtonPrompts9[] = { { AInputMap::CONTEXT_CheatEntry, AInputMap::ACTION_Back, ALocaleString::ButtonPrompt_Cancel } };
extern const AButtonPromptManager::Prompt g_aButtonPrompts10[] = { { AInputMap::CONTEXT_Menu, AInputMap::ACTION_Confirm, ALocaleString::ButtonPrompt_PlayAgain }, { AInputMap::CONTEXT_Menu, AInputMap::ACTION_Back, ALocaleString::ButtonPrompt_Exit } };
extern const AButtonPromptManager::Prompt g_aButtonPrompts11[] = { { AInputMap::CONTEXT_Game, AInputMap::ACTION_Status, ALocaleString::ButtonPrompt_Rewards } };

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
