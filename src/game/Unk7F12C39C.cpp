// Unit 0x7F12C39C-0x7F12C6D0: APropTurretBase, what a turret stands on.
#include <new>
#include "toshi/TMatrix44.h"
#include "toshi/TObject.h"
#include "toshi/TSkeleton.h"
#include "toshi/TVector4.h"
#include "game/AModelInstance.h"
#include "game/AVisibleEntity.h"

class APropTurretBase : public AVisibleEntity {
    TDECLARE_CLASS();

public:
    APropTurretBase() {}
    APropTurretBase(const TCHAR *a_szModelName);
    virtual ~APropTurretBase() {}
    virtual const TCHAR *GetModelName() { return m_szModelName; }

    TVector4 &GetTurretPosition();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    const TCHAR *m_szModelName;  // 0x120
    TUINT8 m_aUnk124[0xC];
    TVector4 m_vTurretPosition;  // 0x130: where the turret's node is, once asked for
};

TDEFINE_CLASS(APropTurretBase, AVisibleEntity, 0x10000, 16);

APropTurretBase::APropTurretBase(const TCHAR *a_szModelName)
    : m_szModelName(TNULL), m_vTurretPosition(TVector4::VEC_ZERO)
{
    m_szModelName = a_szModelName;
    Unk7F0CBFA4();
}

TVector4 &APropTurretBase::GetTurretPosition()
{
    if (m_vTurretPosition.IsEqual(TVector4::VEC_ZERO)) {
        Unk7F0C2918()->m_pModelInstance->SetMatrix(m_oMatrix);
        TINT iNode = Unk7F0C2918()->m_pModelInstance->GetNode("CH_TurretNode");
        // FRAMEGAP: the original's frame has an unused 16-byte slot at 0x48
        // (after oMatrix) that no instruction touches.
        TMatrix44 oMatrix;
        Unk7F0C2918()->m_pModelInstance->GetBoneMatrix(iNode, &oMatrix);
        m_vTurretPosition = oMatrix.GetTranslation();
    }
    return m_vTurretPosition;
}

TFLOAT APropTurretBase::UnkStripped() { return -1.0f; }
