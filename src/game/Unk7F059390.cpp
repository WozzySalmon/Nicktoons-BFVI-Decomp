// Unit 0x7F059390-0x7F059958: ABonusLevelFailMenuState, shown when a player loses a
// bonus level's round.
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

class ABonusLevelFailMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    ABonusLevelFailMenuState(TINT a_iRound, TINT a_iPlayer);
    virtual ~ABonusLevelFailMenuState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    TUnk80135098Controller m_oController; // 0x15CC: the player's
    TString16 m_strTitle;                 // 0x15D4
    TString16 m_strText;                  // 0x15E0
    TUnk7F008A70 m_oUnk15EC;              // 0x15EC
    TUnk7F071B74 m_oText;                 // 0x160C
};

extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern TUnk8013558C *lbl_8013558C __asm__("lbl_8013558C");

class TUnk801354FC {
public:
    void Unk7F0AFE6C() __asm__("fn_7F0AFE6C");
};

extern TUnk801354FC *lbl_801354FC __asm__("lbl_801354FC");

TDEFINE_CLASS_NORUNTIME(ABonusLevelFailMenuState, ABaseMenuState, 0x10000, 1);

ABonusLevelFailMenuState::ABonusLevelFailMenuState(TINT a_iRound, TINT a_iPlayer)
{
    m_oController = lbl_8013558C->Unk7F10E2B8(a_iPlayer)->m_oController;
    m_iUnk15C0 = 1;
    lbl_80135098->Unk7F00A374(0);
    m_oUnk15EC.Unk7F00976C(1, 0, -1.0f);
    m_oUnk15EC.Unk7F008E50(0.0f);
    TString16 strLevel((const TWCHAR *)lbl_80135774->Unk7F18ECE0(lbl_801352C8->m_iUnk3D8 + 187));
    m_strTitle.Format((const TWCHAR *)lbl_80135774->Unk7F18ECE0(140), strLevel.GetString(), a_iRound + 1);
    m_strText.Format((const TWCHAR *)lbl_80135774->Unk7F18ECE0(142), a_iPlayer + 1);
}

ABonusLevelFailMenuState::~ABonusLevelFailMenuState()
{
    m_oText.RemoveSelf();
}

void ABonusLevelFailMenuState::OnInsertion()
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
    ABaseMenuState::OnInsertion();
}

void ABonusLevelFailMenuState::OnRemoval()
{
    m_oText.RemoveSelf();
    ABaseMenuState::OnRemoval();
    lbl_801354FC->Unk7F0AFE6C();
}

TBOOL ABonusLevelFailMenuState::OnUpdate(TFLOAT a_fDeltaTime)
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

void ABonusLevelFailMenuState::OnActivate()
{
    m_oUnk2C.m_pUnkB0->AddChildTail(&m_oText);
    ABaseMenuState::OnActivate();
    Unk7F044FA8(0, 7, 0.0f, 0.0f);
}

void ABonusLevelFailMenuState::OnDeactivate()
{
    m_oText.RemoveSelf();
    ABaseMenuState::OnDeactivate();
}
