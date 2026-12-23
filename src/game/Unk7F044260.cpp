// TUnk7F044260, a state for trying out an enemy. Nothing makes one.
#include <new>
#include "toshi/TEmptyName.h"
#include "game/ACamera.h"
#include "game/AGameState.h"
#include "game/AProjectileManager.h"
#include "game/PoolBlocks.h"
#include "game/TUnk7F008A70.h"
#include "game/TUnk7F043934.h"
#include "game/TUnk7F0703CC.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk7F0C54F4.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk80135084.h"
#include "game/TUnk80135098.h"
#include "game/TUnk80135134.h"
#include "game/TUnk80135224.h"
#include "game/TUnk801352EC.h"
#include "game/TUnk80135560.h"
#include "game/TUnkStateMgr.h"

extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");
class T2GUIFont;
extern T2GUIFont *lbl_80135214 __asm__("lbl_80135214");

void Unk7F0C647C() __asm__("fn_7F0C647C");

class TUnk7F044260 : public AGameState {
public:
    // m_iState: a few frames with the loading text first
    enum {
        STATE_Frame1 = 0,
        STATE_Frame2 = 1,
        STATE_Load = 2,
        STATE_Run = 3
    };

    TUnk7F044260() TSTRIPPED;
    virtual ~TUnk7F044260();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    TINT m_iState;            // 0x2C
    TFLOAT m_fUnk30;          // 0x30
    TUnk7F008A70 m_oInput;    // 0x34
    TUnk7F071B74 m_oText;     // 0x54
    TUnk7F0703CC m_oPanel;    // 0x1C8
};

TUnk7F044260::TUnk7F044260() : m_iState(STATE_Frame1), m_fUnk30(0.0f) {}

TUnk7F044260::~TUnk7F044260() {}

TBOOL TUnk7F044260::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_oInput.Unk7F008E50(a_fDeltaTime);
    switch (m_iState) {
    case STATE_Frame1:
        m_iState = STATE_Frame2;
        break;
    case STATE_Frame2:
        m_iState = STATE_Load;
        break;
    case STATE_Load:
        m_oText.Hide();
        m_oPanel.Hide();
        m_iState = STATE_Run;
        break;
    case STATE_Run:
        lbl_8013552C->Unk7F0C54F4(a_fDeltaTime, 0);
        lbl_80135560->Unk2(a_fDeltaTime);
        break;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void TUnk7F044260::OnInsertion()
{
    AGameState::OnInsertion();
    lbl_80135134->Unk7F029DBC()->LookAt(TVector4(-10.0f, -20.0f, 0.0f, 1.0f), TVector4(20.0f, 0.0f, 0.0f, 1.0f));
    lbl_80135134->Unk7F029DBC()->Unk7F029BF0(TFALSE);

    m_oText.SetFont(lbl_80135214, 200.0f);
    m_oText.Unk7F071E48((const TWCHAR *)lbl_80135774->Unk7F18ECE0(0x18), TTRUE);
    m_oText.Show();
    m_oPanel.SetColour(0x333333FF);
    m_oPanel.Show();
    lbl_80135224->Unk7F0676B4()->AddChildTail(&m_oPanel);
    lbl_80135224->Unk7F0676B4()->AddChildTail(&m_oText);

    AProjectileManager::ms_pSingleton->InitPool(0, 10);
    lbl_80135560->Unk7F0D4864(0, 10);
    lbl_80135560->Unk7F0D4CE0(0, TVector4(0.0f, -15.0f, 1.0f, 1.0f), TVector4::VEC_POSX, 0, 1, 0, -1, TNULL, -1);
    m_fUnk30 = 0.0f;
}

void TUnk7F044260::OnRemoval()
{
    lbl_801352EC->Unk7F08D3A4();
    lbl_8013552C->Unk7F0C54A0();
    lbl_80135560->Unk1();
    AProjectileManager::ms_pSingleton->DeletePools();
    lbl_80135084->Unk7F006C50();
    delete lbl_80135084;
    Unk7F0C647C();
    m_oPanel.RemoveSelf();
    m_oText.RemoveSelf();
    AGameState::OnRemoval();
    lbl_801351C8->fn_7F0460C0(new (g_apPoolBlocks[0]) TUnk7F043934());
}

void TUnk7F044260::OnActivate()
{
    lbl_80135098->Unk7F00A374(0);
    m_oInput.Unk7F008E50(0.0f);
    AGameState::OnActivate();
}

void TUnk7F044260::OnDeactivate()
{
    AGameState::OnDeactivate();
}

// Left out by the linker; its constant is still there.
static TSTRIPPED TFLOAT TUnk7F044260_Stripped() { return -1.0f; }
