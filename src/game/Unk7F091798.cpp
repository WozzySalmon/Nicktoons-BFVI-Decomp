// Unit 0x7F091798-0x7F0933C8: AFXCompositionCommand, as in OpenToshi (de Blob).
#include <new>
#include "game/AFXCompositionCommand.h"
#include "game/AFXCompositionInstance.h"
#include "game/AModelInstance.h"
#include "game/ARandom.h"
#include "game/AStaticCVars.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"
#include "toshi/Unk7F17BC10.h"

extern "C" TFLOAT fn_7F1E8C84(TFLOAT a_fValue); // cosf

extern const TFLOAT lbl_80136CAC; // pi
extern const TFLOAT lbl_80136CB4; // 2 pi

// Plays the particle effect with this number.
static inline TParticleEffectInstance *StartEffect(TINT a_iEffect)
{
    TParticleEffectManager *pManager = TParticleSystem::GetSingleton()->m_pEffectManager;
    return pManager->StartEffect(pManager->GetEffect(a_iEffect));
}

// All three axes.
static inline void SetModelScale(AModelInstance *a_pModel, TFLOAT a_fScale)
{
    a_pModel->m_vScale.Set(a_fScale, a_fScale, a_fScale, 1.0f);
}

static inline void SetModelOpacity(AModelInstance *a_pModel, TFLOAT a_fOpacity)
{
    TUnk7F17BC10 *pSceneObject = a_pModel->m_pUnk4C;
    pSceneObject->m_eFlags |= TUnk7F17BC10::FLAGS_OPACITY;
    pSceneObject->m_fOpacity = a_fOpacity;
}

inline void AFXCompositionCommand::StopOtherLoop(AFXCompositionInstance &a_rInstance, TINT a_eType) const
{
    for (TINT i = 0; i < AFXCompositionInstance::MAX_RUNNING_COMMANDS; i++) {
        AFXCompositionCommand *pCommand = a_rInstance.m_apRunningCommands[i];
        if (pCommand && this != pCommand && pCommand->m_eType == a_eType && pCommand->m_oSpinParams.m_iModel == m_oSpinParams.m_iModel) {
            a_rInstance.m_apRunningCommands[i] = TNULL;
            return;
        }
    }
}

TBOOL AFXCompositionCommand::Execute(TFLOAT a_fTime, TFLOAT a_fDeltaTime, AFXCompositionInstance &a_rInstance)
{
    switch (m_eType) {
    case TYPE_SHOW:
        a_rInstance.m_apModels[m_oModelParams.m_iModel]->m_uiUnk5C |= AModelInstance::FLAG_Visible;
        break;
    case TYPE_HIDE:
        a_rInstance.m_apModels[m_oModelParams.m_iModel]->m_uiUnk5C &= ~AModelInstance::FLAG_Visible;
        break;
    case TYPE_SCALE: {
        if (!(a_fTime <= m_oBlendParams.m_fDuration + m_fTime)) {
            SetModelScale(a_rInstance.m_apModels[m_oBlendParams.m_iModel], m_oBlendParams.m_fTo);
            return TTRUE;
        }
        TFLOAT fBlend = CalculateBlendValue((a_fTime - m_fTime) / m_oBlendParams.m_fDuration);
        SetModelScale(a_rInstance.m_apModels[m_oBlendParams.m_iModel], fBlend * (m_oBlendParams.m_fTo - m_oBlendParams.m_fFrom) + m_oBlendParams.m_fFrom);
        return TFALSE;
    }
#define EXECUTE_SCALE_AXIS(AXIS)                                                                                                                 \
    {                                                                                                                                            \
        TVector4 vScale = a_rInstance.m_apModels[m_oBlendParams.m_iModel]->m_vScale;                                                             \
        if (!(a_fTime <= m_oBlendParams.m_fDuration + m_fTime)) {                                                                                \
            vScale.AXIS = m_oBlendParams.m_fTo;                                                                                                  \
            a_rInstance.m_apModels[m_oBlendParams.m_iModel]->m_vScale = vScale;                                                                  \
            return TTRUE;                                                                                                                        \
        }                                                                                                                                        \
        TFLOAT fBlend = CalculateBlendValue((a_fTime - m_fTime) / m_oBlendParams.m_fDuration);                                                   \
        vScale.AXIS = fBlend * (m_oBlendParams.m_fTo - m_oBlendParams.m_fFrom) + m_oBlendParams.m_fFrom;                                         \
        a_rInstance.m_apModels[m_oBlendParams.m_iModel]->m_vScale = vScale;                                                                      \
        return TFALSE;                                                                                                                           \
    }
    case TYPE_SCALEX:
        EXECUTE_SCALE_AXIS(x)
    case TYPE_SCALEY:
        EXECUTE_SCALE_AXIS(y)
    case TYPE_SCALEZ:
        EXECUTE_SCALE_AXIS(z)
    case TYPE_TRANSLATE: {
        const TMatrix44 &rTransform = a_rInstance.m_oTransform;
        TVector4 vPosition = rTransform.GetTranslation();
        if (!(a_fTime <= m_oBlendVecParams.m_fDuration + m_fTime)) {
            vPosition += rTransform.AsBasisVector4(BASISVECTOR_RIGHT) * m_oBlendVecParams.m_afTo[0];
            vPosition += rTransform.AsBasisVector4(BASISVECTOR_UP) * -m_oBlendVecParams.m_afTo[1];
            vPosition += rTransform.AsBasisVector4(BASISVECTOR_FORWARD) * m_oBlendVecParams.m_afTo[2];
            a_rInstance.m_apModels[m_oBlendVecParams.m_iModel]->Unk7F0268FC(vPosition);
            return TTRUE;
        }
        TFLOAT fBlend = CalculateBlendValue((a_fTime - m_fTime) / m_oBlendVecParams.m_fDuration);
        vPosition += rTransform.AsBasisVector4(BASISVECTOR_RIGHT) * (fBlend * (m_oBlendVecParams.m_afTo[0] - m_oBlendVecParams.m_afFrom[0]) + m_oBlendVecParams.m_afFrom[0]);
        vPosition += rTransform.AsBasisVector4(BASISVECTOR_UP) * -(fBlend * (m_oBlendVecParams.m_afTo[1] - m_oBlendVecParams.m_afFrom[1]) + m_oBlendVecParams.m_afFrom[1]);
        vPosition += rTransform.AsBasisVector4(BASISVECTOR_FORWARD) * (fBlend * (m_oBlendVecParams.m_afTo[2] - m_oBlendVecParams.m_afFrom[2]) + m_oBlendVecParams.m_afFrom[2]);
        a_rInstance.m_apModels[m_oBlendVecParams.m_iModel]->Unk7F0268FC(vPosition);
        return TFALSE;
    }
#define EXECUTE_TRANSLATE_AXIS(BASIS, SIGN)                                                                                                      \
    {                                                                                                                                            \
        const TMatrix44 &rTransform = a_rInstance.m_oTransform;                                                                                  \
        TVector4 vPosition = rTransform.GetTranslation();                                                                                        \
        if (!(a_fTime <= m_oBlendParams.m_fDuration + m_fTime)) {                                                                                \
            vPosition += rTransform.AsBasisVector4(BASIS) * SIGN(m_oBlendParams.m_fTo);                                                          \
            a_rInstance.m_apModels[m_oBlendParams.m_iModel]->Unk7F0268FC(vPosition);                                                             \
            return TTRUE;                                                                                                                        \
        }                                                                                                                                        \
        TFLOAT fBlend = CalculateBlendValue((a_fTime - m_fTime) / m_oBlendParams.m_fDuration);                                                   \
        vPosition += rTransform.AsBasisVector4(BASIS) * SIGN(fBlend * (m_oBlendParams.m_fTo - m_oBlendParams.m_fFrom) + m_oBlendParams.m_fFrom); \
        a_rInstance.m_apModels[m_oBlendParams.m_iModel]->Unk7F0268FC(vPosition);                                                                 \
        return TFALSE;                                                                                                                           \
    }
    case TYPE_TRANSLATEX:
        EXECUTE_TRANSLATE_AXIS(BASISVECTOR_RIGHT, )
    case TYPE_TRANSLATEY:
        EXECUTE_TRANSLATE_AXIS(BASISVECTOR_UP, -)
    case TYPE_TRANSLATEZ:
        EXECUTE_TRANSLATE_AXIS(BASISVECTOR_FORWARD, )
#define EXECUTE_ROTATE_AXIS(ROTATE)                                                                              \
    {                                                                                                            \
        TMatrix44 oTransform;                                                                                    \
        a_rInstance.m_apModels[m_oBlendParams.m_iModel]->Unk7F02688C(oTransform);                                \
        TVector4 vPosition = oTransform.GetTranslation();                                                        \
        oTransform = a_rInstance.m_oTransform;                                                                   \
        if (!(a_fTime <= m_oBlendParams.m_fDuration + m_fTime)) {                                                \
            oTransform.ROTATE(m_oBlendParams.m_fTo);                                                             \
            oTransform.SetTranslation(vPosition);                                                                \
            a_rInstance.m_apModels[m_oBlendParams.m_iModel]->SetMatrix(oTransform);                              \
            return TTRUE;                                                                                        \
        }                                                                                                        \
        TFLOAT fBlend = CalculateBlendValue((a_fTime - m_fTime) / m_oBlendParams.m_fDuration);                   \
        oTransform.ROTATE(fBlend * (m_oBlendParams.m_fTo - m_oBlendParams.m_fFrom) + m_oBlendParams.m_fFrom);    \
        oTransform.SetTranslation(vPosition);                                                                    \
        a_rInstance.m_apModels[m_oBlendParams.m_iModel]->SetMatrix(oTransform);                                  \
        return TFALSE;                                                                                           \
    }
    case TYPE_ROTATEX:
        EXECUTE_ROTATE_AXIS(Unk7F293218)
    case TYPE_ROTATEY:
        EXECUTE_ROTATE_AXIS(Unk7F2932B8)
    case TYPE_ROTATEZ:
        EXECUTE_ROTATE_AXIS(Unk7F293358)
    case TYPE_ALPHA: {
        if (!(a_fTime <= m_oBlendParams.m_fDuration + m_fTime)) {
            SetModelOpacity(a_rInstance.m_apModels[m_oBlendParams.m_iModel], m_oBlendParams.m_fTo);
            return TTRUE;
        }
        TFLOAT fBlend = CalculateBlendValue((a_fTime - m_fTime) / m_oBlendParams.m_fDuration);
        SetModelOpacity(a_rInstance.m_apModels[m_oBlendParams.m_iModel], fBlend * (m_oBlendParams.m_fTo - m_oBlendParams.m_fFrom) + m_oBlendParams.m_fFrom);
        return TFALSE;
    }
    case TYPE_TRIGGERPARTICLE: {
        TINT iEffect = a_rInstance.m_aParticleEffects[m_oParticleParams.m_iParticle].m_iEffect;
        if (iEffect >= 0 && AStaticCVars::cvEnableParticles.GetBool() == TTRUE) {
            TParticleEffectInstance *pEffect = StartEffect(iEffect);
            if (pEffect)
                pEffect->SetTransform(a_rInstance.m_oTransform);
        }
        return TTRUE;
    }
    case TYPE_TRIGGERPARTICLEBONE: {
        TINT iBone = a_rInstance.m_apModels[m_oParticleBoneParams.m_iModel]->GetNode(m_oParticleBoneParams.m_szBone);
        if (iBone < 0)
            return TTRUE;
        TMatrix44 oBone;
        a_rInstance.m_apModels[m_oParticleBoneParams.m_iModel]->GetBoneMatrix(iBone, &oBone);
        TINT iEffect = a_rInstance.m_aParticleEffects[m_oParticleBoneParams.m_iParticle].m_iEffect;
        if (iEffect >= 0 && AStaticCVars::cvEnableParticles.GetBool() == TTRUE) {
            TParticleEffectInstance *pEffect = StartEffect(iEffect);
            if (pEffect)
                pEffect->SetTransform(oBone);
        }
        return TTRUE;
    }
    case TYPE_TRIGGERPARTICLEND: {
        AFXCompositionInstance::ParticleEffect &rEffect = a_rInstance.m_aParticleEffects[m_oParticleEndParams.m_iParticle];
        if (rEffect.m_pEffect == TNULL) {
            if (rEffect.m_iEffect < 0)
                return TTRUE;
            TParticleEffectInstance *pEffect = StartEffect(rEffect.m_iEffect);
            if (pEffect) {
                pEffect->SetTransform(a_rInstance.m_oTransform);
                pEffect->SetFinishedCallback(AFXCompositionInstance::TParticleEffectCommandEndCallback, &a_rInstance);
                rEffect.m_pEffect = pEffect;
            }
            return TFALSE;
        }
        if (a_fTime > m_oParticleEndParams.m_fDuration + m_fTime) {
            rEffect.m_pEffect->Stop();
            rEffect.m_pEffect = TNULL;
            return TTRUE;
        }
        rEffect.m_pEffect->SetTransform(a_rInstance.m_oTransform);
        return TFALSE;
    }
    case TYPE_TRIGGERPARTICLBONEEND: {
        AFXCompositionInstance::ParticleEffect &rEffect = a_rInstance.m_aParticleEffects[m_oParticleBoneEndParams.m_iParticle];
        if (rEffect.m_pEffect == TNULL) {
            TINT iBone = a_rInstance.m_apModels[m_oParticleBoneEndParams.m_iModel]->GetNode(m_oParticleBoneEndParams.m_szBone);
            if (iBone < 0)
                return TTRUE;
            TMatrix44 oBone;
            a_rInstance.m_apModels[m_oParticleBoneEndParams.m_iModel]->GetBoneMatrix(iBone, &oBone);
            if (rEffect.m_iEffect < 0 || AStaticCVars::cvEnableParticles.GetBool() != TTRUE)
                return TTRUE;
            TParticleEffectInstance *pEffect = StartEffect(rEffect.m_iEffect);
            if (pEffect) {
                pEffect->SetTransform(oBone);
                pEffect->SetFinishedCallback(AFXCompositionInstance::TParticleEffectCommandEndCallback, &a_rInstance);
                rEffect.m_pEffect = pEffect;
            }
            return TFALSE;
        }
        if (!(a_fTime <= m_oParticleBoneEndParams.m_fDuration + m_fTime)) {
            rEffect.m_pEffect->Stop();
            rEffect.m_pEffect = TNULL;
            return TTRUE;
        }
        TINT iBone = a_rInstance.m_apModels[m_oParticleBoneEndParams.m_iModel]->GetNode(m_oParticleBoneEndParams.m_szBone);
        if (iBone < 0)
            return TTRUE;
        TMatrix44 oBone;
        a_rInstance.m_apModels[m_oParticleBoneEndParams.m_iModel]->GetBoneMatrix(iBone, &oBone);
        rEffect.m_pEffect->SetTransform(oBone);
        return TFALSE;
    }
    case TYPE_UPDATETRANSFORM:
        a_rInstance.m_apModels[m_oInitTransformParams.m_iModel]->SetMatrix(a_rInstance.m_oTransform);
        return a_fTime > m_oInitTransformParams.m_fDuration + m_fTime;
    case TYPE_STARTLOOP:
        break;
    case TYPE_ENDLOOP:
        if (!(a_rInstance.m_uiFlags & AFXCompositionInstance::FLAGS_STOPPING)) {
            TINT iCommand;
            for (iCommand = a_rInstance.m_iNextCommand - 1; iCommand >= 0; iCommand--) {
                if (a_rInstance.m_pFXData->m_apCommands[iCommand]->m_eType == TYPE_STARTLOOP)
                    break;
            }
            a_rInstance.m_iNextCommand = iCommand;
            a_rInstance.m_fTime = a_rInstance.m_pFXData->m_apCommands[iCommand]->m_fTime;
        }
        return TTRUE;
#define EXECUTE_ROTATE_LOOP(TYPE, ROTATE)                                                                                       \
    {                                                                                                                           \
        StopOtherLoop(a_rInstance, TYPE);                                                                                       \
        if (m_oSpinParams.m_fSpeed == 0.0f)                                                                                     \
            return TTRUE;                                                                                                       \
        TMatrix44 oTransform;                                                                                                   \
        a_rInstance.m_apModels[m_oSpinParams.m_iModel]->Unk7F02688C(oTransform);                                                \
        oTransform.ROTATE(lbl_80136CB4 * m_oSpinParams.m_fSpeed * a_fDeltaTime);                                                \
        a_rInstance.m_apModels[m_oSpinParams.m_iModel]->SetMatrix(oTransform);                                                  \
        return TFALSE;                                                                                                          \
    }
    case TYPE_ROTATEXLOOP:
        EXECUTE_ROTATE_LOOP(TYPE_ROTATEXLOOP, Unk7F293218)
    case TYPE_ROTATEYLOOP:
        EXECUTE_ROTATE_LOOP(TYPE_ROTATEYLOOP, Unk7F2932B8)
    case TYPE_ROTATEZLOOP:
        EXECUTE_ROTATE_LOOP(TYPE_ROTATEZLOOP, Unk7F293358)
    case TYPE_TRIGGERPARTICLELOOP: {
        AFXCompositionInstance::ParticleEffect &rEffect = a_rInstance.m_aParticleEffects[m_oParticleParams.m_iParticle];
        if (rEffect.m_pEffect == TNULL && rEffect.m_iEffect >= 0 && AStaticCVars::cvEnableParticles.GetBool() == TTRUE) {
            TParticleEffectInstance *pEffect = StartEffect(rEffect.m_iEffect);
            if (pEffect) {
                pEffect->SetTransform(a_rInstance.m_oTransform);
                pEffect->SetFinishedCallback(AFXCompositionInstance::TParticleEffectCommandEndCallback, &a_rInstance);
                rEffect.m_pEffect = pEffect;
            }
        }
        return TTRUE;
    }
    case TYPE_TRIGGERPARTICLEBONELOOP: {
        AFXCompositionInstance::ParticleEffect &rEffect = a_rInstance.m_aParticleEffects[m_oParticleBoneParams.m_iParticle];
        if (rEffect.m_pEffect == TNULL) {
            TINT iEffect = rEffect.m_iEffect;
            if (iEffect >= 0 && AStaticCVars::cvEnableParticles.GetBool() == TTRUE) {
                TINT iBone = a_rInstance.m_apModels[m_oParticleBoneParams.m_iModel]->GetNode(m_oParticleBoneParams.m_szBone);
                if (iBone < 0)
                    return TTRUE;
                TMatrix44 oBone;
                a_rInstance.m_apModels[m_oParticleBoneParams.m_iModel]->GetBoneMatrix(iBone, &oBone);
                TParticleEffectInstance *pEffect = StartEffect(iEffect);
                if (pEffect) {
                    // At the composition; it follows the bone from the next update on.
                    pEffect->SetTransform(a_rInstance.m_oTransform);
                    pEffect->SetFinishedCallback(AFXCompositionInstance::TParticleEffectCommandEndCallback, &a_rInstance);
                    rEffect.m_pEffect = pEffect;
                }
            }
        } else {
            TINT iBone = a_rInstance.m_apModels[m_oParticleBoneParams.m_iModel]->GetNode(m_oParticleBoneParams.m_szBone);
            if (iBone < 0)
                return TTRUE;
            TMatrix44 oBone;
            a_rInstance.m_apModels[m_oParticleBoneParams.m_iModel]->GetBoneMatrix(iBone, &oBone);
            rEffect.m_pEffect->SetTransform(oBone);
        }
        return TFALSE;
    }
    case TYPE_STOPPARTICLELOOP: {
        AFXCompositionInstance::ParticleEffect &rEffect = a_rInstance.m_aParticleEffects[m_oParticleParams.m_iParticle];
        if (rEffect.m_pEffect) {
            rEffect.m_pEffect->StopLooping();
            rEffect.m_pEffect->Stop();
            rEffect.m_pEffect = TNULL;
            for (TINT i = 0; i < AFXCompositionInstance::MAX_RUNNING_COMMANDS; i++) {
                AFXCompositionCommand *pCommand = a_rInstance.m_apRunningCommands[i];
                if (pCommand && pCommand->m_eType == TYPE_TRIGGERPARTICLEBONELOOP && m_oParticleParams.m_iParticle == pCommand->m_oParticleBoneParams.m_iParticle)
                    a_rInstance.m_apRunningCommands[i] = TNULL;
            }
        }
        return TTRUE;
    }
    case TYPE_SCALENONUNIFORM: {
        TVector4 vScale = a_rInstance.m_apModels[m_oBlendVecParams.m_iModel]->m_vScale;
        if (!(a_fTime <= m_oBlendVecParams.m_fDuration + m_fTime)) {
            vScale.x = m_oBlendVecParams.m_afTo[0];
            vScale.y = m_oBlendVecParams.m_afTo[1];
            vScale.z = m_oBlendVecParams.m_afTo[2];
            a_rInstance.m_apModels[m_oBlendVecParams.m_iModel]->m_vScale = vScale;
            return TTRUE;
        }
        TFLOAT fBlend = CalculateBlendValue((a_fTime - m_fTime) / m_oBlendVecParams.m_fDuration);
        vScale.x = fBlend * (m_oBlendVecParams.m_afTo[0] - m_oBlendVecParams.m_afFrom[0]) + m_oBlendVecParams.m_afFrom[0];
        vScale.y = fBlend * (m_oBlendVecParams.m_afTo[1] - m_oBlendVecParams.m_afFrom[1]) + m_oBlendVecParams.m_afFrom[1];
        vScale.z = fBlend * (m_oBlendVecParams.m_afTo[2] - m_oBlendVecParams.m_afFrom[2]) + m_oBlendVecParams.m_afFrom[2];
        a_rInstance.m_apModels[m_oBlendVecParams.m_iModel]->m_vScale = vScale;
        return TFALSE;
    }
#define EXECUTE_SET_ROTATION(ROTATE)                                                                                                          \
    {                                                                                                                                         \
        TMatrix44 oTransform;                                                                                                                 \
        a_rInstance.m_apModels[m_oSetRotationsParams.m_iModel]->Unk7F02688C(oTransform);                                                      \
        oTransform.ROTATE(ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(m_oSetRotationsParams.m_fMin, m_oSetRotationsParams.m_fMax));     \
        a_rInstance.m_apModels[m_oSetRotationsParams.m_iModel]->SetMatrix(oTransform);                                                        \
        break;                                                                                                                                \
    }
    case TYPE_SETROTATIONX:
        EXECUTE_SET_ROTATION(Unk7F293218)
    case TYPE_SETROTATIONY:
        EXECUTE_SET_ROTATION(Unk7F2932B8)
    case TYPE_SETROTATIONZ:
        EXECUTE_SET_ROTATION(Unk7F293358)
    }
    return TTRUE;
}

TINT AFXCompositionCommand::GetParticleId()
{
    switch (m_eType) {
    case TYPE_TRIGGERPARTICLE:
    case TYPE_TRIGGERPARTICLEND:
        return m_oParticleParams.m_iParticle;
    case TYPE_TRIGGERPARTICLEBONE:
    case TYPE_TRIGGERPARTICLBONEEND:
        return m_oParticleBoneParams.m_iParticle;
    default:
        return -1;
    }
}

TBOOL AFXCompositionCommand::IsPersistentCommand()
{
    return m_eType == TYPE_ROTATEXLOOP || m_eType == TYPE_ROTATEYLOOP || m_eType == TYPE_ROTATEZLOOP || m_eType == TYPE_TRIGGERPARTICLEBONELOOP;
}

TFLOAT AFXCompositionCommand::CalculateBlendValue(TFLOAT a_fPercent)
{
    if (m_uiFlags & FLAGS_SMOOTH)
        return 1.0f - (fn_7F1E8C84(a_fPercent * lbl_80136CAC) + 1.0f) * 0.5f;
    return a_fPercent;
}
