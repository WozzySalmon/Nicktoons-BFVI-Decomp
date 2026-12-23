// The trophies that have been won.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TObject.h"
#include "game/AApplication.h"
#include "game/ATrophyViewerState.h"
#include "game/GUICommon.h"
#include "game/PoolBlocks.h"
#include "game/SoundFunctions.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk7F05023C.h"
#include "game/TUnk7F05C2E8.h"
#include "game/TUnk7F0601D8.h"
#include "game/TUnk7F061548.h"
#include "game/TUnk7F0691A0.h"
#include "game/TUnk7F0703CC.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk7F07347C.h"
#include "game/TUnk80135098.h"
#include "game/TUnk801350BC.h"
#include "game/TUnk80135224.h"

void Unk7F18C6E4(TINT a_iValue) __asm__("fn_7F18C6E4");
TFLOAT Unk7F1E8E0C(TFLOAT a_fValue) __asm__("fn_7F1E8E0C"); // the sine

TDEFINE_CLASS(ATrophyViewerState, AGameState, 0x10000, 4);

ATrophyViewerState::ATrophyViewerState()
    : m_fPulse(0.0f)
{
    m_aPages[0].m_iTitle = 0x104;
    m_aPages[0].m_bCanPlay = TFALSE;
    m_aPages[1].m_iTitle = 0x58;
    m_aPages[1].m_bCanPlay = TFALSE;
    m_aPages[2].m_iTitle = 0x6D;
    m_aPages[2].m_bCanPlay = TFALSE;
    m_aPages[3].m_iTitle = 0x14D;
    m_aPages[3].m_bCanPlay = TFALSE;
    TUnk801350BC::ms_pSingleton->Unk7F0126E8(TFALSE, -1);
}

ATrophyViewerState::~ATrophyViewerState()
{
    for (TINT i = 0; i < NUM_PAGES; i++)
        delete m_aPages[i].m_pElement;
}

void ATrophyViewerState::OnInsertion()
{
    TUnk801350BC *pMusic = TUnk801350BC::ms_pSingleton;
    pMusic->Unk7F0128C0();
    pMusic->Unk7F011FA0(0x1D, 1.0f, 30.0f);
    TUnk80135098::ms_pSingleton->Unk7F00A374(0);
    m_oInput.Unk7F00976C(0, TFALSE, -1.0f);
    m_oInput.Unk7F00976C(8, TFALSE, -1.0f);
    m_oInput.Unk7F00976C(9, TFALSE, -1.0f);
    TINT iGroups = lbl_80135764 & ~1;
    iGroups &= ~8;
    Unk7F18C6E4(iGroups);
    TFLOAT fScreenWidth, fScreenHeight;
    TUnk80135224::ms_pSingleton->GetRootElement()->GetDimensions(fScreenWidth, fScreenHeight);

    m_pFrame = new (g_apPoolBlocks[0]) TUnk7F07347C(TFALSE, TFALSE, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374);
    m_pFrame->ShowFrame(TTRUE);
    m_pFrame->m_bUseSmallSections = TTRUE;
    m_pFrame->SetAnchors(1, 1);
    m_pFrame->SetStyle(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374);
    m_pFrame->SetTransform(0.0f, 10.0f, 0.0f);
    m_pFrame->SetDimensions(610.0f, 410.0f);
    m_pFrame->m_bClipContent = TTRUE;

    m_pTitle = new (g_apPoolBlocks[0]) TUnk7F071B74(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_pTitle->ShowText(T2Locale::ms_pSingleton->GetString(m_aPages[0].m_iTitle), TTRUE);
    m_pTitle->SetWidth(610.0f);
    m_pTitle->SetAlign(1);
    m_pTitle->SetAnchors(1, 1);
    m_pFrame->m_pContent->AddChildTail(m_pTitle);

    m_pPrompts = new (g_apPoolBlocks[0]) TUnk7F18DC14();
    m_pBack = new (g_apPoolBlocks[0]) TUnk7F0691A0(0, 0, T2Locale::ms_pSingleton->GetString(6));
    m_pBack->SetAnchors(3, 3);
    TFLOAT fX = m_pBack->GetWidth() + 30.0f;
    m_pPlay = new (g_apPoolBlocks[0]) TUnk7F0691A0(0, 1, T2Locale::ms_pSingleton->GetString(0x16));
    m_pPlay->SetAnchors(3, 3);
    m_pPlay->SetTransform(fX, 0.0f, 0.0f);
    fX += m_pPlay->GetWidth() + 30.0f;
    m_pMove = new (g_apPoolBlocks[0]) TUnk7F0691A0(0, 0x2B, T2Locale::ms_pSingleton->GetString(0x11));
    m_pMove->SetAnchors(3, 3);
    m_pMove->SetTransform(fX, 0.0f, 0.0f);
    fX += m_pMove->GetWidth();
    m_pPrompts->SetDimensions(fX, TMath::Max(m_pBack->GetHeight(), m_pPlay->GetHeight(), m_pMove->GetHeight()));
    m_pPrompts->AddChildTail(m_pBack);
    m_pPrompts->AddChildTail(m_pPlay);
    m_pPrompts->AddChildTail(m_pMove);
    m_pPrompts->SetAnchors(7, 7);
    m_pPrompts->SetTransform(0.0f, -5.0f, 0.0f);
    m_pPrompts->SetAlpha(0.0f);

    TFLOAT fMargin = (fScreenWidth - 610.0f) * 0.5f;
    m_pLeftArrow = new (g_apPoolBlocks[0]) TUnk7F0701C0();
    m_pLeftArrow->Unk7F18DA20(4);
    T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection("Scroll_Left");
    m_pLeftArrow->SetMaterial(pSection->m_pMaterial);
    TFLOAT afHalf[2];
    afHalf[0] = pSection->GetWidth() * 0.5f;
    afHalf[1] = pSection->GetHeight() * 0.5f;
    TVector2 *pPointsLeft = m_pLeftArrow->GetPoints();
    pPointsLeft[0].Set(-afHalf[0], -afHalf[1]);
    pPointsLeft[1].Set(afHalf[0], -afHalf[1]);
    pPointsLeft[2].Set(-afHalf[0], afHalf[1]);
    pPointsLeft[3].Set(afHalf[0], afHalf[1]);
    TVector2 *pUVsLeft = m_pLeftArrow->m_pUVs;
    pUVsLeft[0].Set(pSection->m_afUV[0], pSection->m_afUV[1]);
    pUVsLeft[1].Set(pSection->m_afUV[2], pSection->m_afUV[3]);
    pUVsLeft[2].Set(pSection->m_afUV[6], pSection->m_afUV[7]);
    pUVsLeft[3].Set(pSection->m_afUV[4], pSection->m_afUV[5]);
    m_pLeftArrow->SetAnchors(6, 6);
    m_pLeftArrow->SetTransform(fMargin, -5.0f, 0.0f);
    m_pLeftText = new (g_apPoolBlocks[0]) TUnk7F071B74();
    m_pLeftText->ShowText(T2Locale::ms_pSingleton->GetString(0x1B9), TTRUE);
    m_pLeftText->SetAnchors(6, 6);
    TFLOAT fTextX = fMargin + 20.0f;
    m_pLeftText->SetTransform(fTextX + pSection->GetWidth(), -5.0f, 0.0f);

    m_pRightArrow = new (g_apPoolBlocks[0]) TUnk7F0701C0();
    m_pRightArrow->Unk7F18DA20(4);
    pSection = T2GUITextureSectionManager::GetTextureSection("Scroll_Right");
    m_pRightArrow->SetMaterial(pSection->m_pMaterial);
    afHalf[0] = pSection->GetWidth() * 0.5f;
    afHalf[1] = pSection->GetHeight() * 0.5f;
    TVector2 *pPointsRight = m_pRightArrow->GetPoints();
    pPointsRight[0].Set(-afHalf[0], -afHalf[1]);
    pPointsRight[1].Set(afHalf[0], -afHalf[1]);
    pPointsRight[2].Set(-afHalf[0], afHalf[1]);
    pPointsRight[3].Set(afHalf[0], afHalf[1]);
    TVector2 *pUVsRight = m_pRightArrow->m_pUVs;
    pUVsRight[0].Set(pSection->m_afUV[0], pSection->m_afUV[1]);
    pUVsRight[1].Set(pSection->m_afUV[2], pSection->m_afUV[3]);
    pUVsRight[2].Set(pSection->m_afUV[6], pSection->m_afUV[7]);
    pUVsRight[3].Set(pSection->m_afUV[4], pSection->m_afUV[5]);
    m_pRightArrow->SetAnchors(8, 8);
    m_pRightArrow->SetTransform(-fMargin, -5.0f, 0.0f);
    m_pRightText = new (g_apPoolBlocks[0]) TUnk7F071B74();
    m_pRightText->ShowText(T2Locale::ms_pSingleton->GetString(0x1BB), TTRUE);
    m_pRightText->SetAnchors(8, 8);
    fTextX += pSection->GetWidth();
    m_pRightText->SetTransform(-fTextX, -5.0f, 0.0f);

    TFLOAT fTop = m_pTitle->GetHeight() + 5.0f;
    TFLOAT fCornerWidth, fCornerHeight;
    m_pFrame->GetCornerSize(fCornerWidth, fCornerHeight);
    TFLOAT fPageWidth = 610.0f - fCornerWidth * 2.0f;
    TFLOAT fPageHeight = 410.0f - fCornerHeight * 2.0f - fTop;
    TFLOAT fContentWidth, fContentHeight;
    m_pFrame->m_pContent->GetDimensions(fContentWidth, fContentHeight);
    m_aPages[0].m_pElement = new (g_apPoolBlocks[0]) TUnk7F061548(fPageWidth, fPageHeight);
    m_aPages[1].m_pElement = new (g_apPoolBlocks[0]) TUnk7F0601D8(fPageWidth, fPageHeight, &m_aPages[1].m_bCanPlay);
    m_aPages[2].m_pElement = new (g_apPoolBlocks[0]) TUnk7F05C2E8(fContentWidth, fContentHeight, &m_aPages[2].m_bCanPlay);
    m_aPages[3].m_pElement = new (g_apPoolBlocks[0]) TUnk7F05DEE8(fContentWidth, fContentHeight);
    m_fTime = 0.0f;
    m_iPage = 0;
    m_iOldPage = 0;
    m_iState = STATE_Still;
    for (TINT i = 0; i < NUM_PAGES; i++) {
        m_aPages[i].m_pElement->SetVisible(i == 0);
        m_pPlay->SetVisible(m_aPages[i].m_bCanPlay);
        m_aPages[i].m_pElement->SetAnchors(4, 4);
        m_aPages[i].m_pElement->SetTransform(0.0f, fTop, 0.0f);
        m_aPages[i].m_pElement->SetDimensions(fPageWidth, fPageHeight);
    }

    TFLOAT fRootWidth, fRootHeight;
    TUnk80135224::ms_pSingleton->GetRootElement()->GetDimensions(fRootWidth, fRootHeight);
    m_oRoot.SetDimensions(fRootWidth, fRootHeight);
    m_oRoot.AddChildTail(m_pFrame);
    m_oRoot.AddChildTail(m_pPrompts);
    m_oRoot.AddChildTail(m_pLeftArrow);
    m_oRoot.AddChildTail(m_pLeftText);
    m_oRoot.AddChildTail(m_pRightArrow);
    m_oRoot.AddChildTail(m_pRightText);
    for (TINT i = 0; i < NUM_PAGES; i++)
        m_pFrame->m_pContent->AddChildTail(m_aPages[i].m_pElement);
    AGameState::OnInsertion();
}

void ATrophyViewerState::OnActivate()
{
    TSingleton<TUnk7F05023C>::ms_pSingleton->Unk7F051010(0x34);
    TSingleton<TUnk7F05023C>::ms_pSingleton->Unk7F050EAC();
    m_oInput.Unk7F008D94();
    m_aPages[m_iPage].m_pElement->SetVisible(TTRUE);
    TUnk80135224::ms_pSingleton->GetRootElement()->AddChildTail(&m_oRoot);
    AGameState::OnActivate();
}

void ATrophyViewerState::OnDeactivate()
{
    TSingleton<TUnk7F05023C>::ms_pSingleton->Unk7F050E54();
    m_aPages[m_iPage].m_pElement->SetVisible(TFALSE);
    m_oRoot.RemoveSelf();
    AGameState::OnDeactivate();
}

TBOOL ATrophyViewerState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_oInput.Unk7F008E50(a_fDeltaTime);
    if (m_iState == STATE_Still) {
        if (m_oInput.Unk7F0097D0(0))
            return TTRUE;
        if (m_oInput.Unk7F0097D0(8) || m_oInput.Unk7F0097D0(9)) {
            TINT iPage = m_iPage;
            m_iOldPage = iPage;
            m_fTime = 0.0f;
            m_iPage = m_oInput.Unk7F0097D0(8) ? iPage + 1 : iPage - 1;
            m_iState = m_oInput.Unk7F0097D0(8) ? STATE_FromRight : STATE_FromLeft;
            TMath::Wrap(m_iPage, 0, NUM_PAGES - 1);
            m_aPages[m_iPage].m_pElement->SetVisible(TTRUE);
            fn_7F015A34(7, -1);
        }
        m_pPlay->SetVisible(m_aPages[m_iPage].m_bCanPlay);
    } else {
        m_fTime += a_fDeltaTime;
        if (m_fTime > 0.15f) {
            m_pTitle->SetAlpha(1.0f);
            m_aPages[m_iPage].m_pElement->SetTransform(0.0f, m_pTitle->GetHeight() + 5.0f, 0.0f);
            m_aPages[m_iOldPage].m_pElement->SetVisible(TFALSE);
            m_iState = STATE_Still;
        } else {
            if (m_fTime > 0.075f) {
                m_pTitle->ShowText(T2Locale::ms_pSingleton->GetString(m_aPages[m_iPage].m_iTitle), TFALSE);
                m_pTitle->SetAlpha((m_fTime - 0.075f) / 0.075f);
            } else {
                m_pTitle->SetAlpha(1.0f - m_fTime / 0.075f);
            }
            TFLOAT fProgress = m_fTime / 0.15f;
            TFLOAT fLeft = 1.0f - fProgress;
            TFLOAT fWidth = m_pFrame->m_pContent->GetWidth();
            TFLOAT fY = m_pTitle->GetHeight() + 5.0f;
            if (m_iState == STATE_FromLeft) {
                m_aPages[m_iPage].m_pElement->SetTransform(-(fWidth * fLeft), fY, 0.0f);
                m_aPages[m_iOldPage].m_pElement->SetTransform(fWidth * fProgress, fY, 0.0f);
            } else {
                m_aPages[m_iPage].m_pElement->SetTransform(fWidth * fLeft, fY, 0.0f);
                m_aPages[m_iOldPage].m_pElement->SetTransform(-(fWidth * fProgress), fY, 0.0f);
            }
        }
    }

    m_fPulse += a_fDeltaTime * 4.0f;
    TMath::NormaliseAngle(m_fPulse);
    const TFLOAT fPulse = 0.05f;
    TFLOAT fScale = fPulse * (Unk7F1E8E0C(m_fPulse) + 1.0f) + 1.0f;
    m_pLeftArrow->m_oTransform.m_aVectors[0].Set(fScale, 0.0f);
    m_pLeftArrow->m_oTransform.m_aVectors[1].Set(0.0f, fScale);
    m_pRightArrow->m_oTransform.m_aVectors[0].Set(fScale, 0.0f);
    m_pRightArrow->m_oTransform.m_aVectors[1].Set(0.0f, fScale);
    return AGameState::OnUpdate(a_fDeltaTime);
}

void ATrophyViewerState::OnRemoval()
{
    TUnk801350BC::ms_pSingleton->Unk7F0128C0();
    TUnk801350BC::ms_pSingleton->Unk7F01276C(5.0f);

    for (TINT i = 0; i < 4; i++) {
        TUnk7F18BD34 *p = m_aPages[i].m_pElement;
        p->RemoveSelf();
    }

    {
        TUnk7F18BD34 *p = m_pTitle;
        p->RemoveSelf();
        delete m_pTitle;
        m_pTitle = TNULL;
    }

    {
        TUnk7F18BD34 *p = m_pFrame;
        p->RemoveSelf();
        delete m_pFrame;
        m_pFrame = TNULL;
    }

    {
        TUnk7F18BD34 *p = m_pPlay;
        p->RemoveSelf();
        delete m_pPlay;
    }

    {
        TUnk7F18BD34 *p = m_pMove;
        p->RemoveSelf();
        delete m_pMove;
    }

    {
        TUnk7F18BD34 *p = m_pBack;
        p->RemoveSelf();
        delete m_pBack;
    }

    {
        TUnk7F18BD34 *p = m_pPrompts;
        p->RemoveSelf();
        delete m_pPrompts;
    }

    {
        TUnk7F18BD34 *p = m_pLeftText;
        p->RemoveSelf();
        delete m_pLeftText;
    }

    {
        TUnk7F18BD34 *p = m_pLeftArrow;
        p->RemoveSelf();
        delete m_pLeftArrow;
    }

    {
        TUnk7F18BD34 *p = m_pRightText;
        p->RemoveSelf();
        delete m_pRightText;
    }

    {
        TUnk7F18BD34 *p = m_pLeftArrow;
        p->RemoveSelf();
        delete m_pRightArrow;
    }

    g_oTheApp.SetPaused(TFALSE);
    Unk7F18C6E4(lbl_80135764 | 9);
    TUnk80135098::ms_pSingleton->m_oUnk138 = TUnk80135098Controller();
    AGameState::OnRemoval();
}
