#ifndef GAME_APROPCATAPULT_H
#define GAME_APROPCATAPULT_H

#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "game/AProp.h"
#include "game/AFXCompositionInstance.h"
#include "game/TUnk7F18DC14.h"

class AModelInstance;

// The defaults of a catapult's properties (AVisibleEntity::m_pUnk78's data).
struct APropCatapultData {
    TUINT8 m_aUnk00[0x4];
    TFLOAT m_fHorizontalRange; // 0x4
    TUINT8 m_aUnk08[0x4];
    TFLOAT m_fHorizontalSpeed; // 0xC
    TUINT8 m_aUnk10[0x4];
    TFLOAT m_fVerticalSpeed;   // 0x14
    TUINT8 m_aUnk18[0x18];
    TFLOAT m_fGravity;         // 0x30
    TFLOAT m_fCollisionRadius; // 0x34
    TFLOAT m_fReloadSpeed;     // 0x38
    TUINT8 m_aUnk3C[0x8];
    TFLOAT m_fVerticalRangeMax; // 0x44
    TFLOAT m_fVerticalRangeMin; // 0x48
    TFLOAT m_fFireSpeed;       // 0x4C
};

inline APropCatapultData *CatapultData(const AVisibleEntity *a_pCatapult) { return (APropCatapultData *)a_pCatapult->m_pUnk78->m_pUnk14; }

// A catapult a player can climb into, aim and fire (0x370 bytes).
class APropCatapult : public AProp {
    TDECLARE_CLASS();

public:
    APropCatapult() __asm__("fn_7F11C8F8");
    virtual ~APropCatapult();

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime) __asm__("fn_7F11D220");
    virtual void Unk7F0C27F4() __asm__("fn_7F11CF7C");
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties) __asm__("fn_7F11CB54");
    virtual void Unk7F0C2808(TBOOL a_bFlag) __asm__("fn_7F11D3C0");
    virtual void Unk7F0C2838(const TVector4 &a_rcVec) __asm__("fn_7F11D384");
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket) __asm__("fn_7F11D94C");
    virtual TVector4 Unk7F0C293C(void *a_pUnk, ABaseEntity *a_pEntity) __asm__("fn_7F11DFFC");
    virtual void Unk7F0C2970() __asm__("fn_7F11D89C");
    virtual TBOOL Unk7F0C2990() { return TTRUE; }
    virtual void Unk7F11DD1C() __asm__("fn_7F11DD1C");
    virtual TFLOAT Unk7F11E84C() { return CatapultData(this)->m_fHorizontalRange; }
    virtual TFLOAT Unk7F11E85C() { return CatapultData(this)->m_fHorizontalSpeed; }
    virtual TFLOAT Unk7F11E86C() { return CatapultData(this)->m_fVerticalSpeed; }
    virtual TFLOAT Unk7F11E87C() { return CatapultData(this)->m_fVerticalRangeMin; }
    virtual TFLOAT Unk7F11E88C() { return CatapultData(this)->m_fVerticalRangeMax; }
    virtual TFLOAT Unk7F11E89C() { return CatapultData(this)->m_fFireSpeed; }
    virtual TFLOAT Unk7F11E8AC() { return CatapultData(this)->m_fGravity; }
    virtual TFLOAT Unk7F11E8BC() { return CatapultData(this)->m_fCollisionRadius; }
    virtual TFLOAT Unk7F11E8CC() { return CatapultData(this)->m_fReloadSpeed; }
    virtual const TCHAR *Unk7F11E8DC() { return "ALL_coconuke.trb"; } // its string is in every file with this class
    virtual void Unk7F11D64C(TFLOAT a_fDeltaTime) __asm__("fn_7F11D64C");
    virtual void Fire() __asm__("fn_7F11DBA8");
    virtual void Unk7F11D1F4() __asm__("fn_7F11D1F4");

    TMatrix44 m_oUnk140;            // 0x140
    TFLOAT m_fHorizontalRange;      // 0x180
    TFLOAT m_fHorizontalSpeed;      // 0x184
    TFLOAT m_fVerticalSpeed;        // 0x188
    TFLOAT m_fVerticalRangeMin;     // 0x18C
    TFLOAT m_fVerticalRangeMax;     // 0x190
    TFLOAT m_fGravity;              // 0x194
    TFLOAT m_fCollisionRadius;      // 0x198
    TINT m_iPlayerNode;             // 0x19C
    TINT m_iCoconukeNode;           // 0x1A0
    AModelInstance *m_pBaseModel;   // 0x1A4
    AModelInstance *m_pAmmoModel;   // 0x1A8
    AModelInstance *m_apModels[3];  // 0x1AC
    TINT m_aiNodes[3];              // 0x1B8
    TINT m_iUnk1C4;                 // 0x1C4
    TINT m_iUnk1C8;                 // 0x1C8
    TUINT8 m_aUnk1CC[0x4];
    AFXCompositionInstance m_oEffect;         // 0x1D0
    TObject *m_pUnk2A0;             // 0x2A0: the player in it
    TINT m_iUnk2A4;                 // 0x2A4
    TINT m_iUnk2A8;                 // 0x2A8
    TUINT8 m_aUnk2AC[0x4];
    TFLOAT m_fUnk2B0;               // 0x2B0
    TFLOAT m_fUnk2B4;               // 0x2B4
    TFLOAT m_fUnk2B8;               // 0x2B8
    TFLOAT m_fUnk2BC;               // 0x2BC
    TFLOAT m_fUnk2C0;               // 0x2C0
    TFLOAT m_fFireSpeed;            // 0x2C4
    TFLOAT m_fUnk2C8;               // 0x2C8
    TFLOAT m_fReloadSpeed;          // 0x2CC
    TVector4 m_vUnk2D0;             // 0x2D0
    TVector4 m_vUnk2E0;             // 0x2E0
    TUnk7F18DC14 m_oUnk2F0;         // 0x2F0
    TINT m_iUnk368;                 // 0x368
    TINT m_iUnk36C;                 // 0x36C
};

#endif
