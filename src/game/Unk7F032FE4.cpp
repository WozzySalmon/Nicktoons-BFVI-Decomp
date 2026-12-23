// The sky.
#include <new>
#include "toshi/TEmptyName.h"
#include "game/TUnk7F032FE4.h"
#include "game/AModelInstance.h"
#include "game/TUnk80135134.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TModelManager.h"
#include "toshi/TStringManager.h"

extern TModelManager *lbl_80135124;

TUnk7F032FE4 *TUnk7F032FE4::ms_pSingleton = TNULL;

// The sky of the first level. The linker dropped what used it.
static TSTRIPPED const TCHAR *Unk7F032FE4_DefaultMesh(TINT a_iIndex)
{
    switch (a_iIndex) {
    case 0:
        return "data/common/A01L01_sandbar_sky.trb";
    case 1:
        return "data/common/Fx_SkyDomeBreeze_01.trb";
    case 2:
        return "data/common/Fx_SkyDomeBreeze_02.trb";
    default:
        return "data/common/Fx_SkyDomeBreeze_03.trb";
    }
}

TUnk7F032FE4::TUnk7F032FE4()
{
    m_pDome = TNULL;
    m_fHeight = 3.6f;
    m_bFixed = TTRUE;
    for (TINT i = 0; i < NUM_BREEZES; i++)
        m_apBreezes[i] = TNULL;
}

void TUnk7F032FE4::Create(const TCHAR *const *a_ppszMeshes, TBOOL a_bFixed)
{
    // It was checked that there is no sky yet.
    for (TINT j = 0; j < NUM_BREEZES; j++) {
    }

    m_bFixed = a_bFixed;

    if (a_ppszMeshes[0] && TStringManager::String8Length(a_ppszMeshes[0]) != 0) {
        m_pDome = lbl_80135124->CreateModelInstance(a_ppszMeshes[0], 1);
        m_pDome->SetMatrix(TMatrix44::IDENTITY);
        m_pDome->SetVisible(TFALSE);
    }

    for (TINT i = 0; i < NUM_BREEZES; i++) {
        if (TStringManager::String8Length(a_ppszMeshes[i + 1]) != 0) {
            m_apBreezes[i] = lbl_80135124->CreateModelInstance(a_ppszMeshes[i + 1], 1);
            m_apBreezes[i]->SetMatrix(TMatrix44::IDENTITY);
            m_apBreezes[i]->SetScale(0.65f);
            m_apBreezes[i]->SetVisible(TFALSE);
        }
    }
}

TUnk7F032FE4::~TUnk7F032FE4()
{
    for (TINT i = 0; i < NUM_BREEZES; i++) {
        if (m_apBreezes[i]) {
            lbl_80135124->DestroyModelInstance(m_apBreezes[i]);
            m_apBreezes[i] = TNULL;
        }
    }
    if (m_pDome) {
        lbl_80135124->DestroyModelInstance(m_pDome);
        m_pDome = TNULL;
    }
    m_bFixed = TTRUE;
    m_fHeight = 3.6f;
}

void TUnk7F032FE4::Render()
{
    ACamera *pCamera = lbl_80135134->Unk7F029DBC();
    TVector4 vPosition = pCamera->GetMatrix().GetTranslation();
    if (m_bFixed)
        vPosition.y = m_fHeight;
    else
        vPosition.y = TMath::Min(m_fHeight, vPosition.y);

    if (m_pDome) {
        m_pDome->Unk7F0268FC(vPosition);
        m_pDome->SetVisible(TTRUE);
        m_pDome->Unk7F026718();
        m_pDome->SetVisible(TFALSE);
    }

    TVector4 vForward = pCamera->GetMatrix().AsBasisVector4(BASISVECTOR_FORWARD);
    vForward.w = 1.0f;
    TMatrix44 oMatrix = TMatrix44::IDENTITY;
    const TVector4 &rcUp = TVector4::VEC_NEGY;
    if (TVector4::DotProduct3(vForward, rcUp) < 0.9f) {
        TVector4 &rvForward = vForward;
        rvForward.NormaliseXZ();
        oMatrix.LookAtDirection(rvForward, rcUp);
    }
    oMatrix.SetTranslation(vPosition);

    for (TINT i = 0; i < NUM_BREEZES; i++) {
        if (m_apBreezes[i]) {
            m_apBreezes[i]->SetMatrix(oMatrix);
            m_apBreezes[i]->SetVisible(TTRUE);
            m_apBreezes[i]->Unk7F026718();
            m_apBreezes[i]->SetVisible(TFALSE);
        }
    }
}
