// Unit 0x7F04ACD4-0x7F04C94C: AEndLevelMenuState.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/T2DList.h"
#include "toshi/TString8.h"
#include "toshi/TMemory.h"
#include "game/AGameState.h"
#include "game/TUnk7F008A70.h"
#include "game/AAssetStreaming.h"
#include "game/TUnk80135098.h"
#include "game/ARenderer.h"
#include "game/TUnk7F05023C.h"
#include "game/TUnk7F0694B0.h"
#include "game/TUnk7F18BD34.h"
#include "game/ABaseMenuState.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk801350BC.h"
#include "game/PoolBlocks.h"
#include "game/MainMenuStates.h"

class AEndLevelMenuState : public AGameState {
    TDECLARE_CLASS();

public:
    AEndLevelMenuState(const TString8 &a_rString);
    virtual ~AEndLevelMenuState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TINT Unk7F045B0C();

    void Unk7F04AF44();
    void Unk7F04AF90() __asm__("fn_7F04AF90");
    void Unk7F04BB34() __asm__("fn_7F04BB34");
    void Unk7F04BF3C() __asm__("fn_7F04BF3C");
    void Unk7F04C470();
    void Unk7F04C818();

    TString8 m_oUnk2C;
    TINT m_iState;
    TUnk7F008A70 m_oUnk3C;
    TUnk7F18BD34 *m_pUnk5C;
    TUnk7F18BD34 *m_pUnk60;
    TUnk7F18BD34 *m_pUnk64;
    TUnk7F0694B0 *m_pUnk68;
    TUnk7F18BD34 *m_pUnk6C;
    TUnk7F18BD34 *m_pUnk70;
    TUnk7F18BD34 *m_pUnk74;
    TUnk7F18BD34 *m_pUnk78;
    TUnk7F18BD34 *m_pUnk7C;
    TUnk7F18BD34 *m_pUnk80;
    TUnk7F18BD34 *m_pUnk84;
    TUnk7F18BD34 *m_pUnk88;
    TUnk7F18BD34 *m_pUnk8C;
    TUnk7F18BD34 *m_pUnk90;
    TUnk7F18BD34 *m_pUnk94;
    TWCHAR m_awUnk98[4];
    TUnk7F18BD34 *m_pUnkA0;
    TWCHAR m_awUnkA4[4];
    TUnk7F18BD34 *m_pUnkAC;
    TUnk7F18BD34 *m_pUnkB0;
    TUnk7F18BD34 *m_pUnkB4;
    TUINT8 m_aUnkB8[0x0C];
    TUnk7F18BD34 *m_pUnkC4;
    TINT m_iUnkC8;
    TUnk7F18BD34 m_oUnkCC;
};

class TUnk7F067140 {
public:
    void Unk7F067474(TINT a_iUnk) __asm__("LoadLibrary__12TUnk80135224i");
    TUnk7F18BD34 *Unk7F0676B4() __asm__("GetRootElement__12TUnk80135224");
    void Unk7F0674FC(TINT a_iUnk) __asm__("UnloadLibrary__12TUnk80135224i");
};

extern TUnk7F05023C *lbl_801351E8 __asm__("lbl_801351E8");
extern TUnk7F067140 *lbl_80135224 __asm__("lbl_80135224");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");

extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");

TDEFINE_CLASS_NORUNTIME(AEndLevelMenuState, AGameState, 0x10000, 1);

AEndLevelMenuState::AEndLevelMenuState(const TString8 &a_rString)
    : m_oUnk2C(a_rString), m_iState(0), m_iUnkC8(0)
{
    lbl_80135098->Unk7F00A374(0);
    m_oUnk3C.Unk7F00976C(1, 0, -1.0f);
}

AEndLevelMenuState::~AEndLevelMenuState() {}

TBOOL AEndLevelMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_oUnk3C.Unk7F008E50(a_fDeltaTime);
    if (m_iState == 0) {
        if (AAssetStreaming::ms_pSingleton->HasActiveJobs())
            return AGameState::OnUpdate(a_fDeltaTime);
        Unk7F04AF44();
        Unk7F04AF90();
        m_iState = 1;
    }
    if (m_oUnk3C.Unk7F0097D0(1)) {
        if (m_iState != 1)
            return TTRUE;
        Unk7F04BB34();
        m_iState = 2;
        Unk7F04BF3C();
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AEndLevelMenuState::OnInsertion()
{
    TUnk7F067140 *pUnk = lbl_80135224;
    pUnk->Unk7F067474(2);
    pUnk->Unk7F067474(4);
    pUnk->Unk7F067474(3);
    m_iState = 0;

    TFLOAT fWidth;
    TFLOAT fHeight;
    pUnk->Unk7F0676B4()->GetDimensions(fWidth, fHeight);
    m_oUnkCC.TUnk7F18BD34::SetDimensions(fWidth, fHeight);
    AGameState::OnInsertion();
}

void AEndLevelMenuState::Unk7F04AF44()
{
    if (TUnk801350BC::ms_pSingleton->m_iUnk08 != 0x1D) {
        TUnk801350BC::ms_pSingleton->Unk7F0128C0();
        TUnk801350BC::ms_pSingleton->Unk7F011FA0(0x1D, 1.0f, 30.0f);
    }
}

void AEndLevelMenuState::Unk7F04BB34()
{
    {
        TUnk7F18BD34 *p = m_pUnk64;
        p->RemoveSelf();
        delete m_pUnk64;
    }

    {
        TUnk7F18BD34 *p = m_pUnk60;
        p->RemoveSelf();
        delete m_pUnk60;
    }

    {
        TUnk7F18BD34 *p = m_pUnk78;
        p->RemoveSelf();
        delete m_pUnk78;
    }

    {
        TUnk7F18BD34 *p = m_pUnk7C;
        p->RemoveSelf();
        delete m_pUnk7C;
    }

    {
        TUnk7F18BD34 *p = m_pUnk80;
        p->RemoveSelf();
        delete m_pUnk80;
    }

    {
        TUnk7F18BD34 *p = m_pUnk74;
        p->RemoveSelf();
        delete m_pUnk74;
    }

    {
        TUnk7F18BD34 *p = m_pUnk70;
        p->RemoveSelf();
        delete m_pUnk70;
    }

    {
        TUnk7F18BD34 *p = m_pUnk8C;
        p->RemoveSelf();
        delete m_pUnk8C;
    }

    {
        TUnk7F18BD34 *p = m_pUnk90;
        p->RemoveSelf();
        delete m_pUnk90;
    }

    {
        TUnk7F18BD34 *p = m_pUnk94;
        p->RemoveSelf();
        delete m_pUnk94;
    }

    {
        TUnk7F18BD34 *p = m_pUnk88;
        p->RemoveSelf();
        delete m_pUnk88;
    }

    {
        TUnk7F18BD34 *p = m_pUnk84;
        p->RemoveSelf();
        delete m_pUnk84;
    }

    {
        TUnk7F18BD34 *p = m_pUnkA0;
        p->RemoveSelf();
        delete m_pUnkA0;
    }

    {
        TUnk7F18BD34 *p = m_pUnkAC;
        p->RemoveSelf();
        delete m_pUnkAC;
    }

    {
        TUnk7F18BD34 *p = m_pUnk6C;
        p->RemoveSelf();
        delete m_pUnk6C;
    }

    {
        TUnk7F18BD34 *p = m_pUnk5C;
        p->RemoveSelf();
        delete m_pUnk5C;
    }

    {
        TUnk7F0694B0 *p = m_pUnk68;
        p->Unk7F069764();
        delete m_pUnk68;
    }
}

void AEndLevelMenuState::Unk7F04C470()
{
    {
        TUnk7F18BD34 *p = m_pUnk64;
        p->RemoveSelf();
        delete m_pUnk64;
    }

    {
        TUnk7F18BD34 *p = m_pUnk60;
        p->RemoveSelf();
        delete m_pUnk60;
    }

    {
        TUnk7F18BD34 *p = m_pUnkB0;
        p->RemoveSelf();
        delete m_pUnkB0;
    }

    {
        TUnk7F18BD34 *p = m_pUnkB4;
        if (p != TNULL) {
            p->RemoveSelf();
            delete m_pUnkB4;
        }
    }

    {
        TUnk7F18BD34 *p = m_pUnkC4;
        p->RemoveSelf();
        delete m_pUnkC4;
    }

    {
        TUnk7F18BD34 *p = m_pUnk6C;
        p->RemoveSelf();
        delete m_pUnk6C;
    }

    {
        TUnk7F18BD34 *p = m_pUnk5C;
        p->RemoveSelf();
        delete m_pUnk5C;
    }

    m_pUnk68->Unk7F069764();
    delete m_pUnk68;
}

void AEndLevelMenuState::OnRemoval()
{
    TUnk801350BC::ms_pSingleton->Unk7F0128C0();

    if (m_iState == 1)
        Unk7F04BB34();
    else if (m_iState == 2)
        Unk7F04C470();

    lbl_80135224->Unk7F0674FC(2);
    lbl_80135224->Unk7F0674FC(3);
    lbl_80135224->Unk7F0674FC(4);

    TUnk7F086C1C *pMgr = lbl_801352C8;
    if (lbl_801351E8->m_oUnk04.m_iUnk8 == 2) {
        ARenderer::ms_pSingleton->m_bSkipFrame = 1;
        pMgr->Unk7F088808();
        ARenderer::ms_pSingleton->m_bSkipFrame = 1;
    } else if (lbl_801351E8->m_oUnk04.m_iUnk8 == 1) {
        ARenderer::ms_pSingleton->m_bSkipFrame = 1;
        pMgr->Unk7F089424();
        ARenderer::ms_pSingleton->m_bSkipFrame = 1;
    } else if (lbl_801351E8->m_oUnk04.m_iUnk8 == 0) {
        AMainMenuState *pState = new (g_apPoolBlocks[0]) AMainMenuState();
        pState->Unk7F050CE4(0);
    }

    lbl_801351E8->Unk7F050D14(0, 2);
    m_oUnkCC.RemoveSelf();
    AGameState::OnRemoval();
}

void AEndLevelMenuState::OnActivate()
{
    lbl_801351E8->Unk7F051010(0x3B);
    lbl_801351E8->Unk7F050EAC();
    lbl_80135224->Unk7F0676B4()->AddChildTail(&m_oUnkCC);
}

void AEndLevelMenuState::OnDeactivate()
{
    m_oUnkCC.RemoveSelf();
    lbl_801351E8->Unk7F050E54();
}

void AEndLevelMenuState::Unk7F04C818()
{
    m_iUnkC8 = 1;
    lbl_801351E8->Unk7F050D14(1, 0);
}

TINT AEndLevelMenuState::Unk7F045B0C()
{
    return TTRUE;
}
