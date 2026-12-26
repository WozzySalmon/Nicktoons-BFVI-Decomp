// Unit 0x7F0A06DC-0x7F0A090C: TParticleInit, as in OpenToshi.
#include <new>
#include "toshi/TGenericParticles.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleInit.h"
#include "toshi/TRandom.h"
#include "toshi/TStringManager.h"
#include "toshi/TTRB.h"

TGenericParticles *TParticleInit::sm_pCurParticles = TNULL;

void TParticleInit::Create()
{
    switch (m_pData->m_eType) {
    case TYPEV4_FIXED:
        m_fnInit = (t_InitFn)TParticleInitV4::InitFixed;
        break;
    case TYPEV4_MINMAX:
        m_fnInit = (t_InitFn)TParticleInitV4::InitMinMax;
        break;
    case TYPEV4_RANDDIR:
        m_fnInit = (t_InitFn)TParticleInitV4::InitRandDir;
        break;
    case TYPEV4_DIRTOWARDSCENTER:
        m_fnInit = (t_InitFn)TParticleInitV4::InitDirTowardsCenter;
        break;
    case TYPEV4_DIRAWAYFROMCENTER:
        m_fnInit = (t_InitFn)TParticleInitV4::InitDirAwayFromCenter;
        break;
    case TYPEV4_DIRINCONE2:
        m_fnInit = (t_InitFn)TParticleInitV4::InitDirInCone2;
        break;
    case TYPEV4_DIRINCONE:
        m_fnInit = (t_InitFn)TParticleInitV4::InitDirInCone;
        break;
    case TYPEV4_SPHEREAREA:
        m_fnInit = (t_InitFn)TParticleInitV4::InitSphereArea;
        break;
    case TYPEV4_RANDDIR2:
        m_fnInit = (t_InitFn)TParticleInitV4::InitRandDir;
        break;
    case TYPEV4_CUBESURFACE:
        m_fnInit = (t_InitFn)TParticleInitV4::InitCubeSurface;
        break;
    case TYPEV4_CIRCLEAREA:
        m_fnInit = (t_InitFn)TParticleInitV4::InitCircleArea;
        break;
    case TYPEV4_CIRCLESURFACE:
        m_fnInit = (t_InitFn)TParticleInitV4::InitCircleSurface;
        break;
    case TYPEV4_CONEAREA:
        m_fnInit = (t_InitFn)TParticleInitV4::InitConeArea;
        break;
    case TYPEFLOAT_FIXED:
        m_fnInit = (t_InitFn)TParticleInitFloat::InitFixed;
        break;
    case TYPEFLOAT_MINMAX:
        m_fnInit = (t_InitFn)TParticleInitFloat::InitMinMax;
        break;
    case TYPEFLOAT_FROMSIZE:
        m_fnInit = (t_InitFn)TParticleInitFloat::InitFromSize;
        break;
    case TYPEINT_FIXED:
        m_fnInit = (t_InitFn)TParticleInitInt32::InitFixed;
        break;
    case TYPEINT_MINMAX:
        m_fnInit = (t_InitFn)TParticleInitInt32::InitMinMax;
        break;
    case TYPECOLOUR_FIXED:
        m_fnInit = (t_InitFn)TParticleInitColour::InitFixed;
        ((TParticleInitColour::FixedData *)m_pData)->ConvertColourToSKUColour();
        break;
    case TYPECOLOUR_MINMAX:
        m_fnInit = (t_InitFn)TParticleInitColour::InitMinMax;
        ((TParticleInitColour::MinMaxData *)m_pData)->ConvertColourToSKUColour();
        break;
    }
}
