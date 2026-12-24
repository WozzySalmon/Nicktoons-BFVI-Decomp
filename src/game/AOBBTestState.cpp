// Unit 0x7F03CEA8-0x7F03CF5C: a state that only runs the box collision tests.
#include <new>
#include "toshi/TObject.h"
#include "game/AGameState.h"

class AOBBTests {
public:
    AOBBTests();
    ~AOBBTests();
    void RunTests();

    TUINT8 m_aUnk00[0x4];
};

class AOBBTestState : public AGameState {
public:
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    virtual ~AOBBTestState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
};

TFLOAT AOBBTestState::UnkStripped() { return -1.0f; }

AOBBTestState::~AOBBTestState() {}

TBOOL AOBBTestState::OnUpdate(TFLOAT a_fDeltaTime)
{
    AOBBTests oTests;
    oTests.RunTests();
    return TTRUE;
}

void AOBBTestState::OnInsertion() {}

void AOBBTestState::OnRemoval() {}

void AOBBTestState::OnActivate()
{
    AGameState::OnActivate();
}

void AOBBTestState::OnDeactivate()
{
    AGameState::OnDeactivate();
}
