// Previews an effect composition.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TFile.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TString8.h"
#include "game/AInputMap.h"
#include "game/AFXCompositionManager.h"
#include "game/AFXPreviewState.h"
#include "game/AModelFactory.h"
#include "game/AModelInstance.h"
#include "game/ATRBResourceFactory.h"
#include "game/AWorldLight.h"
#include "game/ACharacterLoader.h"
#include "game/AInputManager2.h"
#include "game/ACameraManager.h"
#include "toshi/TMathConstants.h"


// The texts, with two bytes for each character.
#define TEXT_ROTATING TS16_LITERAL("\000M\000o\000v\000e\000m\000e\000n\000t\000:\000 \000R\000o\000t\000a\000t\000i\000n\000g\000")
#define TEXT_STATIONARY TS16_LITERAL("\000M\000o\000v\000e\000m\000e\000n\000t\000:\000 \000S\000t\000a\000t\000i\000o\000n\000a\000r\000y\000")
#define TEXT_PRESS TS16_LITERAL("\000P\000r\000e\000s\000s\000 \000F\0001\000 \000f\000o\000r\000 \000h\000e\000l\000p\000")

// Removed by the linker: only its texts and numbers are left.
AFXPreviewState::AFXPreviewState()
    : m_iState(STATE_LoadModels), m_iModel(MODEL_None), m_bRotating(TTRUE), m_bHelp(TFALSE), m_fTime(0.0f)
{
    m_oMovementText.SetText(TEXT_ROTATING);
    m_oHelpText.SetText(TEXT_PRESS);
    m_oInput.AddMapping(AInputMap::ACTION_Confirm, TFALSE, -1.0f);
    m_oMovementText.SetAlpha(1.0f);
    m_oMovementText.m_oTransform.SetTranslation(10.0f, -10.0f);
}

AFXPreviewState::~AFXPreviewState()
{
    m_oMovementText.RemoveSelf();
}

TBOOL AFXPreviewState::OnUpdate(TFLOAT a_fDeltaTime)
{
    switch (m_iState) {
    case STATE_LoadModels:
        if (!g_pLevelCharacters->IsLoading(a_fDeltaTime)) {
            TSingleton<AFXCompositionManager>::ms_pSingleton->Load("data/FxPreviewLevel/fxdata.trb");
            m_iState = STATE_LoadParticles;
        }
        break;
    case STATE_LoadParticles:
        TParticleSystem::s_pSingleton->LoadTRB("data/FxPreviewLevel/FXParticles");
        m_iState = STATE_LoadEffects;
        return AGameState::OnUpdate(a_fDeltaTime);
    case STATE_LoadEffects:
        if (TSingleton<AFXCompositionManager>::ms_pSingleton->IsDoneLoading() == TTRUE) {
            m_oEffect.Initialize("fxpreview");
            m_apModels[0] = AModelFactory::ms_pSingleton->CreateInstance("bob.trb", TTRUE);
            m_apModels[0]->SetVisible(TFALSE);
            m_apModels[1] = AModelFactory::ms_pSingleton->CreateInstance("danny.trb", TTRUE);
            m_apModels[1]->SetVisible(TFALSE);
            m_iState = STATE_Running;
        }
        break;
    default: {
        m_fTime += a_fDeltaTime;
        if (m_bRotating) {
            TMatrix44 oTransform = TMatrix44::IDENTITY;
            TFLOAT fSin, fCos;
            TMath::SinCos(m_fTime * g_fPi, fSin, fCos);
            oTransform.SetTranslation3(fSin * 3.0f, 0.0f, fCos * 3.0f);
            m_oEffect.SetTransform(oTransform);
        }
        m_oEffect.Update(a_fDeltaTime);

        m_oInput.Update(a_fDeltaTime);
        if (m_oInput.IsJustDown(1) == TTRUE) {
            m_oEffect.TriggerEffect(TMatrix44::IDENTITY);
        } else if (m_oInput.IsJustDown(4) == TTRUE) {
            for (TINT i = 0; i < NUM_MODELS; i++)
                m_apModels[i]->SetVisible(TFALSE);
            if (m_iModel == MODEL_None) {
                m_iModel = 0;
                m_apModels[m_iModel]->SetVisible(TTRUE);
            } else {
                m_iModel++;
                if (m_iModel > NUM_MODELS - 1)
                    m_iModel = MODEL_None;
                else
                    m_apModels[m_iModel]->SetVisible(TTRUE);
            }
        } else if (m_oInput.IsJustDown(5) == TTRUE) {
            for (TINT i = 0; i < NUM_MODELS; i++)
                m_apModels[i]->SetVisible(TFALSE);
            if (m_iModel == MODEL_None) {
                m_iModel = NUM_MODELS - 1;
                m_apModels[m_iModel]->SetVisible(TTRUE);
            } else {
                m_iModel--;
                if (m_iModel < 0)
                    m_iModel = MODEL_None;
                else
                    m_apModels[m_iModel]->SetVisible(TTRUE);
            }
        } else if (m_oInput.IsJustDown(0x15) == TTRUE) {
            m_bRotating ^= TTRUE;
            m_fTime = 0.0f;
            m_oMovementText.SetText(m_bRotating ? TEXT_ROTATING : TEXT_STATIONARY);
        } else if (m_oInput.IsJustDown(0x14) == TTRUE) {
            m_oEffect.Stop();
        } else if (m_oInput.IsJustDown(0x18) == TTRUE) {
            m_bHelp ^= TTRUE;
            m_oHelpText.SetText(m_bHelp ? TS16_LITERAL(
    "\000F\0001\000 \000=\000 \000S\000h\000o\000w\000/\000H\000i\000d\000e\000 \000h\000e\000l\000p\000\n"
    "\000S\000p\000a\000c\000e\000 \000=\000 \000T\000r\000i\000g\000g\000e\000r\000 \000F\000X\000 \000C\000o\000m\000p\000o\000s\000i\000t\000i\000o\000n\000\n"
    "\000A\000 \000=\000 \000R\000o\000t\000a\000t\000e\000 \000L\000e\000f\000t\000\n"
    "\000D\000 \000=\000 \000R\000o\000t\000a\000t\000e\000 \000R\000i\000g\000h\000t\000\n"
    "\000W\000 \000=\000 \000Z\000o\000o\000m\000 \000I\000n\000\n"
    "\000S\000 \000=\000 \000Z\000o\000o\000m\000 \000O\000u\000t\000\n"
    "\000U\000p\000 \000A\000r\000r\000o\000w\000 \000=\000 \000T\000i\000l\000t\000 \000U\000p\000\n"
    "\000D\000o\000w\000n\000 \000A\000r\000r\000o\000w\000 \000=\000 \000T\000i\000l\000t\000 \000D\000o\000w\000n\000\n"
    "\000L\000e\000f\000t\000 \000A\000r\000r\000o\000w\000 \000=\000 \000C\000h\000a\000n\000g\000e\000 \000R\000e\000f\000e\000r\000e\000n\000c\000e\000 \000M\000o\000d\000e\000l\000 \000P\000r\000e\000v\000i\000o\000u\000s\000\n"
    "\000R\000i\000g\000h\000t\000 \000A\000r\000r\000o\000w\000 \000=\000 \000C\000h\000a\000n\000g\000e\000 \000R\000e\000f\000e\000r\000e\000n\000c\000e\000 \000M\000o\000d\000e\000l\000 \000N\000e\000x\000t\000\n"
    "\000Y\000 \000=\000 \000K\000i\000l\000l\000 \000l\000o\000o\000p\000i\000n\000g\000 \000e\000f\000f\000e\000c\000t\000\n"
    "\000R\000 \000=\000 \000R\000o\000t\000a\000t\000i\000n\000g\000/\000S\000t\000a\000t\000i\000o\000n\000a\000r\000y\000 \000m\000o\000v\000e\000m\000e\000n\000t\000\n"
    "\000E\000S\000C\000 \000=\000 \000E\000x\000i\000t"
    "\000") : TEXT_PRESS);
        }

        TVector4 vPosition = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->GetMatrix().GetTranslation();
        AInputManager2 *pInput = AInputManager2::ms_pSingleton;
        if (pInput->GetButtonDown(AInputMap::ACTION_Down, pInput->m_aControllers[0]))
            vPosition.y += a_fDeltaTime * 10.0f;
        else if (pInput->GetButtonDown(AInputMap::ACTION_Up, pInput->m_aControllers[0]))
            vPosition.y -= a_fDeltaTime * 10.0f;
        TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->LookAt(vPosition, TVector4(0.0f, 0.0f, 0.0f, 1.0f));
        break;
    }
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AFXPreviewState::OnInsertion()
{
    new ATRBResourceFactory();
    TString8 strLighting("data/FxPreviewLevel/Lighting.trb");
    AWorldLight *pLight = new AWorldLight();
    pLight->Load(strLighting);
    AGameState::OnInsertion();
    TSingleton<ACameraManager>::ms_pSingleton->SetCurrentCamera(ACameraManager::CAMERA_Free);
    TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->LookAt(TVector4(0.0f, -5.0f, 10.0f, 1.0f), TVector4(0.0f, 0.0f, 0.0f, 1.0f));
    new ACharacterLoader(TFALSE);
    ACharacterLoader *pModels = g_pLevelCharacters;
    pModels->LoadFileList("data/cavatars");
    pModels->LoadFileList("data/FxPreviewLevel");
    pModels->Load();
    TFile *pFile = TFile::Create("data/FxPreviewLevel/FileList.txt", TFILEMODE_READ);
    pFile->Destroy();
}

void AFXPreviewState::OnRemoval()
{
    m_oEffect.Destroy();
    for (TINT i = 0; i < NUM_MODELS; i++) {
        AModelFactory::ms_pSingleton->DestroyInstance(m_apModels[i]);
        m_apModels[i] = TNULL;
    }
    g_pLevelCharacters->ReleaseAll();
    delete g_pLevelCharacters;
    delete AWorldLight::ms_pSingleton;
    delete ATRBResourceFactory::ms_pSingleton;
    AGameState::OnRemoval();
}

void AFXPreviewState::OnActivate()
{
    AGameState::OnActivate();
}

void AFXPreviewState::OnDeactivate()
{
    AGameState::OnDeactivate();
}
