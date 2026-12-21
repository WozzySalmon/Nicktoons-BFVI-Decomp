// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropCoconukeTree: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "toshi/TRandom.h"
#include "toshi/TSingleton.h"

class APropCoconuke;

class ARandom : public TObject, public TSingleton<ARandom> {
public:
    TRandom m_oRandom;
};

extern ARandom *lbl_801350B8;

class TAnimation {
public:
    TINT GetNode(const TCHAR *a_szName) __asm__("fn_7F0269B4");
    void GetBoneMatrix(TINT a_iNode, TMatrix44 *a_pMatrix) __asm__("fn_7F026A38");
};

class TModelInstance {
public:
    TUINT8 m_aUnk00[0xc];
    TAnimation *m_pAnimation;
};

class AVisibleEntity : public TObject {
public:
    virtual ~AVisibleEntity();
    virtual void Unk7F0CC0A4(TFLOAT a_fUnk) __asm__("fn_7F0CC0A4");
    virtual void Unk7F0CC204(TINT a_iUnk) __asm__("fn_7F0CC204");
    virtual void Unk7F0CBEE0() __asm__("fn_7F0CBEE0");
    virtual void Unk7F0C27F4() __asm__("PostCreate__11ABaseEntity");
    virtual void Unk7F0C27F8() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0C27FC() __asm__("OnDataLoad__11ABaseEntity");
    virtual void Unk7F0C23A4(void *a_pUnk);
    virtual void Unk7F0C2800() __asm__("fn_7F0C27FC");
    virtual void Unk7F0CC2B0(TINT a_iUnk) __asm__("fn_7F0CC2B0");
    virtual void Unk7F0C2838(const TVector4 &a_rcVec) __asm__("fn_7F0C2838");
    virtual void Unk7F0C2870() __asm__("fn_7F0C2870");
    virtual void Unk7F0C289C(const TMatrix44 &a_rcMatrix) __asm__("fn_7F0C289C");
    virtual TModelInstance *Unk7F0CC3F0() __asm__("fn_7F0CC3F0");

    TUINT8 m_aUnk04[0x3c];         // 0x04..0x3f
    TVector4 m_vUnk40;             // 0x40..0x4f
    TUINT8 m_aUnk50[0x20];         // 0x50..0x6f
    TUINT32 *m_pUnk70;             // 0x70
    TUINT8 m_aUnk74[4];            // 0x74..0x77
    TModelInstance *m_pUnk78;      // 0x78
    TUINT8 m_aUnk7C[0x120 - 0x7c]; // 0x7c..0x11f
};

class TUnk7F0CB7D4 {
public:
    void *m_pUnk0;
    virtual ~TUnk7F0CB7D4();
    virtual void Unk7F0C23A4(void *a_pUnk);
    virtual void Unk7F0C27F4();
    virtual void Unk7F0CBAC4(void *a_pUnk);
    virtual void Unk7F0CBC24();
    virtual TBOOL Unk7F0CBD18();
};

class AProp : public AVisibleEntity, public TUnk7F0CB7D4 {
public:
    static TClass ms_oClass;

    AProp() __asm__("__5AProp");
    virtual ~AProp();

    virtual void Unk7F0CC0A4(TFLOAT a_fUnk) __asm__("Unk7F0CB0C4__5APropf");
    virtual void Unk7F0CBEE0() __asm__("Unk7F0CAA60__5AProp");
    virtual void Unk7F0C27F4() __asm__("Unk7F0CAAF0__5AProp");
    virtual void Unk7F0C23A4(void *a_pUnk) __asm__("fn_7F0CAA80");
    virtual void Unk7F0C2838(const TVector4 &a_rcVec) __asm__("fn_7F0CAD70");
    virtual void Unk7F0C289C(const TMatrix44 &a_rcMatrix) __asm__("fn_7F0CAF30");

    TBOOL Unk7F0CB134(TINT a_iAnim, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4)
        __asm__("fn_7F0CB134");

    TUINT8 m_aUnk128[0x18]; // 0x128..0x13f
};

class APropCoconuke : public AProp {
public:
    void Unk7F138EA0(const TVector4 &a_rcPos, const TVector4 &a_rcDir, TFLOAT a_fTime);

    TINT m_iUnk140;   // 0x140
    TINT m_iUnk144;   // 0x144
    TINT m_iUnk148;   // 0x148
    TUINT8 m_aUnk14c[0x14];
};

class APropCoconukeTree : public AProp {
    TDECLARE_CLASS();

public:
    APropCoconukeTree() __asm__("fn_7F138174");
    virtual ~APropCoconukeTree();

    void Unk7F138374();

    TINT m_iUnk140;            // 0x140
    TFLOAT m_fUnk144;          // 0x144
    TFLOAT m_fUnk148;          // 0x148
    TINT m_iUnk14c;            // 0x14c
    APropCoconuke *m_pUnk150;  // 0x150
    TUINT8 m_aUnk154[0x160 - 0x154];
};

TINT fn_7F0159FC(TINT a_iSound, const TVector4 &a_rcPosition, TINT a_iUnk, TFLOAT a_fUnk)
    __asm__("fn_7F0159FC");

TClass *APropCoconukeTree::GetClass() const { return &ms_oClass; }
TObject *APropCoconukeTree::CreateTObject() { return (TObject *)new APropCoconukeTree(); }
TObject *APropCoconukeTree::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropCoconukeTree(); }
void APropCoconukeTree::InitialiseClass() {}
void APropCoconukeTree::DeinitialiseClass() {}
TClass APropCoconukeTree::ms_oClass("APropCoconukeTree", &AProp::ms_oClass, APropCoconukeTree::CreateTObject, APropCoconukeTree::CreateTObjectInPlace,
                       APropCoconukeTree::InitialiseClass, APropCoconukeTree::DeinitialiseClass, 0x10000,
                       sizeof(APropCoconukeTree), 16);

void APropCoconukeTree::Unk7F138374()
{
    m_fUnk148 = m_fUnk144;
    Unk7F0CB134(m_iUnk140, 0.0f, 0.15f, 1.0f, 1.0f);
    if (m_pUnk150->m_iUnk148 != 0)
        return;

    TMatrix44 oMatrix;
    Unk7F0CC3F0()->m_pAnimation->GetBoneMatrix(m_iUnk14c, &oMatrix);
    TVector4 vPos = oMatrix.GetTranslation();
    TFLOAT fRandX = lbl_801350B8->m_oRandom.GetFloat();
    TFLOAT fRandY = lbl_801350B8->m_oRandom.GetFloat() * 2.0f - 1.0f;
    TVector4 vDir = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT) * fRandX;
    TVector4 vDirY = oMatrix.AsBasisVector4(BASISVECTOR_UP) * fRandY;
    vDir.Add(vDirY);
    vDir.NormaliseXZ();
    vDir *= 2.0f;
    m_pUnk150->Unk7F138EA0(vPos, vDir, m_vUnk40.y);
    fn_7F0159FC(0x3a, vPos, -1, -1.0f);
}
