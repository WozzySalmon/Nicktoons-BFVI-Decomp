// Unit 0x7F144914-0x7F144F04: ALight, the base of the lights.
#include <new>
#include "toshi/TColor.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/ABaseEntity.h"
#include "game/ALight.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F0CFlags.h"

TFLOAT powf(TFLOAT a_fX, TFLOAT a_fY) __asm__("fn_7F1E8288");
void fn_7F0C90EC(void *, TVector4 &, const char *) __asm__("fn_7F0C90EC");
void fn_7F0C90CC(void *, TBOOL *, const char *) __asm__("fn_7F0C90CC");
void fn_7F0C90AC(void *, TFLOAT *, const char *) __asm__("fn_7F0C90AC");

struct TUnk7F0C4B38Result {
    ABaseEntity *m_pEntity;
    TFLOAT m_fUnk04;
};

// Which entities the search takes (its code is in game/Unk7F0C4B38.cpp).
class TUnk7F0C726C {
public:
    TUnk7F0C726C() {}
    virtual TBOOL Unk1(ABaseEntity *a_pEntity) __asm__("fn_7F0C726C");
};

class TUnk80135530 {
public:
    TUnk7F0C4B38Result *Unk7F0C6D70(const TVector4 &a_rcPosition, TUINT32 *a_puiCount, TFLOAT a_fRadius, void *a_pFilter,
                                    TINT a_iUnk1, TINT a_iMax, TINT a_iUnk2, TINT a_iUnk3) __asm__("fn_7F0C6D70");
};

extern TUnk80135530 *lbl_80135530 __asm__("lbl_80135530");

TDEFINE_CLASS_NORUNTIME(ALight, ABaseEntity, 0x0, 1);

ALight::ALight()
    : m_uiColour(0xff000000), m_uiFlags(1), m_fRadius(-1.0f)
{
}

ALight::~ALight()
{
    TUnk7F144F04 *pManager = lbl_801355BC;
    while (!m_oList.IsEmpty()) {
        ALightNode *pNode = m_oList.PopBack();
        pManager->FreeNode(pNode);
    }
}

void ALight::Unk7F0C27F4()
{
    lbl_801355BC->AddLight(this);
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

// Lights the entities around the light: gives back the old list, then
// searches again if the light is in a visible part of the level.
void ALight::Unk36()
{
    TUnk7F144F04 *pManager = lbl_801355BC;
    ALightNode *pNode;
    while (!m_oList.IsEmpty()) {
        pNode = m_oList.PopBack();
        AModelInstance *pModel = ((TUnkModelComponent *)pNode->m_pEntity->Unk7F0C2918())->m_pModel;
        pModel->Unk7F026FA8(TFALSE);
        pModel->Unk7F027010(TFALSE);
        pManager->FreeNode(pNode);
    }
    TUINT32 uiArea = ((TUnk7F0CFlags *)m_pFlags)->m_uFlags & 0xE00;
    if (uiArea == 0x800 || uiArea == 0x400) {
        TUINT32 uiCount;
        TUnk7F0C726C oFilter;
        TUnk7F0C4B38Result *pResults = lbl_80135530->Unk7F0C6D70(m_oMatrix.GetTranslation(), &uiCount, m_fUnk68, &oFilter, 1, 500, 0, 1);
        for (TUINT32 i = 0; i < uiCount; i++) {
            ABaseEntity *pEntity = pResults[i].m_pEntity;
            pNode = pManager->AllocNode();
            if (pNode == TNULL)
                break;
            pNode->m_pEntity = pEntity;
            m_oList.PushBack(pNode);
        }
    }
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
