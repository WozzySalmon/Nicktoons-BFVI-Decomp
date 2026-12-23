// Registers class AGreatCarapace.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"

#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"
#include "game/AEntityIOPacket.h"

class AVisibleEntity;
class TUnkCarapacePart;

class AVisibleEntity : public TObject {
public:
    static TClass ms_oClass;
    virtual ~AVisibleEntity();
    virtual void Unk7F0CC0A4(TFLOAT a_fUnk) __asm__("fn_7F0CC0A4");
    virtual void Unk7F0CC204(TINT a_iUnk) __asm__("fn_7F0CC204");
    virtual void Unk7F0CBEE0() __asm__("fn_7F0CBEE0");
    virtual void PostCreate() __asm__("PostCreate__11ABaseEntity");
    virtual void Destroy() __asm__("Destroy__11ABaseEntity");
    virtual void OnDataLoad() __asm__("OnDataLoad__11ABaseEntity");
    virtual void ProcessParams(void *a_pArg) __asm__("fn_7F0C23A4");
    virtual void GetAnimationSpeed() __asm__("fn_7F0C27FC");
    virtual void Unk7F0CC2B0(TBOOL a_bFlag) __asm__("fn_7F0CC2B0");
    virtual void SetPosition(const TVector4 &a_rcVec) __asm__("fn_7F0C2838");
    virtual void SetFacing() __asm__("fn_7F0C2870");
    virtual void SetMatrix(const class TMatrix44 &a_rcMatrix) __asm__("fn_7F0C289C");
    virtual void Unk7F0CC3F0() __asm__("fn_7F0CC3F0");
    virtual void Unk7F0CC3F8() __asm__("fn_7F0CC3F8");
    virtual void GetPathfinding() __asm__("GetPathfinding__11ABaseEntity");
    virtual void Unk7F0CC400() __asm__("fn_7F0CC400");
    virtual void Unk7F0C2938(void *a_pCaller, const AEntityIOPacket &a_rPacket) __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
};

class TUnkCarapacePart {
public:
    TUINT8 m_aUnk00[0x10];
    TVector4 m_vUnk10;
    TVector4 m_vUnk20;
    TUINT8 m_aUnk30[0x50];
    TUINT32 m_uiFlags80;
    TUINT8 m_aUnk84[0x8C - 0x84];
    TINT m_iUnk8C;
};

class AGreatCarapace : public AVisibleEntity {
    TDECLARE_CLASS();

public:
    struct TStage {
        union {
            TUINT32 m_iUnk0;
            AVisibleEntity *m_pEntity;
        };
        TFLOAT m_fUnk4;
        TFLOAT m_fUnk8;
        TUINT8 m_aUnkC[0x10 - 0xC];
        TUINT32 m_uiFlags10;
        TUINT8 m_aUnk14[0xE0 - 0x14];
        TUINT32 m_uiFlagsE0;
        TUINT8 m_aUnkE4[0x1B0 - 0xE4];
        TUINT32 m_uiFlags1B0;
        TUINT8 m_aUnk1B4[0x280 - 0x1B4];
    };

    AGreatCarapace() __asm__("fn_7F0E9064");
    ~AGreatCarapace();

    TUINT8 m_aUnk04[0x10 - 0x04];
    TUINT8 m_aUnk10[0x10];
    TVector4 m_vUnk20;
    TUINT8 m_aUnk30[0x10];
    TVector4 m_vUnk40;
    TVector4 m_vUnk50;
    TUINT8 m_aUnk60[0x8];
    TFLOAT m_fUnk68;
    TUINT8 m_aUnk6C[0x4];
    TUINT32 *m_pUnk70;
    TUINT8 m_aUnk74[0x134 - 0x74];
    TINT m_iUnk134;
    TUINT8 m_aUnk138[0x194 - 0x138];
    TUnkCarapacePart *m_pUnk194;
    TUINT8 m_aUnk198[0x6B0 - 0x198];
    TStage m_aStages[7];
    TUINT8 m_aUnk1830[0x1880 - 0x1830];
    TUINT8 m_aUnk1880[0x1A80 - 0x1880];

    TUnkCarapacePart *Unk7F0ECEE8();
    const TCHAR *Unk7F0ECEF0();
    void Unk7F0EA6F0();
    void Unk7F0ECC64();
    TBOOL Unk7F0EC328();
    TBOOL Unk7F0EC364();
    TStage *Unk7F0EC6D0();
    TBOOL Unk7F0EC700(TINT a_iUnk);
    void Unk7F0EB68C(void *a_pCaller, AEntityIOPacket *a_pPacket);
    void Unk7F0EC67C(TStage *a_pStage);
    void Unk7F0EC19C() __asm__("fn_7F0EC19C");
};

extern const TCHAR *lbl_80135574;

TMatrix44 lbl_800CD9B0(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 lbl_800CD9F0(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 lbl_800CDA30(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 lbl_800CDA70(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);

TClass *AGreatCarapace::GetClass() const { return &ms_oClass; }
TObject *AGreatCarapace::CreateTObject() { return (TObject *)new AGreatCarapace(); }
TObject *AGreatCarapace::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGreatCarapace(); }
void AGreatCarapace::InitialiseClass() {}
void AGreatCarapace::DeinitialiseClass() {}
TClass AGreatCarapace::ms_oClass("AGreatCarapace", &AVisibleEntity::ms_oClass, AGreatCarapace::CreateTObject, AGreatCarapace::CreateTObjectInPlace,
                       AGreatCarapace::InitialiseClass, AGreatCarapace::DeinitialiseClass, 0x10000,
                       sizeof(AGreatCarapace), 16);

TVector4 lbl_800CDAE0[5] = {
    TVector4(60.5f, 2.7f, -18.0f, 1.0f),
    TVector4(59.5f, 2.7f, -7.0f, 1.0f),
    TVector4(59.0f, 2.7f, -11.0f, 1.0f),
    TVector4(59.5f, 2.7f, -15.0f, 1.0f),
    TVector4(60.5f, 2.7f, -4.0f, 1.0f),
};

TUnkCarapacePart *AGreatCarapace::Unk7F0ECEE8() { return m_pUnk194; }
const TCHAR *AGreatCarapace::Unk7F0ECEF0() { return lbl_80135574; }

void AGreatCarapace::Unk7F0EB68C(void *a_pCaller, AEntityIOPacket *a_pPacket)
{
    TINT iUnk = a_pPacket->m_iUnk0;
    if (iUnk == 0xA) {
        Unk7F0EC19C();
    } else if (iUnk == 1) {
        Unk7F0CC2B0(TTRUE);
        m_iUnk134 = iUnk;
    }
}

void AGreatCarapace::Unk7F0EC67C(TStage *a_pStage)
{
    AEntityIOPacket oPacket;
    oPacket.m_iUnk0 = 6;
    oPacket.m_pUnk4 = &m_aUnk1880[0];
    a_pStage->m_pEntity->Unk7F0C2938(this, oPacket);
}
void AGreatCarapace::Unk7F0EA6F0() {}
void AGreatCarapace::Unk7F0ECC64() {}

TBOOL AGreatCarapace::Unk7F0EC328()
{
    for (TINT i = 0; i < 7; i++) {
        if (m_aStages[i].m_fUnk4 <= 0.0f)
            continue;
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AGreatCarapace::Unk7F0EC364()
{
    for (TINT i = 0; i < 7; i++) {
        if ((m_aStages[i].m_uiFlags10 & 1) == 0 ||
            (m_aStages[i].m_uiFlagsE0 & 1) == 0 ||
            (m_aStages[i].m_uiFlags1B0 & 1) == 0)
            return TTRUE;
    }
    return TFALSE;
}

AGreatCarapace::TStage *AGreatCarapace::Unk7F0EC6D0()
{
    for (TINT i = 0; i < 7; i++) {
        if (m_aStages[i].m_iUnk0 == 0)
            return &m_aStages[i];
    }
    return TNULL;
}

TBOOL AGreatCarapace::Unk7F0EC700(TINT a_iUnk)
{
    for (TINT i = 0; i < 7; i++) {
        if ((TINT)m_aStages[i].m_iUnk0 == a_iUnk)
            return TTRUE;
    }
    return TFALSE;
}
