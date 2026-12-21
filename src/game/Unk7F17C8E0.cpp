// Stub written by tools/gen_class_stubs.py: only the registration of
// class TLightingNode: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "toshi/TVector3.h"
#include "toshi/TVector2.h"

class TScene;

class TSceneObject : public TObject {
public:
    virtual ~TSceneObject();
    TSceneObject() __asm__("__12TSceneObject");
    static TClass ms_oClass;

    virtual TBOOL Create() __asm__("Create__9TResource");
    virtual TBOOL Validate() __asm__("Validate__9TResource");
    virtual void Invalidate() __asm__("Invalidate__9TResource");
    virtual void DestroyResource() __asm__("DestroyResource__9TResource");
    virtual void OnDestroy() __asm__("OnDestroy__9TResource");
    virtual TBOOL Update(TScene &a_rScene) __asm__("Update__12TSceneObjectR6TScene");
    virtual TBOOL Render(TScene &a_rScene) __asm__("Render__12TSceneObjectR6TScene");
    virtual TBOOL Unk7F1800C4(void *a_pUnk) __asm__("Unk7F1800C4__12TSceneObjectP12TUnk7F1800C4");
    virtual void Unk7F18014C(TMatrix44 *a_pMatrix) __asm__("Unk7F18014C__12TSceneObjectP9TMatrix44");

    TUINT8 m_aUnk[0x2c];
};

class TLightingNode : public TSceneObject {
    TDECLARE_CLASS();

public:
    virtual ~TLightingNode();

    TLightingNode();

    virtual TBOOL Render(TScene &a_rScene) __asm__("fn_7F17CA24");

    TMatrix44 m_oLightDirection; // 0x30
    TMatrix44 m_oLightColour;    // 0x70
    TVector4 m_vAmbientColour;   // 0xb0
    TVector4 m_vUnkC0;           // 0xc0
    TVector3 m_vUnkD0;           // 0xd0
    TVector2 m_vUnkDC;           // 0xdc
    TUINT8 m_aUnkE4[0xC];        // 0xe4..0xf0
};

TClass *TLightingNode::GetClass() const { return &ms_oClass; }
TObject *TLightingNode::CreateTObject() { return (TObject *)new TLightingNode(); }
TObject *TLightingNode::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TLightingNode(); }
void TLightingNode::InitialiseClass() {}
void TLightingNode::DeinitialiseClass() {}
TClass TLightingNode::ms_oClass("TLightingNode", &TSceneObject::ms_oClass, TLightingNode::CreateTObject, TLightingNode::CreateTObjectInPlace,
                       TLightingNode::InitialiseClass, TLightingNode::DeinitialiseClass, 0x10000,
                       sizeof(TLightingNode), 16);

TLightingNode::TLightingNode()
{
    m_vAmbientColour.Set(0.0f, 0.0f, 0.0f, 1.0f);
    m_vUnkC0.Set(0.5f, 0.5f, 0.5f, 1.0f);
    m_vUnkD0.Set(1.0f, 1.0f, 1.0f);
    m_vUnkDC.Set(0.6f, 0.4f);
}

TLightingNode::~TLightingNode() {}
