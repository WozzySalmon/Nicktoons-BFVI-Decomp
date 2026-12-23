// AModelInstance
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "toshi/TPlane.h"
#include "toshi/TTransformObject.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F027CFC.h"
#include "game/TModelSub44.h"
#include "toshi/TModelAnimInterface.h"
#include "game/TUnk7F081F48.h"

class TModelSub44;
class TModelInstance;
class TSkeletonInstance;

class TUnk7F17BC10 {
public:
    void *m_pModelRef;                  // 0x0
    TModelInstance *m_pModelInstance;   // 0x4
    TTransformObject m_TransformObject; // 0x10
};

class TModelInstance {
public:
    typedef void (*t_PreRenderCB)(TModelInstance *a_pInstance);
    typedef void (*t_CustomRenderCB)(TModelInstance *a_pInstance, void *a_pUserData);

    void *m_pModel;                         // 0x0
    TSkeletonInstance *m_pSkeletonInstance; // 0x4
    t_PreRenderCB m_fnPreRenderCb;          // 0x8
    t_CustomRenderCB m_fnCustomRenderCb;    // 0xC
    void *m_pCustomRenderCbUserData;        // 0x10
};

void fn_7F0289B8(TModelInstance *a_pInstance, void *a_pUserData) __asm__("fn_7F0289B8");

extern AModelInstance *lbl_80135130 __asm__("lbl_80135130");

void AModelInstance::Unk7F026618(TUnk7F17BC10 *a_pUnk)
{
    m_pUnk4C = a_pUnk;
    TModelInstance *pModelInstance = a_pUnk->m_pModelInstance;
    pModelInstance->m_fnCustomRenderCb = fn_7F0289B8;
    pModelInstance->m_pCustomRenderCbUserData = this;
    m_pUnk48->Unk7F028740(pModelInstance->m_pSkeletonInstance);
    if (m_pUnk44->m_pUnk2C != TNULL) {
        m_pUnk50 = new TUnk7F081F48();
        m_pUnk50->Init(m_pUnk44->m_pUnk2C, a_pUnk);
    }
    if (m_pUnk54 != TNULL)
        m_pUnk54->Unk7F027C74();
}

void AModelInstance::Unk7F02688C(TMatrix44 &a_rOut)
{
    a_rOut = m_pUnk4C->m_TransformObject.m_Matrix;
}

void AModelInstance::Unk7F026FA8(TBOOL a_bFlag)
{
    if (a_bFlag)
        m_uiUnk5C |= 4;
    else
        m_uiUnk5C &= ~4;
}

void AModelInstance::Unk7F027010(TBOOL a_bFlag)
{
    if (a_bFlag)
        m_uiUnk5C |= 8;
    else
        m_uiUnk5C &= ~8;
}
