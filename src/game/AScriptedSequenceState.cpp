// Unit 0x7F043B3C-0x7F043D8C: AScriptedSequenceState.

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "game/AGameState.h"

class AScriptedSequenceState : public AGameState {
    TDECLARE_CLASS();

public:
    AScriptedSequenceState(const TCHAR *a_szName = "");
    virtual ~AScriptedSequenceState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TINT CheckForControllerRemoval() { return 1; }

    TString8 m_oString; // 0x2c
    TINT m_iUnused38;      // 0x38
};

TDEFINE_CLASS(AScriptedSequenceState, TObject, 0x10000, 4);

AScriptedSequenceState::AScriptedSequenceState(const TCHAR *a_szName)
    : AGameState(), m_oString(a_szName), m_iUnused38(0)
{
}

AScriptedSequenceState::~AScriptedSequenceState()
{
}

TBOOL AScriptedSequenceState::OnUpdate(TFLOAT a_fDeltaTime)
{
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AScriptedSequenceState::OnInsertion() {}

void AScriptedSequenceState::OnRemoval() {}

void AScriptedSequenceState::OnActivate() {}

void AScriptedSequenceState::OnDeactivate() {}
