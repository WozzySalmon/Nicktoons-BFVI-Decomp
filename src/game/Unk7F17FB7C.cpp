// Unit 0x7F17FB7C-0x7F17FE5C: class TScene (include/toshi/TScene.h),
// as in Nicktoons Unite! and OpenJPOG.

#include <new>
#include "toshi/TScene.h"

class TNullSceneResource {
public:
    static TClass ms_oClass;
};

class TRenderInterface {
public:
    TResource *CreateResource(const TClass *a_pClass, const TCHAR *a_szName, TResource *a_pParent)
        __asm__("fn_7F17EC9C");
};

TClass *TScene::GetClass() const { return &ms_oClass; }
TObject *TScene::CreateTObject() { return (TObject *)new TScene(); }
TObject *TScene::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TScene(); }
void TScene::InitialiseClass() {}
void TScene::DeinitialiseClass() {}
TClass TScene::ms_oClass("TScene", &TResource::ms_oClass, TScene::CreateTObject, TScene::CreateTObjectInPlace,
                       TScene::InitialiseClass, TScene::DeinitialiseClass, 0x10000,
                       sizeof(TScene), 16);

TScene::TScene()
    : m_bInScene(TFALSE), m_uiSceneStamp(0), m_uiUnk34(0), m_uiUnk38(0), m_uiUnk3C(0), m_uiUnk40(0),
      m_fDeltaTime(0.0f), m_fAbsTime(0.0f)
{
    m_oRenderMatrix.Top().Identity();
    for (TINT i = 4; i >= 0; i--)
        m_aCamera[i] = TNULL;
}

TScene::~TScene()
{
    for (TINT i = 0; i < 5; i++)
        if (m_aCamera[i])
            delete m_aCamera[i];
}

TBOOL TScene::Create()
{
    TNullResource *pNull =
        (TNullResource *)GetRenderer()->CreateResource(&TNullResource::ms_oClass, "ViewportNULL", this);
    m_pViewportRoot =
        (TNullSceneResource *)GetRenderer()->CreateResource(&TNullSceneResource::ms_oClass, "Viewports", pNull);
    return TResource::Create();
}
