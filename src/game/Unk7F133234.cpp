// Unit 0x7F133234-0x7F134184: APropHint, something that gives hints.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AConfirmationState.h"
#include "game/AEntityIOPacket.h"
#include "game/APropHint.h"
#include "game/ASimpleVOManager.h"
#include "game/ASoundManager.h"
#include "game/PoolBlocks.h"
#include "game/SoundFunctions.h"
#include "game/TUnk7F004000.h"
#include "game/AEntityParams.h"
#include "game/TUnk7F082750.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk7F087668.h"
#include "game/TUnk80135248.h"
#include "game/TUnk80135250.h"
#include "game/TUnk80135254.h"
#include "game/TUnkStateMgr.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"

extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern TUnk7F004000 lbl_800AD55C __asm__("lbl_800AD55C");
extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");

TDEFINE_CLASS(APropHint, AProp, 0x10000, 16);

APropHint::APropHint()
    : m_oShadow(TFALSE, 1.0f), m_eState(HINTSTATE_Idle), m_iText(-1), m_iAnimSpawn(-1), m_iAnimIdle(-1), m_iAnimInteract(-1), m_iAnimDestroy(-1),
      m_bStartHidden(TFALSE), m_bDestroyAfterHint(TFALSE), m_fDestroyDelay(0.0f), m_fDestroyTimer(0.0f), m_pIcon(TNULL), m_bHasNews(TFALSE),
      m_iIconFrames(0), m_pInteractIcon(TNULL), m_bCanShowInteractIcon(TFALSE), m_iQuestion(-1), m_bAsking(TFALSE), m_iIconType(-1),
      m_fVoiceTime(0.0f)
{
}

APropHint::~APropHint() {}

inline void APropHint::Hide()
{
    SetVisible(TFALSE);
    Unk7F0C2134(0);
    m_pFlags->m_uFlags |= 0x4000;
}

void APropHint::ProcessParams(AEntityParams *a_pProperties)
{
    AProp::ProcessParams(a_pProperties);
    const TCHAR *szText;
    a_pProperties->Unk7F0C910C(&szText, "TextID");
    m_iText = TUnk7F087668::ms_pSingleton->GetStringID(szText);
    const TCHAR *szVoice;
    a_pProperties->Unk7F0C910C(&szVoice, "VO_ID");
    m_iVoice = fn_7F016020()->Unk7F0156F0(szVoice);
    m_iAnimSpawn = Unk7F0CB0E4("anim_spawn");
    m_iAnimIdle = Unk7F0CB0E4("anim_idle");
    m_iAnimInteract = Unk7F0CB0E4("anim_interact");
    a_pProperties->Unk7F0C8EF8(&m_bStartHidden, "StartHidden");
    if (m_bStartHidden)
        Hide();
    else
        Unk7F0CB134(m_iAnimIdle, 0.0f, 0.15f, 1.0f, 1.0f);
    a_pProperties->Unk7F0C8EF8(&m_bDestroyAfterHint, "DestroyAfterHint");
    if (m_bDestroyAfterHint) {
        m_iAnimDestroy = Unk7F0CB0E4("anim_destroy");
        a_pProperties->Unk7F0C8E44(&m_fDestroyDelay, "DestroyDelay");
    }
    a_pProperties->Unk7F0C910C(&m_szLevelComplete, "LevelCompleteDependency");
    a_pProperties->Unk7F0C910C(&m_szLevelEnd, "LevelEndDependency");
    TINT iIconType;
    a_pProperties->Unk7F0C8D90(&iIconType, "IconType");
    if (iIconType == 0)
        m_iIconType = -1;
    else
        m_iIconType = iIconType;
    a_pProperties->Unk7F0C8EF8(&m_bCanShowInteractIcon, "CanShowInteractIcon");
    const TCHAR *szQuestion;
    a_pProperties->Unk7F0C910C(&szQuestion, "ConfirmationDialogLocaleID");
    if (TStringManager::String8Length(szQuestion) != 0)
        m_iQuestion = TUnk7F087668::ms_pSingleton->GetStringID(szQuestion);
}

void APropHint::PostCreate()
{
    AProp::PostCreate();
    TUnk7F086C1C *pGame = lbl_801352C8;
    TBOOL bHidden = m_bStartHidden;
    if (TStringManager::String8Compare(m_szLevelEnd, "") != 0) {
        if (pGame->IsLevelDone(m_szLevelEnd) == TTRUE)
            bHidden = TTRUE;
    }
    if (TStringManager::String8Compare(m_szLevelComplete, "") != 0) {
        if (!pGame->IsLevelDone(m_szLevelComplete))
            bHidden = TTRUE;
        TBOOL bHasIcon = m_iIconType != -1;
        SetHasNews(bHasIcon && pGame->Unk7F08BE50() == pGame->GetLevelIndex(m_szLevelComplete));
    }
    if (m_pUnk74 && pGame->Unk7F08AE44(m_pUnk74->m_pBuffer))
        bHidden = TTRUE;
    if (bHidden == TTRUE) {
        GetCollisionObject()->m_iUnk8C = 0;
        Hide();
    }
    m_bCanShowInteractIcon = m_bCanShowInteractIcon && !bHidden;
}

void APropHint::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iUnk0 == 1 && !m_bStartHidden) {
        if (m_eState == HINTSTATE_Idle && IsFlagged(4)) {
            StartHint();
            m_pFlags->m_uFlags &= ~0x4000;
        }
    } else if (a_rcPacket.m_iUnk0 == 2) {
        if (fn_7F016020()->Unk7F014E1C(m_iVoice) != 4 && m_iText < 0) {
            // It has nothing to say.
            Unk7F0CBAC4(this);
        } else if (m_eState != HINTSTATE_Hint) {
            StartHint();
            m_pFlags->m_uFlags &= ~0x4000;
        }
    } else if (a_rcPacket.m_iUnk0 == 1 && m_bStartHidden == TTRUE && !IsFlagged(4)) {
        GetCollisionObject()->m_iUnk8C = ~0xB0;
        SetVisible(TTRUE);
        Unk7F0C2134(1);
        m_eState = HINTSTATE_Spawn;
        Unk7F0CB134(m_iAnimSpawn, 0.0f, 0.15f, 1.0f, 1.0f);
        m_pFlags->m_uFlags &= ~0x4000;
    }
}

void APropHint::StartHint()
{
    if (m_iText >= 0)
        lbl_80135248->Unk7F0765B8(m_iText, GetData()->m_fTextTime);
    if (fn_7F016020()->Unk7F014E1C(m_iVoice) == 4) {
        ASimpleVOManager::ms_pSingleton->Stop();
        ASimpleVOManager::ms_pSingleton->Play(m_iVoice);
        m_fVoiceTime = ASoundManager::GetSingleton()->Unk7F01B32C(m_iVoice);
        if (m_iVoice == 720)
            m_fVoiceTime += 0.5f;
    }
    Unk7F0CB134(m_iAnimInteract, 0.0f, 0.15f, 1.0f, 1.0f);
    m_eState = HINTSTATE_Hint;
    if (m_pUnk74)
        Unk7F0C22DC();
}

void APropHint::Tick(TFLOAT a_fDeltaTime)
{
    AProp::Tick(a_fDeltaTime);
    if (m_bAsking && m_iAnswer) {
        lbl_800AD55C.Unk7F004CA0(0);
        m_bAsking = TFALSE;
        if (m_iAnswer == 1) {
            TUnk7F0CB7D4::Unk7F0CBAC4(this);
            return;
        }
    }
    if (m_eState == HINTSTATE_Spawn) {
        if (Unk7F0CB23C(m_iAnimSpawn))
            StartHint();
    } else if (m_eState == HINTSTATE_Hint) {
        m_fVoiceTime -= a_fDeltaTime;
        if ((ASimpleVOManager::ms_pSingleton->m_iState == ASimpleVOManager::STATE_LOADING || ASimpleVOManager::ms_pSingleton->IsPlaying()) &&
            m_fVoiceTime > 0.0f) {
            if (Unk7F0CB23C(m_iAnimInteract))
                Unk7F0CB134(m_iAnimInteract, 0.0f, 0.15f, 1.0f, 1.0f);
        } else if (Unk7F0CB23C(m_iAnimInteract) || (m_iVoice != -1 && m_fVoiceTime <= 0.0f)) {
            Unk7F0CBAC4(this);
            Unk7F0CB2E0();
            if (m_bDestroyAfterHint) {
                m_eState = HINTSTATE_Wait;
                m_fDestroyTimer = m_fDestroyDelay;
            } else {
                m_eState = HINTSTATE_Idle;
            }
            Unk7F0CB134(m_iAnimIdle, 0.0f, 0.15f, 1.0f, 1.0f);
        }
    } else if (m_eState == HINTSTATE_Wait) {
        m_fDestroyTimer -= a_fDeltaTime;
        if (m_fDestroyTimer < 0.0f) {
            m_eState = HINTSTATE_Destroy;
            Unk7F0CB134(m_iAnimDestroy, 0.0f, 0.15f, 1.0f, 1.0f);
        }
    } else if (m_eState == HINTSTATE_Destroy) {
        if (Unk7F0CB23C(m_iAnimDestroy))
            Hide();
    }
    if (m_bHasNews == TTRUE && (GetFlags() & 0xE00) == 0x800 && ++m_iIconFrames > 120) {
        lbl_80135254->Unk7F07B38C(m_pIcon);
        m_pIcon = TNULL;
    }
    if (IsFlagged(4))
        m_oShadow.Unk7F09037C(GetPosition(), GetCollisionObject(), IsFlagged(0x8000));
    ShowInteractIcon(m_bCanShowInteractIcon == TTRUE && (GetFlags() & 0xE00) == 0x800 && IsFlagged(4));
    Unk7F134088();
}

void APropHint::SetVisible(TBOOL a_bVisible)
{
    AProp::SetVisible(a_bVisible);
    m_oShadow.SetFlag2(a_bVisible);
}

void APropHint::OnLODChanging(TINT a_iLOD)
{
    AProp::OnLODChanging(a_iLOD);
    if (IsFlagged(4) && m_bHasNews)
        ShowIcon(a_iLOD != 0x800);
}

void APropHint::ShowIcon(TBOOL a_bShow)
{
    if (a_bShow) {
        m_iIconFrames = 0;
        if (!m_pIcon && m_iIconType != -1)
            m_pIcon = lbl_80135254->Unk7F07B2E0(this, m_iIconType, 0);
    } else {
        lbl_80135254->Unk7F07B38C(m_pIcon);
        m_pIcon = TNULL;
    }
}

void APropHint::SetHasNews(TBOOL a_bHasNews)
{
    m_bHasNews = a_bHasNews;
    if (a_bHasNews)
        ShowIcon(TTRUE);
}

void APropHint::ShowInteractIcon(TBOOL a_bShow)
{
    if (a_bShow) {
        if (!m_pInteractIcon) {
            m_pInteractIcon = lbl_80135250->Unk7F07A63C(0);
            m_pInteractIcon->m_pOwner = this;
        }
    } else if (m_pInteractIcon) {
        lbl_80135250->Unk7F07A6D0(m_pInteractIcon);
        m_pInteractIcon = TNULL;
    }
}

void APropHint::Unk7F0CBAC4(ABaseEntity *a_pEntity)
{
    if (m_iQuestion < 0) {
        TUnk7F0CB7D4::Unk7F0CBAC4(a_pEntity);
    } else {
        lbl_800AD55C.Unk7F004CA0(1);
        lbl_801351C8->fn_7F0460C0(new (g_apPoolBlocks[0]) AConfirmationState(T2Locale::ms_pSingleton->GetString(m_iQuestion), T2Locale::ms_pSingleton->GetString(49),
                                                                           T2Locale::ms_pSingleton->GetString(50), &m_iAnswer, TTRUE));
        m_bAsking = TTRUE;
    }
}

void APropHint::Unk7F134088() {}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT APropHint_Stripped()
{
    return -1.0f;
}
