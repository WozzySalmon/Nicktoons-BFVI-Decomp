#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/AInvisibleEntity.h"
#include "game/TUnk7F0CFlags.h"

class TUnk7F069E78 {
public:
    void Unk7F0C8EF8(TINT *a_pOut, const TCHAR *a_szName) __asm__("Unk7F0C8EF8__12TUnk7F069E78PiPCc");
    void Unk7F0C8D90(TINT *a_pOut, const TCHAR *a_szName) __asm__("Unk7F0C8D90__12TUnk7F069E78PiPCc");
};

struct TUnk7F0C9A40Target {
    TUINT8 m_aUnk00[0x8c];
    TINT m_iUnk8C;
};

class TUnk7F0CVolumeEntity {
public:
    TUINT8 m_aUnk00[0x40];
    TVector4 m_vUnk40;
};

struct TUnk7F0CVolumeEventData {
    TVector4 m_vUnk00;
    TVector4 m_vUnk10;
};

struct TUnk7F0CVolumeEvent {
    TINT m_iType;
    TUnk7F0CVolumeEventData *m_pData;
};

struct TUnk7F0CVolumePayload {
    TINT m_iUnk00;
    TINT m_aUnk04[3];
    TVector4 m_vUnk10;
    TINT m_iUnk20;
    TINT m_iUnk24;
    TINT m_aUnk28[2];
    TVector4 m_vUnk30;
    TINT m_iUnk40;
    TUINT8 m_aUnk44[0x0c];
};

extern "C" {
    extern TVector4 lbl_800CFFF0 __asm__("_8TVector4.VEC_ZERO");
    extern TFLOAT lbl_80136C44;
}

void VectorNormaliseXZ(TVector4 *a_pVec) __asm__("NormaliseXZ__8TVector4");
void VectorMultiply(TVector4 *a_pOut, const TVector4 *a_pVec, TFLOAT a_fScalar) __asm__("Multiply__8TVector4RC8TVector4f");
TUnk7F0CVolumePayload fn_7F1636E4(TINT a_iUnk, TUnk7F0CVolumeEventData *a_pData, TINT a_iDamage,
                                 TINT a_iRecoil, const TVector4 &a_rcDirection, TINT a_iLast) __asm__("fn_7F1636E4");

inline TVector4 ScaleVector(const TVector4 &a_rcVec, TFLOAT a_fScalar)
{
    TVector4 vResult;
    VectorMultiply(&vResult, &a_rcVec, a_fScalar);
    return vResult;
}

class APropVolume : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    APropVolume() __asm__("fn_7F12C740");
    virtual ~APropVolume();

    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProps) __asm__("fn_7F12C7DC");
    virtual void Unk7F0C2938(AInvisibleEntity *a_pSender, TUnk7F0CVolumeEvent *a_pEvent) __asm__("fn_7F12C9D0");
    virtual TVector4 Unk7F0C293C(void *a_pUnk, TUnk7F0CVolumeEntity *a_pEntity) __asm__("fn_7F12C8D0");

    TINT m_iUnkA0; // 0xa0
    TINT m_iUnkA4; // 0xa4
    TINT m_iUnkA8; // 0xa8
    TINT m_iUnkAC; // 0xac
    TINT m_iUnkB0; // 0xb0
    TINT m_iUnkB4; // 0xb4
    TINT m_iUnkB8; // 0xb8
    TUINT8 m_aUnkBC[4]; // 0xbc..0xbf
};

TClass *APropVolume::GetClass() const { return &ms_oClass; }
TObject *APropVolume::CreateTObject() { return (TObject *)new APropVolume(); }
TObject *APropVolume::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropVolume(); }
void APropVolume::InitialiseClass() {}
void APropVolume::DeinitialiseClass() {}
TClass APropVolume::ms_oClass("APropVolume", &AInvisibleEntity::ms_oClass, APropVolume::CreateTObject, APropVolume::CreateTObjectInPlace,
                       APropVolume::InitialiseClass, APropVolume::DeinitialiseClass, 0x10000,
                       sizeof(APropVolume), 16);

APropVolume::APropVolume()
{
    m_iUnkA0 = 0;
    m_iUnkA4 = 0;
    m_iUnkA8 = 0;
    m_iUnkAC = 0;
    m_iUnkB0 = 0;
    m_iUnkB4 = 0;
    m_iUnkB8 = 0;
    m_pUnk70->m_uFlags |= 0x4000;
}

APropVolume::~APropVolume() {}

void APropVolume::Unk7F0C23A4(TUnk7F069E78 *a_pProps)
{
    AInvisibleEntity::Unk7F0C23A4(a_pProps);
    a_pProps->Unk7F0C8EF8(&m_iUnkA0, "SwitchBlockOnTriggered");
    a_pProps->Unk7F0C8EF8(&m_iUnkA4, "SwitchAttackOnTriggered");
    a_pProps->Unk7F0C8EF8(&m_iUnkA8, "Block");
    a_pProps->Unk7F0C8EF8(&m_iUnkAC, "Attack");
    if (m_iUnkA8 == 1 || m_iUnkAC == 1) {
        Unk7F0C9A40()->m_iUnk8C = -1;
    }
    a_pProps->Unk7F0C8D90(&m_iUnkB0, "Damage");
    a_pProps->Unk7F0C8D90(&m_iUnkB4, "Recoil");
    a_pProps->Unk7F0C8EF8(&m_iUnkB8, "AffectEnemies");
}

TVector4 APropVolume::Unk7F0C293C(void *a_pUnk, TUnk7F0CVolumeEntity *a_pEntity)
{
    if (m_iUnkAC == 1) {
        TVector4 vDirection(a_pEntity->m_vUnk40.x - m_vUnk40.x,
                            a_pEntity->m_vUnk40.y - m_vUnk40.y,
                            a_pEntity->m_vUnk40.z - m_vUnk40.z,
                            a_pEntity->m_vUnk40.w);
        VectorNormaliseXZ(&vDirection);
        return ScaleVector(vDirection, 4.5f);
    }
    return lbl_800CFFF0;
}

void APropVolume::Unk7F0C2938(AInvisibleEntity *a_pSender, TUnk7F0CVolumeEvent *a_pEvent)
{
    if (a_pEvent->m_iType == 3) {
        TUnk7F0CVolumeEventData *pData = a_pEvent->m_pData;
        if (m_iUnkAC == 0) {
            return;
        }
        TUINT32 uiFlags = a_pSender->m_pUnk70->m_uFlags;
        if ((uiFlags & 0x10) == 0) {
            if (m_iUnkB8 == 0) {
                return;
            }
            TBOOL bAttack = TTRUE;
            if ((uiFlags & 0x20) == 0) {
                bAttack = TFALSE;
            }
            if (bAttack == 0) {
                return;
            }
        }
        TVector4 vDirection;
        if (!(-pData->m_vUnk10.y >= lbl_80136C44)) {
            vDirection = pData->m_vUnk10;
        } else {
            vDirection = pData->m_vUnk00 - m_vUnk40;
        }
        VectorNormaliseXZ(&vDirection);
        TUnk7F0CVolumePayload payload = fn_7F1636E4(0, pData, m_iUnkB0, m_iUnkB4, vDirection, 0);
        TUnk7F0CVolumeEvent event;
        event.m_iType = 7;
        event.m_pData = (TUnk7F0CVolumeEventData *)&payload;
        a_pSender->Unk7F0C2938(this, &event);
    } else if (a_pEvent->m_iType == 1) {
        if (m_iUnkA4 != 0) {
            m_iUnkAC ^= 1;
        }
        if (m_iUnkA0 != 0) {
            m_iUnkA8 ^= 1;
        }
        TINT iUnkAC = m_iUnkAC;
        if (m_iUnkA8 != 0 || iUnkAC != 0) {
            Unk7F0C9A40()->m_iUnk8C = -1;
        } else {
            Unk7F0C9A40()->m_iUnk8C = iUnkAC;
        }
    }
}
