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
#include "game/TUnk7F18EC00.h"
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

extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern TUnk8013558C *lbl_8013558C __asm__("lbl_8013558C");

TDEFINE_CLASS_NORUNTIME(ABonusLevelPlayerReadyState, ABaseMenuState, 0x10000, 1);

ABonusLevelPlayerReadyState::ABonusLevelPlayerReadyState(TINT a_iRound, TINT a_iPlayer)
    : m_oPrompt(lbl_80135224->m_pUnk58->m_aUnkAC)
{
    m_iUnk15C0 = 1;
    lbl_80135098->Unk7F00A374(0);
    m_oUnk15EC.Unk7F00976C(1, 0, -1.0f);
    m_oUnk15EC.Unk7F008E50(0.0f);
    TString16 strLevel((const TWCHAR *)lbl_80135774->Unk7F18ECE0(lbl_801352C8->m_iUnk3D8 + 187));
    m_strTitle.Format((const TWCHAR *)lbl_80135774->Unk7F18ECE0(140), strLevel.GetString(), a_iRound + 1);
    m_strText.Format((const TWCHAR *)lbl_80135774->Unk7F18ECE0(141), a_iPlayer + 1);
    m_oController = lbl_8013558C->Unk7F10E2B8(a_iPlayer)->m_oController;
}

ABonusLevelPlayerReadyState::~ABonusLevelPlayerReadyState()
{
    m_oText.RemoveSelf();
}

void ABonusLevelPlayerReadyState::OnInsertion()
{
    m_oUnk2C.Unk7F06BA6C(m_strTitle.GetString(), &lbl_80135224->m_pUnk58->m_aUnk34);
    TUnk80135224Data::TUnk5B0 *pBox = &lbl_80135224->m_pUnk58->m_oUnk5B0;
    m_oUnk2C.Unk7F06C580(&lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk3EC, pBox);
    m_oUnk2C.Unk7F06BD38(0);
    TFLOAT fHalfHeight = pBox->m_fUnk04 * 0.5f;
    m_oText.SetAnchors(7, 4);
    m_oText.Unk7F071E48(m_strText.GetString(), TTRUE);
    m_oText.m_oTransform.SetTranslation(0.0f, 23.0f - fHalfHeight);
    TFLOAT fWidth;
    TFLOAT fHeight;
    m_oUnk2C.GetDimensions(fWidth, fHeight);
    TFLOAT fTextWidth;
    TFLOAT fTextHeight;
    m_oText.Unk7F18E044(&fTextWidth, &fTextHeight);
    TFLOAT fNewWidth = fWidth;
    if (!(fTextWidth <= fWidth - pBox->m_fUnk0C))
        fNewWidth = fTextWidth + pBox->m_fUnk0C;
    m_oUnk2C.Unk7F0745FC(fNewWidth, fHeight);
    TUnk80135224Data *pData = lbl_80135224->m_pUnk58;
    m_oPrompt.Unk7F071E48((const TWCHAR *)lbl_80135774->Unk7F18ECE0(127), TTRUE);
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
    if (m_oUnk2C.m_iUnk25C == 3) {
        TUnk7F009830Result oResult = m_oUnk15EC.Unk7F009830(1);
        TBOOL bSamePlayer = oResult.m_oController.m_uiUnk0 == m_oController.m_uiUnk0;
        if (oResult.m_iUnk0 == 1 && bSamePlayer == TTRUE)
            Unk7F044C88(0);
    }
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}

void ABonusLevelPlayerReadyState::OnActivate()
{
    m_oUnk2C.m_pUnkB0->AddChildTail(&m_oText);
    lbl_80135224->Unk7F0676B4()->AddChildTail(&m_oPrompt);
    ABaseMenuState::OnActivate();
    Unk7F044FA8(0, 7, 0.0f, 0.0f);
}

void ABonusLevelPlayerReadyState::OnDeactivate()
{
    m_oText.RemoveSelf();
    m_oPrompt.RemoveSelf();
    ABaseMenuState::OnDeactivate();
}
