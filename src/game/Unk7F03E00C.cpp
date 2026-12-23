// Registers class AFlythroughState.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/AGameState.h"
#include "game/TUnk80135098.h"
#include "game/GameWorld.h"
#include "game/TUnkStateMgr.h"

class AScriptedCamera {
public:
    TBOOL IsAnimating();
    void StopAnimation();
    void PlayAnimation(const TCHAR *a_szName);
};

class TUnkCameraManager {
public:
    void Unk7F029DD0(TINT a_iIndex) __asm__("Unk7F029DD0__12TUnk80135134i");
    AScriptedCamera *Unk7F029DBC() __asm__("Unk7F029DBC__12TUnk80135134");

    TUINT8 m_aUnk[0xC];
    AScriptedCamera *m_pCamera;
};

class TUnk7F02218C {
public:
    void Unk7F02218C(TFLOAT a_fDelta) __asm__("fn_7F02218C");
};

class TUnk7F1353C8Global {
public:
    void Unk7F0767AC(TFLOAT a_fDelta) __asm__("fn_7F0767AC");
};

extern TUnkCameraManager *lbl_80135134 __asm__("lbl_80135134");
extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");
extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F02218C *lbl_801350F0 __asm__("_9AJobQueue.ms_Instance");
extern TUnk7F1353C8Global *lbl_80135248 __asm__("lbl_80135248");

class AFlythroughState : public AGameState {
    TDECLARE_CLASS();

public:
    AFlythroughState(const TCHAR *a_szAnimation = "");
    virtual ~AFlythroughState();

    virtual TBOOL Unk7F045AFC() { return TTRUE; }
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TINT Unk7F045B0C() { return TTRUE; }
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TString8 m_oAnimation; // 0x2C: the camera's animation
    TINT m_iState;         // 0x38
    TINT m_iUnk3C;         // 0x3C
};

extern TINT lbl_80135764 __asm__("lbl_80135764");

void Unk7F18C6E4(TINT a_iValue) __asm__("fn_7F18C6E4");

TDEFINE_CLASS(AFlythroughState, AGameState, 0x10000, 4);

AFlythroughState::AFlythroughState(const TCHAR *a_szAnimation)
    : m_oAnimation(a_szAnimation), m_iState(0), m_iUnk3C(0)
{
}

AFlythroughState::~AFlythroughState() {}

TBOOL AFlythroughState::OnUpdate(TFLOAT a_fDeltaTime)
{
    switch (m_iState) {
    case 0:
        if (!lbl_80135134->m_pCamera->IsAnimating()) {
            m_iState = 1;
            lbl_801351C8->Unk7F0465E4(1.0f);
        }
        break;
    case 1:
        if (!lbl_801351C8->Unk7F046690()) {
            m_iState = 2;
            return TTRUE;
        }
        break;
    case 2:
        return TTRUE;
    }

    if ((lbl_80135098->Unk7F00A960(0x20) == 1 && !lbl_801351C8->Unk7F046690()) ||
        (m_iState != 1 && m_iUnk3C == 1)) {
        lbl_80135134->m_pCamera->StopAnimation();
        lbl_801351C8->Unk7F0465E4(1.0f);
        m_iState = 1;
        m_iUnk3C = 0;
    }

    lbl_8013552C->Unk7F0C54F4(0, a_fDeltaTime);
    lbl_8013558C->Unk7F10E558(a_fDeltaTime);
    AProjectileManager::GetSingleton()->Tick(a_fDeltaTime);
    lbl_80135560->Unk2(a_fDeltaTime);
    lbl_8013530C->Unk7F090230(a_fDeltaTime);
    lbl_801355B0->Unk7F13BC4C(a_fDeltaTime);
    lbl_801355BC->Unk7F14500C(a_fDeltaTime);
    lbl_801350F0->Unk7F02218C(a_fDeltaTime);
    lbl_80135248->Unk7F0767AC(a_fDeltaTime);
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AFlythroughState::OnInsertion()
{
    lbl_80135134->Unk7F029DD0(1);
    lbl_80135134->Unk7F029DBC()->PlayAnimation(m_oAnimation.m_pBuffer);
    lbl_801351C8->Unk7F046638(1.0f);
    lbl_80135560->Unk7F0D7094(1);
    lbl_80135098->Unk7F00A374(3);
    Unk7F18C6E4(lbl_80135764 & ~1);
    lbl_801351C8->Unk7F04686C(1, 0.0f);
    AGameState::OnInsertion();
}

void AFlythroughState::OnRemoval()
{
    lbl_80135134->Unk7F029DD0(0);
    lbl_80135560->Unk7F0D7094(0);
    lbl_80135098->Unk7F00A374(2);
    Unk7F18C6E4(lbl_80135764 | 1);
    lbl_801351C8->Unk7F04686C(0, 0.0f);
    lbl_801351C8->Unk7F046638(0.5f);
    AGameState::OnRemoval();
}

void AFlythroughState::OnActivate()
{
    AGameState::OnActivate();
}

void AFlythroughState::OnDeactivate()
{
    AGameState::OnDeactivate();
}

TFLOAT AFlythroughState::UnkStripped() { return -1.0f; }
