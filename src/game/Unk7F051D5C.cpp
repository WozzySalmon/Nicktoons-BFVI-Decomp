// Unit 0x7F051D5C-0x7F0522A0: ASplashScreenState, "press start" and then the
// main menu or, if nobody does, a movie.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/MainMenuStates.h"
#include "game/PoolBlocks.h"
#include "game/TUnk7F043D8C.h"
#include "game/TUnk7F05023C.h"
#include "game/TUnk7F0683D0.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk80135098.h"
#include "game/TUnk801350BC.h"
#include "game/TUnk80135224.h"
#include "game/TUnkStateMgr.h"

class ASplashScreenState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    // m_iNext
    enum {
        Next_None = 0,
        Next_MainMenu = 1,
        Next_Movie = 2
    };

    ASplashScreenState();
    virtual ~ASplashScreenState() {}
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    TINT m_iNext;         // 0x15CC
    TUnk7F0683D0 m_oText; // 0x15D0
    TFLOAT m_fTime;       // 0x1934
};

extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F05023C *lbl_801351E8 __asm__("lbl_801351E8");
extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");
extern TUnk801350BC *lbl_801350BC __asm__("lbl_801350BC");

void fn_7F044E18(const TCHAR *a_szName, TINT a_iUnk) __asm__("fn_7F044E18");
void fn_7F044EB0() __asm__("fn_7F044EB0");
void fn_7F045014() __asm__("fn_7F045014");

TClass *ASplashScreenState::GetClass() const { return &ms_oClass; }
TObject *ASplashScreenState::CreateTObject() { return (TObject *)new ASplashScreenState(); }
TObject *ASplashScreenState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASplashScreenState(); }
void ASplashScreenState::InitialiseClass() {}
void ASplashScreenState::DeinitialiseClass() {}
TClass ASplashScreenState::ms_oClass("ASplashScreenState", &ABaseMenuState::ms_oClass, ASplashScreenState::CreateTObject, ASplashScreenState::CreateTObjectInPlace,
                       ASplashScreenState::InitialiseClass, ASplashScreenState::DeinitialiseClass, 0x10000,
                       sizeof(ASplashScreenState), 4);

ASplashScreenState::ASplashScreenState()
    : m_iNext(Next_None), m_fTime(0.0f)
{
    m_oUnk2C.Hide();
}

void ASplashScreenState::OnInsertion()
{
    TString8 strBackground("bkg_NBFVI_HASALPHA_ENG");
    fn_7F044E18(strBackground.GetBuffer(), 0);
    TUnk80135224Data *pData = lbl_80135224->m_pUnk58;
    m_oText.Unk7F06867C(lbl_80135774->Unk7F18ECE0(544));
    m_oText.Unk7F068644(&lbl_80135224->m_pUnk58->m_aUnk3EC);
    m_oText.Unk7F0685EC(&lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oText.Unk7F068848(TTRUE);
    m_oText.Unk7F068A18();
    m_oText.SetAnchors(7, 7);
    m_oText.m_oTransform.SetTranslation(pData->m_fUnkA08, -pData->m_fUnkA0C);
    ABaseMenuState::OnInsertion();
    Unk7F044FA8(13, 7, 0.0f, 0.0f);
    fn_7F045014();
}

void ASplashScreenState::OnRemoval()
{
    fn_7F044EB0();
    if (m_iNext == Next_MainMenu) {
        AMainMenuState *pMenu = new (g_apPoolBlocks[0]) AMainMenuState();
        pMenu->Unk7F050CE4(0);
    } else {
        lbl_801350BC->Unk7F0128C0();
        TUnk7F043D8C *pMovie = new (g_apPoolBlocks[0]) TUnk7F043D8C(117, "NT06_attractloop", 1, 0, new (g_apPoolBlocks[0]) ASplashScreenState());
        pMovie->m_iUnk478 = 1;
        lbl_801351C8->fn_7F0460C0(pMovie);
    }
    ABaseMenuState::OnRemoval();
}

TBOOL ASplashScreenState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_fTime += a_fDeltaTime;
    if (!(m_fTime < 20.0f)) {
        m_iNext = Next_Movie;
        return TTRUE;
    }
    if ((m_oText.m_iUnk214 == 2) == TTRUE) {
        m_iNext = Next_MainMenu;
        return TTRUE;
    }
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}

void ASplashScreenState::OnDeactivate()
{
    lbl_801351E8->Unk7F050E54();
    m_oText.RemoveSelf();
    ABaseMenuState::OnDeactivate();
}

void ASplashScreenState::OnActivate()
{
    lbl_80135224->Unk7F0676B4()->AddChildTail(&m_oText);
    ABaseMenuState::OnActivate();
    lbl_80135098->Unk7F00A374(4);
    Unk7F044FA8(13, 7, 0.0f, 0.0f);
    lbl_801351E8->Unk7F051010(0x40);
    lbl_801351E8->Unk7F050EAC();
}
