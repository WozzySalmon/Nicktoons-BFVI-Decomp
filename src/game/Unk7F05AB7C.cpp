// ABonusLevelSucceedTimeMenuState, the time a player needed for a round of a
// bonus level.
#include <new>
#include "toshi/TEmptyName.h"
#include "game/AConfirmationState.h"
#include "game/PoolBlocks.h"
#include "game/TUnk7F008A70.h"
#include "game/TUnk7F05CF2C.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk7F0AF39C.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk80135098.h"
#include "game/TUnk80135224.h"
#include "game/TUnk8013558C.h"
#include "game/TUnkStateMgr.h"
#include "toshi/T2Array.h"
#include "toshi/TString16.h"

extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");

class ABonusLevelSucceedTimeMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    enum {
        NUM_PLAYERS = 2,
        NUM_ROUNDS = 3,
        NUM_ELEMENTS = 7
    };

    struct TextLine {
        TextLine();

        TString16 m_strText;  // 0x0
        TUnk7F071B74 m_oText; // 0xC
    };

    // What is shown of a player.
    struct PlayerLine : public TextLine {
        PlayerLine();

        TUnk7F05CFEC m_oTime;   // 0x180
        TUnk7F05CF2C m_oRounds; // 0x4E4
    };

    ABonusLevelSucceedTimeMenuState(TINT a_iRound, TINT a_iPlayer, TFLOAT a_fTime);
    virtual ~ABonusLevelSucceedTimeMenuState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    void Init(TINT a_iRound, TINT a_iPlayer, TFLOAT a_fTime);
    void GetElementPosition(TINT a_iElement, TFLOAT &a_rfX, TFLOAT &a_rfY);
    void RemoveElements();

    TUnk80135098Controller m_oController;     // 0x15CC: the player's
    TString16 m_strTitle;                     // 0x15D4
    TUnk7F008A70 m_oInput;                    // 0x15E0
    T2Array<TUnk7F18BD34 *, NUM_ELEMENTS> m_apElements; // 0x1600
    TextLine m_oRound;                        // 0x161C
    T2Array<PlayerLine, NUM_PLAYERS> m_aPlayers;     // 0x179C
    TUnk7F18BD34 m_oBox;                      // 0x2CD4
    TBOOL m_bLast;                            // 0x2D28: one player's last round
    TBOOL m_bLeave;                           // 0x2D2C
    TINT m_iAnswer;                           // 0x2D30: whether to leave
};

TDEFINE_CLASS_NORUNTIME(ABonusLevelSucceedTimeMenuState, ABaseMenuState, 0x10000, 1);

ABonusLevelSucceedTimeMenuState::TextLine::TextLine() : m_strText(TS16_LITERAL("\000")) {}

ABonusLevelSucceedTimeMenuState::PlayerLine::PlayerLine() {}

ABonusLevelSucceedTimeMenuState::ABonusLevelSucceedTimeMenuState(TINT a_iRound, TINT a_iPlayer, TFLOAT a_fTime)
    : m_bLast(TFALSE), m_bLeave(TFALSE), m_iAnswer(0)
{
    Init(a_iRound, a_iPlayer, a_fTime);
}

ABonusLevelSucceedTimeMenuState::~ABonusLevelSucceedTimeMenuState() {}

void ABonusLevelSucceedTimeMenuState::Init(TINT a_iRound, TINT a_iPlayer, TFLOAT a_fTime)
{
    m_oController = lbl_8013558C->Unk7F10E2B8(a_iPlayer)->m_oController;
    m_iUnk15C0 = 1;
    lbl_80135098->Unk7F00A374(0);
    m_oInput.Unk7F00976C(1, 0, -1.0f);
    m_oInput.Unk7F008E50(0.0f);
    TUnk7F0AF39C *pBonus = lbl_801354FC;
    TINT iWinner = pBonus->Unk7F0B0518(a_iRound);
    TString16 strLevel((const TWCHAR *)lbl_80135774->Unk7F18ECE0(lbl_801352C8->m_iUnk3D8 + 187));
    if (lbl_8013558C->m_oUnk04.Unk7F0050A8() > 1 && a_iPlayer == 0)
        m_strTitle.Format((const TWCHAR *)lbl_80135774->Unk7F18ECE0(143), strLevel.GetString(), a_iRound + 1);
    else
        m_strTitle.Format((const TWCHAR *)lbl_80135774->Unk7F18ECE0(137), strLevel.GetString(), iWinner + 1, a_iRound + 1);
    m_oRound.m_strText.Format((const TWCHAR *)lbl_80135774->Unk7F18ECE0(136), a_iRound + 1);

    m_apElements[0] = &m_oRound.m_oText;
    m_apElements[1] = &m_aPlayers[0].m_oText;
    m_apElements[2] = &m_aPlayers[1].m_oText;
    m_apElements[3] = &m_aPlayers[0].m_oTime;
    m_apElements[4] = &m_aPlayers[1].m_oTime;
    m_apElements[5] = &m_aPlayers[0].m_oRounds;
    m_apElements[6] = &m_aPlayers[1].m_oRounds;
    TUnk80135224Data *pData = lbl_80135224->m_pUnk58;
    m_oBox.SetDimensions(pData->m_fUnk938, pData->m_fUnk93C);
    m_oBox.SetAnchors(7, 7);
    if (lbl_8013558C->m_oUnk04.Unk7F0050A8() == 1)
        m_oBox.m_oTransform.SetTranslation(pData->m_fUnk968, pData->m_fUnk96C);
    for (TINT i = 0; i < NUM_ELEMENTS; i++) {
        TFLOAT fX;
        TFLOAT fY;
        GetElementPosition(i, fX, fY);
        m_apElements[i]->m_oTransform.SetTranslation(fX, fY);
        if (i != 3 && i != 4)
            m_apElements[i]->SetAnchors(0, 0);
        else
            m_apElements[i]->SetAnchors(0, 4);
    }

    m_oRound.m_oText.Unk7F071E48(m_oRound.m_strText.GetString(), TTRUE);
    if (lbl_8013558C->m_oUnk04.Unk7F0050A8() > 1) {
        for (TINT i = 0; i < NUM_PLAYERS; i++) {
            m_aPlayers[i].m_strText.Format((const TWCHAR *)lbl_80135774->Unk7F18ECE0(139), i + 1);
            m_aPlayers[i].m_oText.Unk7F071E48(m_aPlayers[i].m_strText.GetString(), TTRUE);
            TFLOAT fTime = pBonus->Unk7F0B0464(i, a_iRound);
            m_aPlayers[i].m_oTime.fn_7F05D0C4(fTime);
            TBOOL abWon[NUM_ROUNDS];
            for (TINT j = 0; j < NUM_ROUNDS; j++) {
                TINT iRoundWinner = pBonus->Unk7F0B0518(j);
                if (iRoundWinner != -1 && iRoundWinner == i && (pBonus->Unk7F0B04AC(i, j) == 1 || a_iPlayer == 1 || j != a_iRound))
                    abWon[j] = TTRUE;
                else
                    abWon[j] = TFALSE;
            }
            m_aPlayers[i].m_oRounds.Unk7F05CD14(abWon[0], abWon[1], abWon[2]);
        }
    } else {
        m_aPlayers[0].m_strText.Format(TS16_LITERAL("\000P\000l\000a\000y\000e\000r\000 \000%\000d\000"), a_iPlayer + 1);
        m_aPlayers[0].m_oText.Unk7F071E48(m_aPlayers[0].m_strText.GetString(), TTRUE);
        m_aPlayers[0].m_oTime.fn_7F05D0C4(a_fTime);
    }
    if (a_iRound == 2 && lbl_8013558C->m_oUnk04.Unk7F0050A8() == 1)
        m_bLast = TTRUE;
}

void ABonusLevelSucceedTimeMenuState::OnInsertion()
{
    m_oUnk2C.Unk7F06BA6C(m_strTitle.GetString(), lbl_80135224->m_pUnk58->m_aUnk34);
    TUnk80135224Data::TUnk5B0 *pBox = &lbl_80135224->m_pUnk58->m_oUnk5B0;
    m_oUnk2C.Unk7F06C580(lbl_80135224->m_pUnk58->m_aUnk374, lbl_80135224->m_pUnk58->m_aUnk3EC, pBox);
    m_oUnk2C.Unk7F06BD38(0);
    TFLOAT fWidth;
    TFLOAT fHeight;
    m_oUnk2C.GetDimensions(fWidth, fHeight);
    TFLOAT fBoxWidth;
    TFLOAT fBoxHeight;
    m_oBox.GetDimensions(fBoxWidth, fBoxHeight);
    TFLOAT fNewWidth = fWidth;
    if (fBoxWidth > fWidth - pBox->m_fUnk0C)
        fNewWidth = fBoxWidth + pBox->m_fUnk0C;
    m_oUnk2C.Unk7F0745FC(fNewWidth, fHeight);
    ABaseMenuState::OnInsertion();
}

void ABonusLevelSucceedTimeMenuState::OnRemoval()
{
    RemoveElements();
    ABaseMenuState::OnRemoval();
    if (m_bLast == TTRUE && m_bLeave == TTRUE)
        lbl_801354FC->Unk7F0B0604();
    else
        lbl_801354FC->Unk7F0AFE6C();
}

void ABonusLevelSucceedTimeMenuState::OnActivate()
{
    m_oUnk2C.m_pUnkB0->AddChildTail(&m_oBox);
    if (lbl_8013558C->m_oUnk04.Unk7F0050A8() > 1) {
        for (TINT i = 0; i < NUM_ELEMENTS; i++)
            m_oBox.AddChildTail(m_apElements[i]);
    } else {
        m_oBox.AddChildTail(m_apElements[0]);
        m_oBox.AddChildTail(m_apElements[1]);
        m_oBox.AddChildTail(m_apElements[3]);
    }
    ABaseMenuState::OnActivate();
    Unk7F044FA8(0, 7, 0.0f, 0.0f);
}

void ABonusLevelSucceedTimeMenuState::OnDeactivate()
{
    RemoveElements();
    ABaseMenuState::OnDeactivate();
}

TBOOL ABonusLevelSucceedTimeMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    TINT iAnswer = m_iAnswer;
    if (iAnswer == 1) {
        Unk7F044C88(0);
        m_bLeave = iAnswer;
    } else if (iAnswer == 2) {
        Unk7F044C88(0);
    } else {
        m_oInput.Unk7F008E50(a_fDeltaTime);
        if (m_oUnk2C.m_iUnk25C == 3) {
            TUnk7F009830Result oResult = m_oInput.Unk7F009830(1);
            TBOOL bSamePlayer = oResult.m_oController.m_uiUnk0 == m_oController.m_uiUnk0;
            if (oResult.m_iUnk0 == 1 && bSamePlayer == TTRUE) {
                if (m_bLast == TTRUE) {
                    AConfirmationState *pState =
                        new (g_apPoolBlocks[0]) AConfirmationState(lbl_80135774->Unk7F18ECE0(0x90), lbl_80135774->Unk7F18ECE0(0x31),
                                                                   lbl_80135774->Unk7F18ECE0(0x32), &m_iAnswer, TFALSE);
                    TUnk80135098::TUnk138 oController = oResult.m_oController;
                    pState->Unk7F03D2F0(oController);
                    lbl_801351C8->fn_7F0460C0(pState);
                } else {
                    Unk7F044C88(0);
                }
            }
            if (lbl_8013558C->m_oUnk04.Unk7F0050A8() > 1) {
                for (TINT i = 0; i < NUM_PLAYERS; i++)
                    m_aPlayers[i].m_oRounds.fn_7F05CF2C();
            }
        }
    }
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}

void ABonusLevelSucceedTimeMenuState::GetElementPosition(TINT a_iElement, TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    const TVector2 *pvPositions = lbl_80135224->m_pUnk58->m_avUnk8F0;
    a_rfX = pvPositions[a_iElement].x;
    a_rfY = pvPositions[a_iElement].y;
}

void ABonusLevelSucceedTimeMenuState::RemoveElements()
{
    for (TINT i = 0; i < NUM_ELEMENTS; i++)
        m_apElements[i]->RemoveSelf();
    m_oBox.RemoveSelf();
}
