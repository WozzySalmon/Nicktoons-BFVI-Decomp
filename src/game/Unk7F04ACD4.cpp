// The end of a level.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"
#include "game/AAssetStreaming.h"
#include "game/ABaseMenuState.h"
#include "game/AEndLevelMenuState.h"
#include "game/APickupData.h"
#include "game/APickupManager.h"
#include "game/ARenderer.h"
#include "game/MainMenuStates.h"
#include "game/PoolBlocks.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk7F05023C.h"
#include "game/TUnk7F062698.h"
#include "game/TUnk7F0637FC.h"
#include "game/TUnk7F0665A4.h"
#include "game/TUnk7F0694B0.h"
#include "game/TUnk7F0697A0.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk7F07347C.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk80135098.h"
#include "game/TUnk801350BC.h"
#include "game/TUnk80135224.h"
#include "game/TUnk8013558C.h"

extern TUnk7F05023C *lbl_801351E8 __asm__("lbl_801351E8");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");

// The players' faces.
static const TCHAR *s_aszFaces[] = {
    "spongeHappy",
    "dannyHappy",
    "patrickHappy",
    "sandyHappy",
    "samHappy",
    "timmyHappy",
};

TDEFINE_CLASS_NORUNTIME(AEndLevelMenuState, AGameState, 0x10000, 1);

AEndLevelMenuState::AEndLevelMenuState(const TString8 &a_rString)
    : m_strLevel(a_rString), m_iState(STATE_Loading), m_iUnkC8(0)
{
    TUnk80135098::ms_pSingleton->Unk7F00A374(0);
    m_oInput.Unk7F00976C(1, 0, -1.0f);
}

AEndLevelMenuState::~AEndLevelMenuState() {}

TBOOL AEndLevelMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_oInput.Unk7F008E50(a_fDeltaTime);
    if (m_iState == STATE_Loading) {
        if (AAssetStreaming::ms_pSingleton->HasActiveJobs())
            return AGameState::OnUpdate(a_fDeltaTime);
        Unk7F04AF44();
        CreatePickups();
        m_iState = STATE_Pickups;
    }
    if (m_oInput.Unk7F0097D0(1)) {
        if (m_iState != STATE_Pickups)
            return TTRUE;
        RemovePickups();
        m_iState = STATE_Finds;
        CreateFinds();
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AEndLevelMenuState::OnInsertion()
{
    TUnk80135224 *pUnk = TUnk80135224::ms_pSingleton;
    pUnk->LoadLibrary(2);
    pUnk->LoadLibrary(4);
    pUnk->LoadLibrary(3);
    m_iState = STATE_Loading;

    TFLOAT fWidth;
    TFLOAT fHeight;
    pUnk->GetRootElement()->GetDimensions(fWidth, fHeight);
    m_oRoot.TUnk7F18BD34::SetDimensions(fWidth, fHeight);
    AGameState::OnInsertion();
}

void AEndLevelMenuState::Unk7F04AF44()
{
    if (TUnk801350BC::ms_pSingleton->m_iUnk08 != 0x1D) {
        TUnk801350BC::ms_pSingleton->Unk7F0128C0();
        TUnk801350BC::ms_pSingleton->Unk7F011FA0(0x1D, 1.0f, 30.0f);
    }
}

// The pickups that are counted.
enum { NUM_PICKUPS = 7 };
static const TINT s_aiPickups[NUM_PICKUPS] = { 4, 0, 10, 8, 2, 12, 6 };

void AEndLevelMenuState::CreatePickups()
{
    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    m_pFrame = new (g_apPoolBlocks[0]) TUnk7F07347C(TFALSE, TFALSE, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374);
    m_pFrame->ShowFrame(TTRUE);
    m_pFrame->m_bUseSmallSections = TTRUE;
    m_pFrame->SetAnchors(4, 4);
    m_pFrame->SetStyle(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374);
    m_pFrame->SetDimensions(pData->m_fUnk898, pData->m_fUnk89C);
    m_oRoot.AddChildTail(m_pFrame);

    m_pTitle = new (g_apPoolBlocks[0]) TUnk7F071B74(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_pTitle->ShowText(T2Locale::ms_pSingleton->GetString(0x51), TTRUE);
    m_pTitle->SetAnchors(1, 1);
    m_pFrame->m_pContent->AddChildTail(m_pTitle);

    TUnk7F086C1C *pGame = lbl_801352C8;
    m_pLevelName = new (g_apPoolBlocks[0]) TUnk7F071B74(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_pLevelName->ShowText(pGame->GetLevelName(pGame->GetLevelIndex(m_strLevel)), TTRUE);
    m_pLevelName->SetAnchors(1, 1);
    m_pLevelName->SetTransform(0.0f, m_pTitle->GetHeight() + pData->m_fUnk8A0, 0.0f);
    m_pFrame->m_pContent->AddChildTail(m_pLevelName);

    TINT iTotal1 = 0;
    TINT iTotal2 = 0;
    m_pFace1 = new (g_apPoolBlocks[0]) TUnk7F18DC14();
    m_pFace1->Unk7F18DCA0(T2GUITextureSectionManager::GetTextureSection(s_aszFaces[TUnk8013558C::ms_pSingleton->Unk7F10E2B8(0)->m_iUnk14]), TTRUE);
    m_pFace1->SetAnchors(4, 4);
    m_pName1 = new (g_apPoolBlocks[0]) TUnk7F071B74();
    m_pName1->ShowText(T2Locale::ms_pSingleton->GetString(0x52), TTRUE);
    m_pName1->SetAnchors(7, 1);
    m_pBack1 = new (g_apPoolBlocks[0]) TUnk7F18DC14();
    m_pBack1->Unk7F18DCA0(T2GUITextureSectionManager::GetTextureSection("faceBackground"), TTRUE);
    m_pBack1->SetColour(PackColour(pData->m_iUnk8B8 / 255.0f, pData->m_iUnk8BC / 255.0f, pData->m_iUnk8C0 / 255.0f, 1.0f));
    m_pBack1->SetAnchors(0, 2);
    m_pBack1->SetTransform(-pData->m_fUnk8B4, 0.0f, 0.0f);
    m_pBack1->AddChildTail(m_pName1);
    m_pBack1->AddChildTail(m_pFace1);
    m_pPickups1 = new (g_apPoolBlocks[0]) TUnk7F062BD0(NUM_PICKUPS, 1, TFALSE, 5.0f, 5.0f);
    m_pPickups1->SetAnchors(4, 4);
    m_pPlayer1 = new (g_apPoolBlocks[0]) TUnk7F18DC14();
    m_pPlayer1->SetDimensions(pData->m_fUnk8A4, pData->m_fUnk8A8);
    m_pPlayer1->SetTransform(pData->m_fUnk8AC, pData->m_fUnk8B0, 0.0f);
    m_pPlayer1->SetAnchors(0, 0);
    m_pPlayer1->SetColour(0);
    m_pPlayer1->AddChildTail(m_pPickups1);
    m_pPlayer1->AddChildTail(m_pBack1);
    m_pFrame->m_pContent->AddChildTail(m_pPlayer1);

    m_pFace2 = new (g_apPoolBlocks[0]) TUnk7F18DC14();
    if (TUnk8013558C::ms_pSingleton->m_oUnk04.Size() > 1)
        m_pFace2->Unk7F18DCA0(T2GUITextureSectionManager::GetTextureSection(s_aszFaces[TUnk8013558C::ms_pSingleton->Unk7F10E2B8(1)->m_iUnk14]), TTRUE);
    m_pFace2->SetAnchors(4, 4);
    m_pName2 = new (g_apPoolBlocks[0]) TUnk7F071B74();
    m_pName2->ShowText(T2Locale::ms_pSingleton->GetString(0x53), TTRUE);
    m_pName2->SetAnchors(7, 1);
    m_pBack2 = new (g_apPoolBlocks[0]) TUnk7F18DC14();
    m_pBack2->Unk7F18DCA0(T2GUITextureSectionManager::GetTextureSection("faceBackground"), TTRUE);
    m_pBack2->SetColour(PackColour(pData->m_iUnk8B8 / 255.0f, pData->m_iUnk8BC / 255.0f, pData->m_iUnk8C0 / 255.0f, 1.0f));
    m_pBack2->SetAnchors(2, 0);
    m_pBack2->SetTransform(pData->m_fUnk8B4, 0.0f, 0.0f);
    m_pBack2->Unk7F18DE74();
    m_pBack2->AddChildTail(m_pName2);
    m_pBack2->AddChildTail(m_pFace2);
    m_pPickups2 = new (g_apPoolBlocks[0]) TUnk7F062BD0(NUM_PICKUPS, 1, TFALSE, 5.0f, 5.0f);
    m_pPickups2->SetAnchors(4, 4);
    m_pPlayer2 = new (g_apPoolBlocks[0]) TUnk7F18DC14();
    m_pPlayer2->SetDimensions(pData->m_fUnk8A4, pData->m_fUnk8A8);
    m_pPlayer2->SetTransform(-pData->m_fUnk8AC, pData->m_fUnk8B0, 0.0f);
    m_pPlayer2->SetAnchors(2, 2);
    m_pPlayer2->SetColour(0);
    m_pPlayer2->AddChildTail(m_pBack2);
    m_pPlayer2->AddChildTail(m_pPickups2);
    m_pPlayer2->SetVisible(TUnk8013558C::ms_pSingleton->m_oUnk04.Size() > 1);
    m_pFrame->m_pContent->AddChildTail(m_pPlayer2);

    APickupManager *pPickups = APickupManager::ms_pSingleton;
    for (TINT i = 0; i < NUM_PICKUPS; i++) {
        TINT iPickup = s_aiPickups[i];
        if (APickupData::HasPickups(iPickup, pGame->GetLevelIndex(m_strLevel))) {
            TINT iCount1 = pPickups->GetLevelCount(iPickup, 0);
            TINT iCount2 = pPickups->GetLevelCount(iPickup, 1);
            iTotal1 += iCount1;
            m_pPickups1->AddCount(iPickup, 1);
            iTotal2 += iCount2;
            m_pPickups2->AddCount(iPickup, 2);
        }
    }

    m_pTotal = new (g_apPoolBlocks[0]) TUnk7F071B74();
    m_pTotal->ShowText(T2Locale::ms_pSingleton->GetString(0x54), TTRUE);
    m_pTotal->SetAnchors(6, 8);
    m_pTotal->SetTransform(pData->m_fUnk8AC, 0.0f, 0.0f);
    m_pFrame->m_pContent->AddChildTail(m_pTotal);

    TStringManager::String16Format(m_awTotal1, 4, TS16_LITERAL("\000%\000d\000"), TMath::Min(999, iTotal1));
    m_pTotal1 = new (g_apPoolBlocks[0]) TUnk7F071B74(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_pTotal1->ShowText(m_awTotal1, TTRUE);
    m_pTotal1->SetAlign(1);
    m_pTotal1->SetAnchors(6, 7);
    m_pTotal1->SetTransform(pData->m_fUnk8A4 * 0.5f + pData->m_fUnk8AC, 0.0f, 0.0f);
    m_pFrame->m_pContent->AddChildTail(m_pTotal1);

    TStringManager::String16Format(m_awTotal2, 4, TS16_LITERAL("\000%\000d\000"), TMath::Min(999, iTotal2));
    m_pTotal2 = new (g_apPoolBlocks[0]) TUnk7F071B74(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_pTotal2->ShowText(m_awTotal2, TTRUE);
    m_pTotal2->SetAlign(1);
    m_pTotal2->SetAnchors(8, 7);
    m_pTotal2->SetTransform(-(pData->m_fUnk8A4 * 0.5f + pData->m_fUnk8AC), 0.0f, 0.0f);
    m_pTotal2->SetVisible(TUnk8013558C::ms_pSingleton->m_oUnk04.Size() > 1);
    m_pFrame->m_pContent->AddChildTail(m_pTotal2);

    m_pPrompts = new (g_apPoolBlocks[0]) TUnk7F0694B0();
    m_pPrompts->ShowPrompts(0);
    m_pPrompts->SetAnchors(7, 7);
    m_pPrompts->SetTransform(0.0f, -TUnk7F0697A0::ms_pSingleton->m_pData->m_fUnk08, 0.0f);
    m_oRoot.AddChildTail(m_pPrompts);
}

void AEndLevelMenuState::RemovePickups()
{
    {
        TUnk7F18BD34 *p = m_pTitle;
        p->RemoveSelf();
        delete m_pTitle;
    }

    {
        TUnk7F18BD34 *p = m_pLevelName;
        p->RemoveSelf();
        delete m_pLevelName;
    }

    {
        TUnk7F18BD34 *p = m_pFace1;
        p->RemoveSelf();
        delete m_pFace1;
    }

    {
        TUnk7F18BD34 *p = m_pName1;
        p->RemoveSelf();
        delete m_pName1;
    }

    {
        TUnk7F18BD34 *p = m_pBack1;
        p->RemoveSelf();
        delete m_pBack1;
    }

    {
        TUnk7F18BD34 *p = m_pPickups1;
        p->RemoveSelf();
        delete m_pPickups1;
    }

    {
        TUnk7F18BD34 *p = m_pPlayer1;
        p->RemoveSelf();
        delete m_pPlayer1;
    }

    {
        TUnk7F18BD34 *p = m_pFace2;
        p->RemoveSelf();
        delete m_pFace2;
    }

    {
        TUnk7F18BD34 *p = m_pName2;
        p->RemoveSelf();
        delete m_pName2;
    }

    {
        TUnk7F18BD34 *p = m_pBack2;
        p->RemoveSelf();
        delete m_pBack2;
    }

    {
        TUnk7F18BD34 *p = m_pPickups2;
        p->RemoveSelf();
        delete m_pPickups2;
    }

    {
        TUnk7F18BD34 *p = m_pPlayer2;
        p->RemoveSelf();
        delete m_pPlayer2;
    }

    {
        TUnk7F18BD34 *p = m_pTotal1;
        p->RemoveSelf();
        delete m_pTotal1;
    }

    {
        TUnk7F18BD34 *p = m_pTotal2;
        p->RemoveSelf();
        delete m_pTotal2;
    }

    {
        TUnk7F18BD34 *p = m_pTotal;
        p->RemoveSelf();
        delete m_pTotal;
    }

    {
        TUnk7F18BD34 *p = m_pFrame;
        p->RemoveSelf();
        delete m_pFrame;
    }

    {
        TUnk7F0694B0 *p = m_pPrompts;
        p->Dismiss();
        delete m_pPrompts;
    }
}

void AEndLevelMenuState::CreateFinds()
{
    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    m_pFrame = new (g_apPoolBlocks[0]) TUnk7F07347C(TFALSE, TFALSE, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374);
    m_pFrame->ShowFrame(TTRUE);
    m_pFrame->m_bUseSmallSections = TTRUE;
    m_pFrame->SetAnchors(4, 4);
    m_pFrame->SetStyle(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374);
    m_pFrame->SetDimensions(pData->m_fUnk898, pData->m_fUnk89C);
    m_oRoot.AddChildTail(m_pFrame);

    m_pTitle = new (g_apPoolBlocks[0]) TUnk7F071B74(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_pTitle->ShowText(T2Locale::ms_pSingleton->GetString(0x57), TTRUE);
    m_pTitle->SetAnchors(1, 1);
    m_pFrame->m_pContent->AddChildTail(m_pTitle);

    TUnk7F086C1C *pGame = lbl_801352C8;
    m_pLevelName = new (g_apPoolBlocks[0]) TUnk7F071B74(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_pLevelName->ShowText(pGame->GetLevelName(pGame->GetLevelIndex(m_strLevel)), TTRUE);
    m_pLevelName->SetAnchors(1, 1);
    m_pLevelName->SetTransform(0.0f, m_pTitle->GetHeight() + pData->m_fUnk8A0, 0.0f);
    m_pFrame->m_pContent->AddChildTail(m_pLevelName);

    TUnk7F086C1C::Finds oFinds;
    pGame->GetFinds(m_strLevel, oFinds);
    TINT iNumFound = 0;
    for (TINT i = 0; i < oFinds.Size(); i++) {
        if (pGame->IsFound(oFinds.At(i)))
            iNumFound++;
    }
    TINT iNumFinds = oFinds.Size();
    if (iNumFinds > 4) {
        m_pFinds1 = new (g_apPoolBlocks[0]) TUnk7F064078(m_strLevel, TUnk7F064078::LAYOUT_Row, 0, 4, pData->m_fUnk8C4, pData->m_fUnk8C8);
        m_pFinds1->Create();
        m_pFinds1->SetAnchors(4, 7);
        m_pFinds2 = new (g_apPoolBlocks[0]) TUnk7F064078(m_strLevel, TUnk7F064078::LAYOUT_Row, 4, 4, pData->m_fUnk8C4, pData->m_fUnk8C8);
        m_pFinds2->Create();
        m_pFinds2->SetAnchors(4, 1);
        m_pFrame->m_pContent->AddChildTail(m_pFinds1);
        m_pFrame->m_pContent->AddChildTail(m_pFinds2);
    } else {
        m_pFinds1 = new (g_apPoolBlocks[0]) TUnk7F064078(m_strLevel, TUnk7F064078::LAYOUT_Row, 0, 4, pData->m_fUnk8C4, pData->m_fUnk8C8);
        m_pFinds1->Create();
        m_pFinds1->SetAnchors(4, 4);
        m_pFrame->m_pContent->AddChildTail(m_pFinds1);
        m_pFinds2 = TNULL;
    }

    TStringManager::String16Format(m_awNumFound, 5, TS16_LITERAL("\000%\000d\000/\000%\000d\000"), iNumFound, iNumFinds);
    m_pNumFound = new (g_apPoolBlocks[0]) TUnk7F071B74(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_pNumFound->ShowText(m_awNumFound, TTRUE);
    m_pNumFound->SetAnchors(7, 7);
    m_pFrame->m_pContent->AddChildTail(m_pNumFound);
    m_pTotal = new (g_apPoolBlocks[0]) TUnk7F071B74(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_pTotal->ShowText(T2Locale::ms_pSingleton->GetString(0x54), TTRUE);
    m_pTotal->SetAnchors(7, 7);
    m_pTotal->SetTransform(0.0f, -m_pNumFound->GetHeight(), 0.0f);
    m_pFrame->m_pContent->AddChildTail(m_pTotal);

    m_pPrompts = new (g_apPoolBlocks[0]) TUnk7F0694B0();
    m_pPrompts->ShowPrompts(0);
    m_pPrompts->SetAnchors(7, 7);
    m_pPrompts->SetTransform(0.0f, -TUnk7F0697A0::ms_pSingleton->m_pData->m_fUnk08, 0.0f);
    m_oRoot.AddChildTail(m_pPrompts);
}

void AEndLevelMenuState::RemoveFinds()
{
    {
        TUnk7F18BD34 *p = m_pTitle;
        p->RemoveSelf();
        delete m_pTitle;
    }

    {
        TUnk7F18BD34 *p = m_pLevelName;
        p->RemoveSelf();
        delete m_pLevelName;
    }

    {
        TUnk7F18BD34 *p = m_pFinds1;
        p->RemoveSelf();
        delete m_pFinds1;
    }

    {
        TUnk7F18BD34 *p = m_pFinds2;
        if (p != TNULL) {
            p->RemoveSelf();
            delete m_pFinds2;
        }
    }

    {
        TUnk7F18BD34 *p = m_pNumFound;
        p->RemoveSelf();
        delete m_pNumFound;
    }

    {
        TUnk7F18BD34 *p = m_pTotal;
        p->RemoveSelf();
        delete m_pTotal;
    }

    {
        TUnk7F18BD34 *p = m_pFrame;
        p->RemoveSelf();
        delete m_pFrame;
    }

    m_pPrompts->Dismiss();
    delete m_pPrompts;
}

void AEndLevelMenuState::OnRemoval()
{
    TUnk801350BC::ms_pSingleton->Unk7F0128C0();

    if (m_iState == STATE_Pickups)
        RemovePickups();
    else if (m_iState == STATE_Finds)
        RemoveFinds();

    TUnk80135224::ms_pSingleton->UnloadLibrary(2);
    TUnk80135224::ms_pSingleton->UnloadLibrary(3);
    TUnk80135224::ms_pSingleton->UnloadLibrary(4);

    TUnk7F086C1C *pMgr = lbl_801352C8;
    if (lbl_801351E8->m_oUnk04.m_iUnk8 == 2) {
        ARenderer::ms_pSingleton->m_bSkipFrame = 1;
        pMgr->DoLastEvent();
        ARenderer::ms_pSingleton->m_bSkipFrame = 1;
    } else if (lbl_801351E8->m_oUnk04.m_iUnk8 == 1) {
        ARenderer::ms_pSingleton->m_bSkipFrame = 1;
        pMgr->GoToBaseCamp();
        ARenderer::ms_pSingleton->m_bSkipFrame = 1;
    } else if (lbl_801351E8->m_oUnk04.m_iUnk8 == 0) {
        AMainMenuState *pState = new (g_apPoolBlocks[0]) AMainMenuState();
        pState->Unk7F050CE4(0);
    }

    lbl_801351E8->Unk7F050D14(0, 2);
    m_oRoot.RemoveSelf();
    AGameState::OnRemoval();
}

void AEndLevelMenuState::OnActivate()
{
    lbl_801351E8->Unk7F051010(0x3B);
    lbl_801351E8->Unk7F050EAC();
    TUnk80135224::ms_pSingleton->GetRootElement()->AddChildTail(&m_oRoot);
}

void AEndLevelMenuState::OnDeactivate()
{
    m_oRoot.RemoveSelf();
    lbl_801351E8->Unk7F050E54();
}

void AEndLevelMenuState::Unk7F04C818()
{
    m_iUnkC8 = 1;
    lbl_801351E8->Unk7F050D14(1, 0);
}
