// Unit 0x7F0CBD78-0x7F0CC468: AVisibleEntity, an entity with a model.
#include <new>
#include "game/AModelInstance.h"
#include "game/AVisibleEntity.h"
#include "toshi/TString8.h"

// What an entity's type is made of; its name is at 0x8.
struct TUnk7F0CBF2CType {
    TUINT8 m_aUnk00[0x8];
    TString8 m_strName; // 0x8
};

// The object at lbl_80135120, which has the entity types' animations.
class TUnk80135120 {
public:
    void *Unk7F024D3C(const TCHAR *a_szType, TModelSub44 *a_pUnk) __asm__("fn_7F024D3C");
};

extern TUnk80135120 *lbl_80135120 __asm__("lbl_80135120");

TDEFINE_CLASS_NORUNTIME(AVisibleEntity, ABaseEntity, 0x0, 1);

AVisibleEntity::AVisibleEntity()
    : m_pModelComponent(TNULL), m_pUnk94(TNULL), m_pUnk98(TNULL), m_oUnk9C(this), m_bVisibilityChanged(TTRUE)
{
    AVisibleEntity::Unk7F0C2808(TTRUE);
    m_pFlags->m_uFlags |= 0x40000;
}

// Left out by the original linker; only its constant is left.
static TFLOAT UnkStripped() TSTRIPPED;
static TFLOAT UnkStripped()
{
    return -1.0f;
}

AVisibleEntity::~AVisibleEntity()
{
    delete m_pUnk94;
    delete m_pModelComponent;
    delete m_pUnk98;
}

void AVisibleEntity::Unk7F0C211C()
{
    ABaseEntity::Unk7F0C211C();
    Unk7F0CBFA4();
    Unk7F0CBF2C();
    Unk7F0CC010();
    Unk7F0CC058();
}

void AVisibleEntity::Unk7F0CBF2C()
{
    void *pUnk = lbl_80135120->Unk7F024D3C(((TUnk7F0CBF2CType *)m_pUnk78)->m_strName, m_pModelComponent->m_pModelInstance->m_pUnk44);
    m_pUnk94 = new TUnk7F162148(this, pUnk);
}

void AVisibleEntity::Unk7F0CBFA4()
{
    m_pModelComponent = new AEntityModelComponent(this, GetModelName());
}

void AVisibleEntity::Unk7F0CC010()
{
    m_pUnk98 = new TUnk7F162610(this);
}

void AVisibleEntity::Unk7F0CC058()
{
    m_oUnk9C.Unk7F162890(GetModelName());
}

void AVisibleEntity::Unk7F0C210C(TFLOAT a_fDeltaTime)
{
    if (m_pUnk94)
        m_pUnk94->Unk7F0C4B8C(a_fDeltaTime);
    if (m_pModelComponent) {
        if (m_bVisibilityChanged) {
            m_bVisibilityChanged = TFALSE;
            AModelInstance *pModel = m_pModelComponent->m_pModelInstance;
            pModel->SetVisible(IsFlagged(0x4));
        }
        m_pModelComponent->Unk7F0C4B8C(a_fDeltaTime);
    }
    m_oUnk9C.Unk7F162A64(a_fDeltaTime);
    if (m_pUnk98)
        m_pUnk98->Unk7F0C4B8C(a_fDeltaTime);
    ABaseEntity::Unk7F0C210C(a_fDeltaTime);
}

void AVisibleEntity::Unk7F0C2970()
{
    if (IsFlagged(0x8000))
        m_pModelComponent->SetTransform(m_oMatrix);
}

void AVisibleEntity::Unk7F0C27F0(TINT a_iUnk)
{
    if (!(a_iUnk & 0x800)) {
        m_pModelComponent->m_pModelInstance->SetVisible(TFALSE);
    } else {
        AModelInstance *pModel = m_pModelComponent->m_pModelInstance;
        pModel->SetVisible(IsFlagged(0x4));
        if (IsFlagged(0x4))
            m_pModelComponent->SetTransform(m_oMatrix);
    }
}

void AVisibleEntity::Unk7F0C2808(TBOOL a_bVisible)
{
    if (a_bVisible)
        m_pFlags->m_uFlags |= 0x4;
    else
        m_pFlags->m_uFlags &= ~0x4;
    if (m_pModelComponent) {
        m_pModelComponent->m_pModelInstance->SetVisible(a_bVisible);
        if (a_bVisible)
            m_pModelComponent->SetTransform(m_oMatrix);
    } else {
        m_bVisibilityChanged = TTRUE;
    }
    m_oUnk9C.Unk7F1632BC(a_bVisible);
}

inline AEntityModelComponent *AVisibleEntity::Unk7F0C2918() { return m_pModelComponent; }
inline TUnk7F162148 *AVisibleEntity::Unk7F0C2920() { return m_pUnk94; }
inline TUnk7F162610 *AVisibleEntity::Unk7F0C2930() { return m_pUnk98; }
inline TUnk7F162774 *AVisibleEntity::Unk7F0CC408() { return &m_oUnk9C; }
