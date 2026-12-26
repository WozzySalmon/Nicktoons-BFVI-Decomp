// Unit 0x7F133234-0x7F134184: APropHint, something that gives hints.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ALocaleString.h"
#include "game/AConfirmationState.h"
#include "game/AEntityIOPacket.h"
#include "game/APropHint.h"
#include "game/ASimpleVOManager.h"
#include "game/ASoundManager.h"
#include "game/PoolBlocks.h"
#include "game/SoundFunctions.h"
#include "game/AApplication.h"
#include "game/AEntityParams.h"
#include "game/ACollisionObject.h"
#include "game/AGameEventManager.h"
#include "game/ALocaleEnumMap.h"
#include "game/AMessageBox.h"
#include "game/AUsePromptManager.h"
#include "game/AEntityIconManager.h"
#include "game/AGameStateController.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "game/ACollisionMasks.h"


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
    SetHash(0);
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Asleep;
}

void APropHint::ProcessParams(AEntityParams *a_pProperties)
{
    AProp::ProcessParams(a_pProperties);
    const TCHAR *szText;
    a_pProperties->GetValue(&szText, "TextID");
    m_iText = ALocaleEnumMap::ms_pSingleton->GetStringID(szText);
    const TCHAR *szVoice;
    a_pProperties->GetValue(&szVoice, "VO_ID");
    m_iVoice = GetSoundData()->FindSound(szVoice);
    m_iAnimSpawn = CreateManualAnimation("anim_spawn");
    m_iAnimIdle = CreateManualAnimation("anim_idle");
    m_iAnimInteract = CreateManualAnimation("anim_interact");
    a_pProperties->GetBoolValue(&m_bStartHidden, "StartHidden");
    if (m_bStartHidden)
        Hide();
    else
        AddManualAnimation(m_iAnimIdle, 0.0f, 0.15f, 1.0f, 1.0f);
    a_pProperties->GetBoolValue(&m_bDestroyAfterHint, "DestroyAfterHint");
    if (m_bDestroyAfterHint) {
        m_iAnimDestroy = CreateManualAnimation("anim_destroy");
        a_pProperties->GetValue(&m_fDestroyDelay, "DestroyDelay");
    }
    a_pProperties->GetValue(&m_szLevelComplete, "LevelCompleteDependency");
    a_pProperties->GetValue(&m_szLevelEnd, "LevelEndDependency");
    TINT iIconType;
    a_pProperties->GetValue(&iIconType, "IconType");
    if (iIconType == 0)
        m_iIconType = -1;
    else
        m_iIconType = iIconType;
    a_pProperties->GetBoolValue(&m_bCanShowInteractIcon, "CanShowInteractIcon");
    const TCHAR *szQuestion;
    a_pProperties->GetValue(&szQuestion, "ConfirmationDialogLocaleID");
    if (TStringManager::String8Length(szQuestion) != 0)
        m_iQuestion = ALocaleEnumMap::ms_pSingleton->GetStringID(szQuestion);
}

void APropHint::PostCreate()
{
    AProp::PostCreate();
    AGameEventManager *pGame = AGameEventManager::ms_pSingleton;
    TBOOL bHidden = m_bStartHidden;
    if (TStringManager::String8Compare(m_szLevelEnd, "") != 0) {
        if (pGame->IsLevelDone(m_szLevelEnd) == TTRUE)
            bHidden = TTRUE;
    }
    if (TStringManager::String8Compare(m_szLevelComplete, "") != 0) {
        if (!pGame->IsLevelDone(m_szLevelComplete))
            bHidden = TTRUE;
        TBOOL bHasIcon = m_iIconType != -1;
        SetHasNews(bHasIcon && pGame->GetLastDoneLevel() == pGame->GetLevelIndex(m_szLevelComplete));
    }
    if (m_pUnlockEvent && pGame->IsSubQuestDone(m_pUnlockEvent->m_pBuffer))
        bHidden = TTRUE;
    if (bHidden == TTRUE) {
        GetCollisionObject()->m_iGroups = 0;
        Hide();
    }
    m_bCanShowInteractIcon = m_bCanShowInteractIcon && !bHidden;
}

void APropHint::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Trigger && !m_bStartHidden) {
        if (m_eState == HINTSTATE_Idle && IsFlagged(AEntityFlags::FLAG_Visible)) {
            StartHint();
            m_pFlags->m_uFlags &= ~AEntityFlags::FLAG_Asleep;
        }
    } else if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Use) {
        if (GetSoundData()->GetCategory(m_iVoice) != ASoundData::CATEGORY_Speech && m_iText < 0) {
            // It has nothing to say.
            TriggerAllTargets(this);
        } else if (m_eState != HINTSTATE_Hint) {
            StartHint();
            m_pFlags->m_uFlags &= ~AEntityFlags::FLAG_Asleep;
        }
    } else if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Trigger && m_bStartHidden == TTRUE && !IsFlagged(AEntityFlags::FLAG_Visible)) {
        GetCollisionObject()->m_iGroups = CollisionMask_Solid;
        SetVisible(TTRUE);
        SetHash(1);
        m_eState = HINTSTATE_Spawn;
        AddManualAnimation(m_iAnimSpawn, 0.0f, 0.15f, 1.0f, 1.0f);
        m_pFlags->m_uFlags &= ~AEntityFlags::FLAG_Asleep;
    }
}

void APropHint::StartHint()
{
    if (m_iText >= 0)
        AMessageBox::ms_pSingleton->ShowText(m_iText, GetData()->m_fTextTime);
    if (GetSoundData()->GetCategory(m_iVoice) == ASoundData::CATEGORY_Speech) {
        ASimpleVOManager::ms_pSingleton->Stop();
        ASimpleVOManager::ms_pSingleton->Play(m_iVoice);
        m_fVoiceTime = ASoundManager::GetSingleton()->GetSoundLength(m_iVoice);
        if (m_iVoice == 720)
            m_fVoiceTime += 0.5f;
    }
    AddManualAnimation(m_iAnimInteract, 0.0f, 0.15f, 1.0f, 1.0f);
    m_eState = HINTSTATE_Hint;
    if (m_pUnlockEvent)
        DoLevelEvent();
}

void APropHint::Tick(TFLOAT a_fDeltaTime)
{
    AProp::Tick(a_fDeltaTime);
    if (m_bAsking && m_iAnswer) {
        g_oTheApp.SetPaused(0);
        m_bAsking = TFALSE;
        if (m_iAnswer == 1) {
            ATriggerUtil::TriggerAllTargets(this);
            return;
        }
    }
    if (m_eState == HINTSTATE_Spawn) {
        if (IsManualAnimationFinished(m_iAnimSpawn))
            StartHint();
    } else if (m_eState == HINTSTATE_Hint) {
        m_fVoiceTime -= a_fDeltaTime;
        if ((ASimpleVOManager::ms_pSingleton->m_iState == ASimpleVOManager::STATE_LOADING || ASimpleVOManager::ms_pSingleton->IsPlaying()) &&
            m_fVoiceTime > 0.0f) {
            if (IsManualAnimationFinished(m_iAnimInteract))
                AddManualAnimation(m_iAnimInteract, 0.0f, 0.15f, 1.0f, 1.0f);
        } else if (IsManualAnimationFinished(m_iAnimInteract) || (m_iVoice != -1 && m_fVoiceTime <= 0.0f)) {
            TriggerAllTargets(this);
            KillManualAllAnimations();
            if (m_bDestroyAfterHint) {
                m_eState = HINTSTATE_Wait;
                m_fDestroyTimer = m_fDestroyDelay;
            } else {
                m_eState = HINTSTATE_Idle;
            }
            AddManualAnimation(m_iAnimIdle, 0.0f, 0.15f, 1.0f, 1.0f);
        }
    } else if (m_eState == HINTSTATE_Wait) {
        m_fDestroyTimer -= a_fDeltaTime;
        if (m_fDestroyTimer < 0.0f) {
            m_eState = HINTSTATE_Destroy;
            AddManualAnimation(m_iAnimDestroy, 0.0f, 0.15f, 1.0f, 1.0f);
        }
    } else if (m_eState == HINTSTATE_Destroy) {
        if (IsManualAnimationFinished(m_iAnimDestroy))
            Hide();
    }
    if (m_bHasNews == TTRUE && (GetFlags() & AEntityFlags::LOD_Mask) == AEntityFlags::LOD_High && ++m_iIconFrames > 120) {
        AEntityIconManager::ms_pSingleton->RemoveIcon(m_pIcon);
        m_pIcon = TNULL;
    }
    if (IsFlagged(AEntityFlags::FLAG_Visible))
        m_oShadow.Update(GetPosition(), GetCollisionObject(), IsFlagged(AEntityFlags::FLAG_Moved));
    ShowInteractIcon(m_bCanShowInteractIcon == TTRUE && (GetFlags() & AEntityFlags::LOD_Mask) == AEntityFlags::LOD_High && IsFlagged(AEntityFlags::FLAG_Visible));
    Unk7F134088();
}

void APropHint::SetVisible(TBOOL a_bVisible)
{
    AProp::SetVisible(a_bVisible);
    m_oShadow.SetVisible(a_bVisible);
}

void APropHint::OnLODChanging(TINT a_iLOD)
{
    AProp::OnLODChanging(a_iLOD);
    if (IsFlagged(AEntityFlags::FLAG_Visible) && m_bHasNews)
        ShowIcon(a_iLOD != AEntityFlags::LOD_High);
}

void APropHint::ShowIcon(TBOOL a_bShow)
{
    if (a_bShow) {
        m_iIconFrames = 0;
        if (!m_pIcon && m_iIconType != -1)
            m_pIcon = AEntityIconManager::ms_pSingleton->AddIcon(this, m_iIconType, 0);
    } else {
        AEntityIconManager::ms_pSingleton->RemoveIcon(m_pIcon);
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
            m_pInteractIcon = AUsePromptManager::ms_pSingleton->AddPicture(0);
            m_pInteractIcon->m_pOwner = this;
        }
    } else if (m_pInteractIcon) {
        AUsePromptManager::ms_pSingleton->RemovePicture(m_pInteractIcon);
        m_pInteractIcon = TNULL;
    }
}

void APropHint::TriggerAllTargets(ABaseEntity *a_pEntity)
{
    if (m_iQuestion < 0) {
        ATriggerUtil::TriggerAllTargets(a_pEntity);
    } else {
        g_oTheApp.SetPaused(1);
        AGameStateController::ms_pSingleton->PushState(new (g_apPoolBlocks[0]) AConfirmationState(T2Locale::ms_pSingleton->GetString(m_iQuestion), T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Yes),
                                                                           T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_No), &m_iAnswer, TTRUE));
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
