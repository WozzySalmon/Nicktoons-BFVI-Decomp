// Unit 0x7F1344F4-0x7F134D3C: APropDecoration, something for the base camp that a player finds in a level.
#include <new>
#include "toshi/TMemory.h"
#include "game/ACharEntity.h"
#include "game/AEntityIOPacket.h"
#include "game/AProp.h"
#include "game/ASimpleVOManager.h"
#include "game/ACollisionObject.h"
#include "game/AGameEventManager.h"
#include "toshi/T2Locale.h"
#include "game/AGUIManager.h"
#include "game/AMessageBox.h"
#include "game/AUsePromptManager.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TString16.h"
#include "toshi/TString8.h"


class APropDecoration : public AProp {
    TDECLARE_CLASS();

public:
    APropDecoration();
    virtual ~APropDecoration();

    virtual void OnLODChanging(TINT a_iLOD);
    virtual void PostCreate();
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual TINT IsInteractable();

    // It is hidden in its level once it is found, and in the base camp until then.
    void UpdateVisibility(TBOOL a_bFound);
    void SetFound(TBOOL a_bFound);
    // Whether it can be aimed at.
    void SetTargetable(TBOOL a_bTargetable);
    // Tells which level has got something new, or that it has got everything.
    void ShowMessage();
    TFLOAT UnkStripped0() TSTRIPPED;
    // Removed by the linker; its -1.0f is left.
    TFLOAT UnkStripped() TSTRIPPED;

    static TINT ms_iEffect;

    TBOOL m_bFound;          // 0x140
    AUsePrompt *m_pTarget; // 0x144
};

TClass *APropDecoration::GetClass() const { return &ms_oClass; }
TObject *APropDecoration::CreateTObject() { return (TObject *)new APropDecoration(); }
TObject *APropDecoration::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropDecoration(); }
void APropDecoration::InitialiseClass() {}
void APropDecoration::DeinitialiseClass() {}
TClass APropDecoration::ms_oClass("APropDecoration", &AProp::ms_oClass, APropDecoration::CreateTObject, APropDecoration::CreateTObjectInPlace,
                       APropDecoration::InitialiseClass, APropDecoration::DeinitialiseClass, 0x10000,
                       sizeof(APropDecoration), 16);

TINT APropDecoration::ms_iEffect = -1;

APropDecoration::APropDecoration()
    : m_bFound(TFALSE), m_pTarget(TNULL)
{
}

APropDecoration::~APropDecoration() {}

TFLOAT APropDecoration::UnkStripped0() { return 0.0f; }

void APropDecoration::PostCreate()
{
    AProp::PostCreate();
    if (AGameEventManager::ms_pSingleton->IsSubQuestDone(m_pUnlockEvent->m_pBuffer))
        m_bFound = TTRUE;
    UpdateVisibility(m_bFound);
    ms_iEffect = TParticleSystem::s_pSingleton->GetEffectManager()->FindEffect("Chr_MagicPoof");
}

void APropDecoration::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    switch (a_rcPacket.m_iMessage) {
    case AEntityIOPacket::MESSAGE_Use:
        if (!m_bFound && (a_pCaller->GetFlags() & AEntityFlags::FLAG_Player) && !AGameEventManager::ms_pSingleton->IsInBaseCamp() && ((ACharEntity *)a_pCaller)->m_bHuman) {
            TParticleEffectManager *pManager = TParticleSystem::s_pSingleton->GetEffectManager();
            if (ms_iEffect >= 0) {
                TParticleEffectInstance *pEffect = pManager->StartEffect(pManager->GetEffect(ms_iEffect));
                if (pEffect) {
                    TMatrix44 oMatrix = TMatrix44::IDENTITY;
                    oMatrix.SetTranslation(GetPosition());
                    pEffect->SetTransform(oMatrix);
                }
            }
            m_bFound = TTRUE;
            DoLevelEvent();
            SetVisible(TFALSE);
            SetHash(0);
            AEntityIOPacket oPacket;
            oPacket.m_iMessage = AEntityIOPacket::MESSAGE_FoundDecoration;
            oPacket.m_pData = TNULL;
            a_pCaller->HandleEntityIO(this, oPacket);
            SetTargetable(TFALSE);
            ShowMessage();
            ASimpleVOManager::ms_pSingleton->Play(0x2FE);
            AGameEventManager::ms_pSingleton->SaveAndAutosave();
        }
        break;
    case AEntityIOPacket::MESSAGE_EventDone:
        SetFound(TTRUE);
        break;
    case AEntityIOPacket::MESSAGE_Reset:
        SetFound(TFALSE);
        break;
    }
}

void APropDecoration::UpdateVisibility(TBOOL a_bFound)
{
    if (AGameEventManager::ms_pSingleton->IsInBaseCamp()) {
        SetVisible(a_bFound);
        SetHash(a_bFound);
        if (!a_bFound)
            GetCollisionObject()->m_iGroups = 0;
    } else {
        a_bFound ^= TTRUE;
        SetVisible(a_bFound);
        SetHash(a_bFound);
    }
}

void APropDecoration::SetFound(TBOOL a_bFound)
{
    if (m_bFound != a_bFound) {
        m_bFound = a_bFound;
        UpdateVisibility(a_bFound);
        if (m_pTarget)
            SetTargetable(TFALSE);
    }
}

void APropDecoration::OnLODChanging(TINT a_iLOD)
{
    if (IsFlagged(AEntityFlags::FLAG_Visible) && !m_bFound) {
        if (a_iLOD == AEntityFlags::LOD_High)
            SetTargetable(TTRUE);
        else if ((GetFlags() & AEntityFlags::LOD_Mask) == AEntityFlags::LOD_High)
            SetTargetable(TFALSE);
    }
}

void APropDecoration::SetTargetable(TBOOL a_bTargetable)
{
    if (a_bTargetable) {
        m_pTarget = AUsePromptManager::ms_pSingleton->AddPicture(0);
        m_pTarget->m_pOwner = this;
    } else if (m_pTarget) {
        AUsePromptManager::ms_pSingleton->RemovePicture(m_pTarget);
        m_pTarget = TNULL;
    }
}

void APropDecoration::ShowMessage()
{
    AGameEventManager *pGame = AGameEventManager::ms_pSingleton;
    TINT iKind;
    TINT iLevel = pGame->FindBonusItem(m_pUnlockEvent->m_pBuffer, &iKind);
    if (iLevel != -1) {
        TBOOL bAll = TTRUE;
        for (TINT i = 0; i < 4; i++) {
            TBOOL bHas;
            pGame->GetBonusPicture(iLevel, i, &bHas);
            if (!bHas) {
                bAll = TFALSE;
                break;
            }
        }
        TINT iText = bAll == TTRUE ? 0x1A3 : 0x19B;
        iText += iLevel;
        TString16 strMessage(T2Locale::ms_pSingleton->GetString(iLevel * 4 + iKind + 0x17B));
        TString16 strLevel(T2Locale::ms_pSingleton->GetString(iText));
        strMessage.Concat(TString16(" "));
        strMessage.Concat(strLevel);
        AMessageBox::ms_pSingleton->ShowText(strMessage.GetString(), AGUIManager::ms_pSingleton->m_pData->m_fDecorationMessageTime);
    }
}

TFLOAT APropDecoration::UnkStripped() { return -1.0f; }

inline TINT APropDecoration::IsInteractable() { return !m_bFound; }
