// ABonusLevelResultsMenuState, the results of a bonus level that two players
// played.
#include <new>
#include "toshi/TEmptyName.h"
#include "game/AConfirmationState.h"
#include "game/PoolBlocks.h"
#include "game/TUnk7F008A70.h"
#include "game/TUnk7F05023C.h"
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
extern TUnk7F05023C *lbl_801351E8 __asm__("lbl_801351E8");
extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");

class ABonusLevelResultsMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    enum {
        NUM_PLAYERS = 2,
        NUM_ROUNDS = 3,
        NUM_ELEMENTS = 4
    };

    struct TextLine {
        TextLine();

        TString16 m_strText;  // 0x0
        TUnk7F071B74 m_oText; // 0xC
    };

    // What is shown of a player.
    struct PlayerLine : public TextLine {
        PlayerLine();

        TUnk7F05CF2C m_oRounds; // 0x180
    };

    ABonusLevelResultsMenuState();
    virtual ~ABonusLevelResultsMenuState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    void Init();
    void GetElementPosition(TINT a_iElement, TFLOAT &a_rfX, TFLOAT &a_rfY);
    void RemoveElements();

    TString16 m_strTitle;                     // 0x15CC
    TUnk7F008A70 m_oInput;                    // 0x15D8
    T2Array<TUnk7F18BD34 *, NUM_ELEMENTS> m_apElements; // 0x15F8
    T2Array<PlayerLine, NUM_PLAYERS> m_aPlayers;     // 0x1608
    TUnk7F18BD34 m_oBox;                      // 0x2478
    TBOOL m_bLeave;                           // 0x24CC
    TINT m_iAnswer;                           // 0x24D0: whether to leave
};

TDEFINE_CLASS_NORUNTIME(ABonusLevelResultsMenuState, ABaseMenuState, 0x10000, 1);

ABonusLevelResultsMenuState::TextLine::TextLine() : m_strText(TS16_LITERAL("\000")) {}

ABonusLevelResultsMenuState::PlayerLine::PlayerLine() {}

ABonusLevelResultsMenuState::ABonusLevelResultsMenuState() : m_bLeave(TFALSE), m_iAnswer(0)
{
    Init();
}

ABonusLevelResultsMenuState::~ABonusLevelResultsMenuState() {}

void ABonusLevelResultsMenuState::Init()
{
    lbl_8013558C->m_oUnk04.Unk7F0050A8();
    m_iUnk15C0 = 1;
    lbl_80135098->Unk7F00A374(0);
    m_oInput.Unk7F00976C(1, 0, -1.0f);
    m_oInput.Unk7F008E50(0.0f);
    TUnk7F0AF39C *pBonus = lbl_801354FC;
    TINT iWinner = pBonus->Unk7F0B0590();
    TString16 strLevel((const TWCHAR *)lbl_80135774->Unk7F18ECE0(lbl_801352C8->m_iUnk3D8 + 187));
    m_strTitle.Format((const TWCHAR *)lbl_80135774->Unk7F18ECE0(138), strLevel.GetString(), iWinner + 1);

    m_apElements[0] = &m_aPlayers[0].m_oText;
    m_apElements[1] = &m_aPlayers[1].m_oText;
    m_apElements[2] = &m_aPlayers[0].m_oRounds;
    m_apElements[3] = &m_aPlayers[1].m_oRounds;
    TUnk80135224Data *pData = lbl_80135224->m_pUnk58;
    m_oBox.SetDimensions(pData->m_fUnk938, pData->m_fUnk93C);
    m_oBox.SetAnchors(7, 7);
    for (TINT i = 0; i < NUM_ELEMENTS; i++) {
        TFLOAT fX;
        TFLOAT fY;
        GetElementPosition(i, fX, fY);
        m_apElements[i]->m_oTransform.SetTranslation(fX, fY);
        m_apElements[i]->SetAnchors(0, 0);
    }

    for (TINT i = 0; i < NUM_PLAYERS; i++) {
        m_aPlayers[i].m_strText.Format((const TWCHAR *)lbl_80135774->Unk7F18ECE0(139), i + 1);
        m_aPlayers[i].m_oText.Unk7F071E48(m_aPlayers[i].m_strText.GetString(), TTRUE);
        TBOOL abWon[NUM_ROUNDS];
        for (TINT j = 0; j < NUM_ROUNDS; j++) {
            TINT iRoundWinner = pBonus->Unk7F0B0518(j);
            if (iRoundWinner != -1 && iRoundWinner == i)
                abWon[j] = TTRUE;
            else
                abWon[j] = TFALSE;
        }
        m_aPlayers[i].m_oRounds.Unk7F05CD14(abWon[0], abWon[1], abWon[2]);
    }
}

void ABonusLevelResultsMenuState::OnInsertion()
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

void ABonusLevelResultsMenuState::OnRemoval()
{
    RemoveElements();
    ABaseMenuState::OnRemoval();
    if (m_bLeave == TTRUE) {
        lbl_801354FC->Unk7F0B0604();
    } else {
        lbl_801352C8->Unk7F088B4C();
        lbl_801351E8->Unk7F050D14(0, 1);
    }
}

void ABonusLevelResultsMenuState::OnActivate()
{
    m_oUnk2C.m_pUnkB0->AddChildTail(&m_oBox);
    for (TINT i = 0; i < NUM_ELEMENTS; i++)
        m_oBox.AddChildTail(m_apElements[i]);
    ABaseMenuState::OnActivate();
    Unk7F044FA8(0, 7, 0.0f, 0.0f);
}

void ABonusLevelResultsMenuState::OnDeactivate()
{
    RemoveElements();
    ABaseMenuState::OnDeactivate();
}

TBOOL ABonusLevelResultsMenuState::OnUpdate(TFLOAT a_fDeltaTime)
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
            if (m_oInput.Unk7F0097D0(1) == 1) {
                AConfirmationState *pState =
                    new (g_apPoolBlocks[0]) AConfirmationState(lbl_80135774->Unk7F18ECE0(0x90), lbl_80135774->Unk7F18ECE0(0x31),
                                                               lbl_80135774->Unk7F18ECE0(0x32), &m_iAnswer, TFALSE);
                lbl_801351C8->fn_7F0460C0(pState);
            }
            for (TINT i = 0; i < NUM_PLAYERS; i++)
                m_aPlayers[i].m_oRounds.fn_7F05CF2C();
        }
    }
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}

void ABonusLevelResultsMenuState::GetElementPosition(TINT a_iElement, TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    const TVector2 *pvPositions = lbl_80135224->m_pUnk58->m_avUnk940;
    a_rfX = pvPositions[a_iElement].x;
    a_rfY = pvPositions[a_iElement].y;
}

void ABonusLevelResultsMenuState::RemoveElements()
{
    for (TINT i = 0; i < NUM_ELEMENTS; i++)
        m_apElements[i]->RemoveSelf();
    m_oBox.RemoveSelf();
}
