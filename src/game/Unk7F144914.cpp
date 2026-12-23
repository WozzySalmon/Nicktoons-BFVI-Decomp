#include <new>
#include "toshi/TObject.h"
#include "toshi/T2DList.h"
#include "toshi/TVector4.h"
#include "toshi/TColor.h"
#include "game/ABaseEntity.h"

class ABaseEntity;
class ALight;

extern void *lbl_801355BC;
extern TFLOAT powf(TFLOAT, TFLOAT) __asm__("fn_7F1E8288");
extern void fn_7F145084(void *, ALight *) __asm__("fn_7F145084");
extern void fn_7F1450E4(void *, void *) __asm__("fn_7F1450E4");
extern void fn_7F0C90EC(void *, TVector4 &, const char *) __asm__("fn_7F0C90EC");
extern void fn_7F0C90CC(void *, TBOOL *, const char *) __asm__("fn_7F0C90CC");
extern void fn_7F0C90AC(void *, TFLOAT *, const char *) __asm__("fn_7F0C90AC");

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
    virtual void Unk7F0C27F4();
    virtual void Unk7F0C23A4(TUnk7F069E78 *);
    virtual void Unk7F0C2970();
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

void ALight::Unk7F0C27F4()
{
    fn_7F145084(lbl_801355BC, this);
    TFLOAT fRadius = powf(m_fRadius * m_fRadius * (1.0f / 3.0f), 0.5f);
    TVector4 vec(fRadius, fRadius, fRadius, 1.0f);
    Unk7F0EE484(vec);
    Unk38();
}

void ALight::Unk7F0C23A4(TUnk7F069E78 *a_pBlock)
{
    ABaseEntity::Unk7F0C23A4(a_pBlock);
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

void ALight::Unk7F0C2970()
{
    T2DList<ALightNode>::Iterator it = m_oList.Begin();
    T2DList<ALightNode>::Iterator end = m_oList.End();
    while (it != end) {
        Unk37(it->m_pEntity);
        ++it;
    }
}
