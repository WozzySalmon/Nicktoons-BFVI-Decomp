// Unit 0x7F12C39C-0x7F12C6D0: APropTurretBase, what a turret stands on.
#include <new>
#include "toshi/TMatrix44.h"
#include "toshi/TObject.h"
#include "toshi/TSkeleton.h"
#include "toshi/TVector4.h"
#include "game/AModelInstance.h"
#include "game/APropTurretBase.h"

TDEFINE_CLASS(APropTurretBase, AVisibleEntity, 0x10000, 16);

APropTurretBase::APropTurretBase(const TCHAR *a_szModelName)
    : m_szModelName(TNULL), m_vTurretPosition(TVector4::VEC_ZERO)
{
    m_szModelName = a_szModelName;
    CreateModelComponent();
}

TVector4 &APropTurretBase::GetTurretPosition()
{
    if (m_vTurretPosition.IsEqual(TVector4::VEC_ZERO)) {
        GetModelComponent()->m_pModelInstance->SetMatrix(m_oMatrix);
        TINT iNode = GetModelComponent()->m_pModelInstance->GetNode("CH_TurretNode");
        TMatrix44 oMatrix;
        // DEADLOCAL: 16 bytes of the original's frame (0x48, after oMatrix) that no
        // instruction touches. The type and name are guesses.
        TVector4 vUnused;
        GetModelComponent()->m_pModelInstance->GetBoneMatrix(iNode, &oMatrix);
        m_vTurretPosition = oMatrix.GetTranslation();
    }
    return m_vTurretPosition;
}

TFLOAT APropTurretBase::UnkStripped() { return -1.0f; }
