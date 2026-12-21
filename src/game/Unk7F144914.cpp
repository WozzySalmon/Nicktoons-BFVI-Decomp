#include <new>
#include "toshi/TObject.h"
#include "toshi/T2DList.h"
#include "toshi/TVector4.h"
#include "toshi/TColor.h"

class ABaseEntity;
class ALight;

extern void *lbl_801355BC;
extern TFLOAT powf(TFLOAT, TFLOAT) __asm__("fn_7F1E8288");
extern void fn_7F145084(void *, ALight *) __asm__("fn_7F145084");
extern void fn_7F1450E4(void *, void *) __asm__("fn_7F1450E4");
extern void fn_7F0C90EC(void *, TVector4 &, const char *) __asm__("fn_7F0C90EC");
extern void fn_7F0C90CC(void *, TBOOL *, const char *) __asm__("fn_7F0C90CC");
extern void fn_7F0C90AC(void *, TFLOAT *, const char *) __asm__("fn_7F0C90AC");

class ABaseEntity : public TObject {
public:
    static TClass ms_oClass;

    ABaseEntity() __asm__("fn_7F0C1E34");
    virtual ~ABaseEntity();
    virtual void Unk3() __asm__("fn_7F0C210C");
    virtual void Unk4() __asm__("OnLODChanging__11ABaseEntityi");
    virtual void Unk5() __asm__("fn_7F0C211C");
    virtual void Unk6() __asm__("PostCreate__11ABaseEntity");
    virtual void Unk7() __asm__("Destroy__11ABaseEntity");
    virtual void Unk8() __asm__("OnDataLoad__11ABaseEntity");
    virtual void Unk9(void *) __asm__("fn_7F0C23A4");
    virtual void Unk10() __asm__("fn_7F0C27FC");
    virtual void Unk11() __asm__("fn_7F0C2808");
    virtual void Unk12() __asm__("fn_7F0C2838");
    virtual void Unk13() __asm__("fn_7F0C2870");
    virtual void Unk14() __asm__("fn_7F0C289C");
    virtual void Unk15() __asm__("GetModelComponent__11ABaseEntity");
    virtual void Unk16() __asm__("Unk7F0C2920__11ABaseEntity");
    virtual void Unk17() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual void Unk18() __asm__("Unk7F0C2930__11ABaseEntity");
    virtual void Unk19() __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void Unk20() __asm__("fn_7F0C293C");
    virtual void Unk21() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk22() __asm__("PreRenderUpdate__11ABaseEntity");
    virtual void Unk23() __asm__("Unk7F0C2974__11ABaseEntity");
    virtual void Unk24() __asm__("fn_7F0C297C");
    virtual void Unk25() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void Unk26(TVector4) __asm__("fn_7F0C2284");
    virtual void Unk27() __asm__("fn_7F0C29C4");
    virtual void Unk28() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void Unk29() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void Unk30() __asm__("fn_7F0C29A0");
    virtual void Unk31() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void Unk32() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual void Unk33() __asm__("fn_7F0C22DC");
    virtual void Unk34() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void Unk35() __asm__("OnEnterState__11ABaseEntityi");

    TUINT8 m_aUnk[0x8c];
};

class ALightNode;
typedef T2DList<ALightNode> TLightList;

class ALightNode : public TLightList::Node {
public:
    ABaseEntity *m_pEntity; // 0x8
};

class ALight : public ABaseEntity {
public:
    TDECLARE_CLASS();

    ALight();
    virtual ~ALight();
    virtual void Unk6();
    virtual void Unk9(void *);
    virtual void Unk22();
    virtual void Unk36() __asm__("fn_7F144BC4");
    virtual void Unk37(ABaseEntity *) = 0;
    virtual void Unk38() = 0;

    TUINT32 m_uiColour; // 0x90
    TUINT32 m_uiFlags;  // 0x94
    TFLOAT m_fRadius;   // 0x98
    T2DList<ALightNode> m_oList; // 0x9c
    TUINT8 m_aUnkA4[0xc];
};

TDEFINE_CLASS_NORUNTIME(ALight, ABaseEntity, 0x0, 1);

ALight::ALight()
    : m_uiColour(0xff000000), m_uiFlags(1), m_fRadius(-1.0f)
{
}

ALight::~ALight()
{
    void *pManager = lbl_801355BC;
    while (!m_oList.IsEmpty()) {
        ALightNode *pNode = m_oList.PopBack();
        fn_7F1450E4(pManager, pNode);
    }
}

void ALight::Unk6()
{
    fn_7F145084(lbl_801355BC, this);
    TFLOAT fRadius = powf(m_fRadius * m_fRadius * (1.0f / 3.0f), 0.5f);
    TVector4 vec(fRadius, fRadius, fRadius, 1.0f);
    Unk26(vec);
    Unk38();
}

void ALight::Unk9(void *a_pBlock)
{
    ABaseEntity::Unk9(a_pBlock);
    TVector4 vec;
    fn_7F0C90EC(a_pBlock, vec, "Colour");
    m_uiColour = ((TUINT32)(TUINT8)(vec.x * 255.0f) << 24) |
                 ((TUINT32)(TUINT8)(vec.y * 255.0f) << 16) |
                 ((TUINT32)(TUINT8)(vec.z * 255.0f) << 8);
    TBOOL bOn;
    fn_7F0C90CC(a_pBlock, &bOn, "On");
    if (bOn) {
        m_uiFlags |= 1;
    } else {
        m_uiFlags &= ~1;
    }
    fn_7F0C90AC(a_pBlock, &m_fRadius, "Radius");
}

void ALight::Unk22()
{
    T2DList<ALightNode>::Iterator it = m_oList.Begin();
    T2DList<ALightNode>::Iterator end = m_oList.End();
    while (it != end) {
        Unk37(it->m_pEntity);
        ++it;
    }
}
