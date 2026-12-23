// Unit 0x7F043448-0x7F043934: APlayerDeathState, which fades out when the
// players have died and waits for the level to start again.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AGameState.h"
#include "game/GameWorld.h"
#include "game/TUnk7F06FFA8.h"
#include "game/TUnk80135224.h"
#include "game/TUnkStateMgr.h"

class APlayerDeathState : public AGameState {
    TDECLARE_CLASS();

public:
    // m_iState
    enum {
        State_Done = -1,
        State_FadingOut = 0,
        State_Restarting = 1,
        State_Loading = 2,
        State_FadingIn = 3
    };

    APlayerDeathState(TFLOAT a_fFadeTime = 1.0f);
    virtual ~APlayerDeathState();
    virtual TBOOL Unk7F045AFC() { return TTRUE; }
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual TBOOL Unk7F045B04() { return TFALSE; }
    virtual TINT Unk7F045B0C() { return TTRUE; }
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TINT m_iState;        // 0x2C
    TFLOAT m_fTime;       // 0x30: in this state
    TFLOAT m_fFadeTime;   // 0x34
    TUnk7F06FFA8 m_oText; // 0x38: "loading"
};

class TUnk7F08DA74Host {
public:
    TBOOL Unk7F08DA74() __asm__("fn_7F08DA74");
    TBOOL Unk7F08DA14() __asm__("fn_7F08DA14");
};

extern TUnk7F08DA74Host *lbl_801352EC __asm__("lbl_801352EC");
extern TINT lbl_80135304 __asm__("lbl_80135304");
extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");

TDEFINE_CLASS(APlayerDeathState, AGameState, 0x10000, 4);

APlayerDeathState::APlayerDeathState(TFLOAT a_fFadeTime)
    : m_iState(State_Done), m_fTime(0.0f), m_fFadeTime(a_fFadeTime)
{
}

APlayerDeathState::~APlayerDeathState() {}

void APlayerDeathState::OnInsertion()
{
    lbl_801351C8->Unk7F046518(TTRUE);
    lbl_801351C8->Unk7F0465E4(m_fFadeTime);
    m_iState = State_FadingOut;
    m_fTime = 0.0f;
    AGameState::OnInsertion();
}

void APlayerDeathState::OnRemoval()
{
    lbl_801351C8->Unk7F046518(TFALSE);
    m_iState = State_Done;
    AGameState::OnRemoval();
}

TBOOL APlayerDeathState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_fTime += a_fDeltaTime;
    switch (m_iState) {
    case State_FadingOut:
        if (!(m_fTime < m_fFadeTime)) {
            m_iState = State_Restarting;
            m_fTime = 0.0f;
            lbl_80135304 = 3;
        }
        break;
    case State_Restarting:
        if (!(m_fTime <= 0.55f)) {
            m_iState = State_Loading;
            m_fTime = 0.0f;
            if (lbl_801352EC->Unk7F08DA74() == TTRUE || lbl_801352EC->Unk7F08DA14() == TTRUE)
                lbl_80135224->Unk7F0676B4()->AddChildTail(&m_oText);
        }
        break;
    case State_Loading:
        if (!lbl_801352EC->Unk7F08DA74() && !lbl_801352EC->Unk7F08DA14()) {
            m_iState = State_FadingIn;
            m_fTime = 0.0f;
            m_oText.RemoveSelf();
            lbl_801351C8->Unk7F046638(1.0f);
            lbl_80135304 = 2;
        }
        break;
    case State_FadingIn:
        if (!(m_fTime < 1.0f))
            m_iState = State_Done;
        break;
    case State_Done:
        return TTRUE;
    }
    if (m_iState == State_FadingOut || m_iState == State_FadingIn) {
        lbl_8013552C->Unk7F0C54F4(0, a_fDeltaTime);
        lbl_8013558C->Unk7F10E558(a_fDeltaTime);
        AProjectileManager::GetSingleton()->Tick(a_fDeltaTime);
        lbl_80135560->Unk2(a_fDeltaTime);
        lbl_8013530C->Unk7F090230(a_fDeltaTime);
        lbl_801355B0->Unk7F13BC4C(a_fDeltaTime);
        lbl_801355BC->Unk7F14500C(a_fDeltaTime);
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

TFLOAT APlayerDeathState::UnkStripped() { return -1.0f; }
