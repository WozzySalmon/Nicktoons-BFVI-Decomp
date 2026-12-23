// Makes the model instances (OpenToshi's AModelFactory).
#include <new>
#include "game/AModelFactory.h"
#include "game/AModelInstance.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"

typedef T2DList<AModel> Models;

AModelFactory *AModelFactory::ms_pSingleton = TNULL;

AModelFactory::AModelFactory()
{
}

AModelFactory::~AModelFactory()
{
}

AModelInstance *AModelFactory::CreateInstance(const TCHAR *a_szFileName, TBOOL a_bSounds)
{
    Models::Iterator it, itEnd;
    it = m_lModels.Begin();
    itEnd = m_lModels.End();
    TString8 strName = GetFilename(a_szFileName);
    for (; it != itEnd; ++it) {
        if (it->m_strName.CompareNoCase(strName.GetBuffer(), -1) == 0 || it->m_strFileName.CompareNoCase(a_szFileName, -1) == 0)
            return it->CreateInstance(a_bSounds);
    }

    AModel *pModel = new AModel(a_szFileName);
    m_lModels.PushBack(pModel);
    pModel->Load();
    pModel->m_strName = strName.GetBuffer();
    return pModel->CreateInstance(a_bSounds);
}

AModelInstance *AModelFactory::CreateInstance(const TCHAR *a_szFileName, const TCHAR *a_szName, TBOOL a_bSounds)
{
    Models::Iterator it, itEnd;
    it = m_lModels.Begin();
    itEnd = m_lModels.End();
    for (; it != itEnd; ++it) {
        if (it->m_strName.CompareNoCase(a_szName, -1) == 0 || it->m_strFileName.CompareNoCase(a_szFileName, -1) == 0)
            return it->CreateInstance(a_bSounds);
    }

    AModel *pModel = new AModel(a_szFileName);
    m_lModels.PushBack(pModel);
    pModel->Load();
    pModel->m_strName = a_szName;
    return pModel->CreateInstance(a_bSounds);
}

void AModelFactory::DestroyInstance(AModelInstance *a_pInstance)
{
    Models::Iterator it, itEnd;
    it = m_lModels.Begin();
    itEnd = m_lModels.End();
    AModel *pModel = a_pInstance->m_pUnk44;
    for (; it != itEnd; ++it) {
        if (pModel->m_strFileName.CompareNoCase(it->m_strFileName.GetBuffer(), -1) == 0) {
            pModel->DestroyInstance(a_pInstance);
            if (pModel->m_lInstances.IsEmpty() && !(pModel->m_uiFlags & AModel::FLAG_Keep)) {
                pModel->Remove();
                delete pModel;
            }
            break;
        }
    }
}

TBOOL AModelFactory::HasModel(const TCHAR *a_szFileName)
{
    Models::Iterator it, itEnd;
    it = m_lModels.Begin();
    itEnd = m_lModels.End();
    TString8 strName = GetFilename(a_szFileName);
    for (; it != itEnd; ++it) {
        if (it->m_strName.CompareNoCase(strName.GetBuffer(), -1) == 0 || it->m_strFileName.CompareNoCase(a_szFileName, -1) == 0)
            return TTRUE;
    }
    return TFALSE;
}

void AModelFactory::Render()
{
    Models::Iterator it, itEnd;
    it = m_lModels.Begin();
    itEnd = m_lModels.End();
    for (; it != itEnd; ++it) {
        if (it->m_uiFlags & AModel::FLAG_Render)
            it->RenderAllInstances();
    }
}

void AModelFactory::RenderLoadingScreenInstances()
{
    Models::Iterator it, itEnd;
    it = m_lModels.Begin();
    itEnd = m_lModels.End();
    for (; it != itEnd; ++it)
        it->RenderLoadingScreenInstances();
}

void AModelFactory::Update()
{
    Models::Iterator it, itEnd;
    it = m_lModels.Begin();
    itEnd = m_lModels.End();
    for (; it != itEnd; ++it)
        it->Update();
}

TString8 AModelFactory::GetFilename(const TCHAR *a_szPath)
{
    TINT i = TStringManager::String8Length(a_szPath) - 1;
    TBOOL bFound = TFALSE;
    for (; i >= 0; i--) {
        if (a_szPath[i] == '/' || a_szPath[i] == '\\') {
            bFound = TTRUE;
            break;
        }
    }
    if (bFound)
        return TString8(a_szPath + (i + 1));
    return TString8(a_szPath);
}

void AModelFactory::AddModel(const TCHAR *a_szFileName, const TCHAR *a_szName, TTRB *a_pTRB)
{
    TString8 strName = GetFilename(a_szName);
    AModel *pModel = new AModel(a_szFileName);
    m_lModels.PushBack(pModel);
    pModel->LoadFromTRB(a_szFileName, a_pTRB);
    pModel->m_strName = strName.GetBuffer();
}

void AModelFactory::RemoveModel(const TCHAR *a_szFileName)
{
    Models::Iterator it, itEnd;
    it = m_lModels.Begin();
    itEnd = m_lModels.End();
    TString8 strName = GetFilename(a_szFileName);
    for (; it != itEnd; ++it) {
        if (it->m_strName.CompareNoCase(strName.GetBuffer(), -1) == 0 || it->m_strFileName.CompareNoCase(a_szFileName, -1) == 0) {
            AModel *pModel = it;
            pModel->Remove();
            delete pModel;
            break;
        }
    }
}
