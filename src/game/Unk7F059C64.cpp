// Unit 0x7F059C64-0x7F05A2B0: ABonusLevelPlayerReadyState, which asks the next player
// of a bonus level to get ready.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString16.h"
#include "game/ABaseMenuState.h"
#include "game/TUnk7F008A70.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk7F086C1C.h"
#include "toshi/T2Locale.h"
#include "game/TUnk80135098.h"
#include "game/TUnk80135224.h"
#include "game/TUnk8013558C.h"

class ABonusLevelPlayerReadyState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ABonusLevelPlayerReadyState(TINT a_iRound, TINT a_iPlayer);
    virtual ~ABonusLevelPlayerReadyState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    TUnk80135098Controller m_oController; // 0x15CC: the player's
    TString16 m_strTitle;                 // 0x15D4
    TString16 m_strText;                  // 0x15E0
    TUnk7F008A70 m_oUnk15EC;              // 0x15EC
    TUnk7F071B74 m_oPrompt;               // 0x160C
    TUnk7F071B74 m_oText;                 // 0x1780
};

extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern TUnk8013558C *lbl_8013558C __asm__("lbl_8013558C");

TDEFINE_CLASS_NORUNTIME(ABonusLevelPlayerReadyState, ABaseMenuState, 0x10000, 1);

ABonusLevelPlayerReadyState::ABonusLevelPlayerReadyState(TINT a_iRound, TINT a_iPlayer)
    : m_oPrompt(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnkAC)
{
    m_iUnk15C0 = 1;
    lbl_80135098->Unk7F00A374(0);
    m_oUnk15EC.Unk7F00976C(1, 0, -1.0f);
    m_oUnk15EC.Unk7F008E50(0.0f);
    TString16 strLevel(T2Locale::ms_pSingleton->GetString(lbl_801352C8->m_iUnk3D8 + 187));
    m_strTitle.Format(T2Locale::ms_pSingleton->GetString(140), strLevel.GetString(), a_iRound + 1);
    m_strText.Format(T2Locale::ms_pSingleton->GetString(141), a_iPlayer + 1);
    m_oController = lbl_8013558C->Unk7F10E2B8(a_iPlayer)->m_oController;
}

ABonusLevelPlayerReadyState::~ABonusLevelPlayerReadyState()
{
    m_oText.RemoveSelf();
}

void ABonusLevelPlayerReadyState::OnInsertion()
{
    m_oUnk2C.AddText(m_strTitle.GetString(), &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    TUnk7F06B4D4Style *pBox = &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk5B0;
    m_oUnk2C.SetStyles(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, pBox);
    m_oUnk2C.Layout(0);
    TFLOAT fHalfHeight = pBox->m_fBottom * 0.5f;
    m_oText.SetAnchors(7, 4);
    m_oText.ShowText(m_strText.GetString(), TTRUE);
    m_oText.m_oTransform.SetTranslation(0.0f, 23.0f - fHalfHeight);
    TFLOAT fWidth;
    TFLOAT fHeight;
    m_oUnk2C.GetDimensions(fWidth, fHeight);
    TFLOAT fTextWidth;
    TFLOAT fTextHeight;
    m_oText.GetDimensions(fTextWidth, fTextHeight);
    TFLOAT fNewWidth = fWidth;
    if (fTextWidth > fWidth - pBox->m_fMargin)
        fNewWidth = fTextWidth + pBox->m_fMargin;
    m_oUnk2C.SetDimensions(fNewWidth, fHeight);
    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    m_oPrompt.ShowText(T2Locale::ms_pSingleton->GetString(127), TTRUE);
    m_oPrompt.SetAnchors(1, 7);
    m_oPrompt.m_oTransform.SetTranslation(0.0f, pData->m_fUnk8E4);
    ABaseMenuState::OnInsertion();
}

void ABonusLevelPlayerReadyState::OnRemoval()
{
    m_oText.RemoveSelf();
    ABaseMenuState::OnRemoval();
}

TBOOL ABonusLevelPlayerReadyState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_oUnk15EC.Unk7F008E50(a_fDeltaTime);
    if (m_oUnk2C.m_iState == TUnk7F06B4D4::STATE_Open) {
        TUnk7F009830Result oResult = m_oUnk15EC.Unk7F009830(1);
        TBOOL bSamePlayer = oResult.m_oController.m_pUnk0 == m_oController.m_pUnk0;
        if (oResult.m_iUnk0 == 1 && bSamePlayer == TTRUE)
            Unk7F044C88(0);
    }
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}

void ABonusLevelPlayerReadyState::OnActivate()
{
    m_oUnk2C.m_pContent->AddChildTail(&m_oText);
    TUnk80135224::ms_pSingleton->GetRootElement()->AddChildTail(&m_oPrompt);
    ABaseMenuState::OnActivate();
    Unk7F044FA8(0, 7, 0.0f, 0.0f);
}

void ABonusLevelPlayerReadyState::OnDeactivate()
{
    m_oText.RemoveSelf();
    m_oPrompt.RemoveSelf();
    ABaseMenuState::OnDeactivate();
}
