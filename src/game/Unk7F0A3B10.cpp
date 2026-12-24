// Unit 0x7F0A3B10-0x7F0A3CA0: TParticleMaterial, as in OpenToshi.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ASysShader.h"
#include "game/AMaterialLibraryManagerList.h"
#include "toshi/TGenericParticles.h"
#include "toshi/TMath.h"
#include "toshi/TParticleMaterial.h"
#include "toshi/TParticleMesh.h"
#include "toshi/TParticleModel.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TRandom.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TStringManager.h"
#include "toshi/Unk7F17BC10.h"

struct TUnk7F0A3B10Invalid {
    TUINT8 m_aUnk00[8];
    void *m_pTexture; // 0x8
};

extern TUnk7F0A3B10Invalid *lbl_80135748;

void TParticleMaterial::Create()
{
    ATexture *pTexture = AMaterialLibraryManagerList::ms_pSingleton->FindTexture(m_szTexture, TNULL, TNULL);
    if (pTexture)
        m_pTexture = pTexture->m_oUnk00.m_pTexture;
    if (m_pTexture == TNULL)
        m_pTexture = lbl_80135748->m_pTexture;
    ASysMaterial *pMaterial = ASysShader::GetSingleton()->CreateMaterial(m_szName);
    m_pMaterial = pMaterial;
    pMaterial->m_pTextures[0] = m_pTexture;
    m_pMaterial->m_iNumTextures = 1;
    switch (m_eBlendMode) {
    case BLENDMODE_NORMAL:
        pMaterial->Create(1);
        break;
    case BLENDMODE_ADDITIVE:
        pMaterial->Create(3);
        break;
    case BLENDMODE_2:
        pMaterial->Create(4);
        break;
    case BLENDMODE_3:
        pMaterial->Create(4);
        break;
    }
    pMaterial->SetFlags(1, TTRUE);
}

void TParticleMaterial::Destroy()
{
    ASysMaterial *pMaterial = m_pMaterial;
    if (pMaterial) {
        pMaterial->OnDestroy();
        delete pMaterial;
    }
}
