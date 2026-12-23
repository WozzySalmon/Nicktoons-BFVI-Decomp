// Unit 0x7F1344F4-0x7F134D3C: APropDecoration, something for the base camp that a player finds in a level.
#include <new>
#include "toshi/TMemory.h"
#include "game/ACharEntity.h"
#include "game/AEntityIOPacket.h"
#include "game/AProp.h"
#include "game/ASimpleVOManager.h"
#include "game/TUnk7F082750.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk80135224.h"
#include "game/TUnk80135248.h"
#include "game/TUnk80135250.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TString16.h"
#include "toshi/TString8.h"

extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");

class APropDecoration : public AProp {
    TDECLARE_CLASS();

public:
    APropDecoration() __asm__("fn_7F134564");
    virtual ~APropDecoration();

    virtual void OnLODChanging(TINT a_iLOD) __asm__("fn_7F1349F4");
    virtual void PostCreate() __asm__("fn_7F1345F0");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F134660");
    virtual TINT Unk7F0C2990() __asm__("fn_7F134CD4");

    // It is hidden in its level once it is found, and in the base camp until then.
    void UpdateVisibility(TBOOL a_bFound) __asm__("fn_7F1348E4");
    void SetFound(TBOOL a_bFound) __asm__("fn_7F13499C");
    // Whether it can be aimed at.
    void SetTargetable(TBOOL a_bTargetable) __asm__("fn_7F134A64");
    // Tells which level has got something new, or that it has got everything.
    void ShowMessage() __asm__("fn_7F134AC4");
    TFLOAT UnkStripped0() TSTRIPPED;
    // Removed by the linker; its -1.0f is left.
    TFLOAT UnkStripped() TSTRIPPED;

    static TINT ms_iEffect __asm__("lbl_801355A4");

    TBOOL m_bFound;          // 0x140
    TUnk7F07A63C *m_pTarget; // 0x144
};

TClass *APropDecoration::GetClass() const { return &ms_oClass; }
TObject *APropDecoration::CreateTObject() { return (TObject *)new APropDecoration(); }
TObject *APropDecoration::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropDecoration(); }
void APropDecoration::InitialiseClass() {}
void APropDecoration::DeinitialiseClass() {}
TClass APropDecoration::ms_oClass("APropDecoration", &AProp::ms_oClass, APropDecoration::CreateTObject, APropDecoration::CreateTObjectInPlace,
                       APropDecoration::InitialiseClass, APropDecoration::DeinitialiseClass, 0x10000,
                       sizeof(APropDecoration), 16);

TINT APropDecoration::ms_iEffect;

APropDecoration::APropDecoration()
    : m_bFound(TFALSE), m_pTarget(TNULL)
{
}

APropDecoration::~APropDecoration() {}

TFLOAT APropDecoration::UnkStripped0() { return 0.0f; }

void APropDecoration::PostCreate()
{
    AProp::PostCreate();
    if (lbl_801352C8->Unk7F08AE44(m_pUnk74->m_pBuffer))
        m_bFound = TTRUE;
    UpdateVisibility(m_bFound);
    ms_iEffect = TParticleSystem::s_pSingleton->GetEffectManager()->FindEffect("Chr_MagicPoof");
}

void APropDecoration::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    switch (a_rcPacket.m_iUnk0) {
    case 2:
        if (!m_bFound && (a_pCaller->GetFlags() & 0x10) && !lbl_801352C8->Unk7F089E9C() && ((ACharEntity *)a_pCaller)->m_iUnk120) {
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
            Unk7F0C22DC();
            SetVisible(TFALSE);
            Unk7F0C2134(0);
            AEntityIOPacket oPacket;
            oPacket.m_iUnk0 = 34;
            oPacket.m_pUnk4 = TNULL;
            a_pCaller->HandleEntityIO(this, oPacket);
            SetTargetable(TFALSE);
            ShowMessage();
            ASimpleVOManager::ms_pSingleton->Play(0x2FE);
            lbl_801352C8->Unk7F08AA40();
        }
        break;
    case 9:
        SetFound(TTRUE);
        break;
    case 10:
        SetFound(TFALSE);
        break;
    }
}

void APropDecoration::UpdateVisibility(TBOOL a_bFound)
{
    if (lbl_801352C8->Unk7F089E9C()) {
        SetVisible(a_bFound);
        Unk7F0C2134(a_bFound);
        if (!a_bFound)
            GetCollisionObject()->m_iUnk8C = 0;
    } else {
        a_bFound ^= TTRUE;
        SetVisible(a_bFound);
        Unk7F0C2134(a_bFound);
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
    if (IsFlagged(0x4) && !m_bFound) {
        if (a_iLOD == 0x800)
            SetTargetable(TTRUE);
        else if ((GetFlags() & 0xE00) == 0x800)
            SetTargetable(TFALSE);
    }
}

void APropDecoration::SetTargetable(TBOOL a_bTargetable)
{
    if (a_bTargetable) {
        m_pTarget = lbl_80135250->Unk7F07A63C(0);
        m_pTarget->m_pOwner = this;
    } else if (m_pTarget) {
        lbl_80135250->Unk7F07A6D0(m_pTarget);
        m_pTarget = TNULL;
    }
}

void APropDecoration::ShowMessage()
{
    TUnk7F086C1C *pGame = lbl_801352C8;
    TINT iKind;
    TINT iLevel = pGame->Unk7F08B878(m_pUnk74->m_pBuffer, &iKind);
    if (iLevel != -1) {
        TBOOL bAll = TTRUE;
        for (TINT i = 0; i < 4; i++) {
            TBOOL bHas;
            pGame->Unk7F08B984(iLevel, i, &bHas);
            if (!bHas) {
                bAll = TFALSE;
                break;
            }
        }
        TINT iText = bAll == TTRUE ? 0x1A3 : 0x19B;
        iText += iLevel;
        TString16 strMessage((const TWCHAR *)lbl_80135774->Unk7F18ECE0(iLevel * 4 + iKind + 0x17B));
        TString16 strLevel((const TWCHAR *)lbl_80135774->Unk7F18ECE0(iText));
        strMessage.Concat(TString16(" "));
        strMessage.Concat(strLevel);
        lbl_80135248->Unk7F0766BC(strMessage.GetString(), lbl_80135224->m_pUnk58->m_fUnk894);
    }
}

TFLOAT APropDecoration::UnkStripped() { return -1.0f; }

inline TINT APropDecoration::Unk7F0C2990() { return !m_bFound; }
