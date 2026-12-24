// Unit 0x7F0110B0-0x7F011A28: AConsoleVar and AStaticCVars, the console's
// variables (names from OpenToshi).

#include <new>
#include "game/AConsoleVar.h"
#include "game/AStaticCVars.h"
#include "toshi/TMemory.h"

class TUnk7F0110B0 {
public:
    void Unk7F0110B0() __asm__("fn_7F0110B0");
    void Unk7F0110B4() __asm__("fn_7F0110B4");
};

void TUnk7F0110B0::Unk7F0110B0() {}
void TUnk7F0110B0::Unk7F0110B4() {}

AConsoleVar::AConsoleVar(const TCHAR *a_szName, TFLOAT a_fValue)
{
    m_eType = TYPE_FLOAT;
    m_szName = a_szName;
    m_fValue = a_fValue;
}

AConsoleVar::AConsoleVar(const TCHAR *a_szName, TINT a_iValue)
{
    m_eType = TYPE_INT;
    m_szName = a_szName;
    m_iValue = a_iValue;
}

AConsoleVar::AConsoleVar(const TCHAR *a_szName, bool a_bValue)
{
    m_eType = TYPE_BOOL;
    m_szName = a_szName;
    m_iValue = a_bValue;
}

AConsoleVar::~AConsoleVar() {}

AConsoleVar AStaticCVars::cvCollisionBump("collision_bump", 0.2f);
AConsoleVar AStaticCVars::cvCollisionFriction("collision_friction", 1.0f);
AConsoleVar AStaticCVars::cvCollisionOffset("collision_offset", 0.003f);
AConsoleVar AStaticCVars::cvNetworkBuildSegment("network_build_segment", -1);
AConsoleVar AStaticCVars::cvNetworkClearIsolatedNodes("network_clear_isolated_nodes", true);
AConsoleVar AStaticCVars::cvNetworkShowVisitedNodes("network_show_visited_nodes", false);
AConsoleVar AStaticCVars::cvNetworkRender("network_render", false);
AConsoleVar AStaticCVars::cvShowEntityClassName("entity_show_classname", false);
AConsoleVar AStaticCVars::cvShowEntityName("entity_show_name", false);
AConsoleVar AStaticCVars::cvShowEntityPosition("entity_show_position", false);
AConsoleVar AStaticCVars::cvShowAxis("entity_show_axis", false);
AConsoleVar AStaticCVars::cvShowBBox("entity_show_bbox", false);
AConsoleVar AStaticCVars::cvShowCollisionObjects("entity_show_collision_obj", false);
AConsoleVar AStaticCVars::cvShowVisSpheres("entity_show_vissphere", false);
AConsoleVar AStaticCVars::cvShowRenderingVisSpheres("entity_show_rendering_vissphere", false);
AConsoleVar AStaticCVars::cvShaderLineZTest("shader_line_ztest", false);
AConsoleVar AStaticCVars::cvSlowTime("slow_time", 1.0f);
AConsoleVar AStaticCVars::cvShowState("entity_show_state", false);
AConsoleVar AStaticCVars::cvPauseGame("pause_game", false);
AConsoleVar AStaticCVars::cvOptimiseLinksTolerance("network_optimiselink_tolerance", 1.5f);
AConsoleVar AStaticCVars::cvLockRenderFrustum("render_lock_frustum", false);
AConsoleVar AStaticCVars::cvRenderSkinned("render_skinned", true);
AConsoleVar AStaticCVars::cvRenderInstanced("render_instanced", true);
AConsoleVar AStaticCVars::cvRenderWorld("render_world", true);
AConsoleVar AStaticCVars::cvSoundPrintBreakpoints("sound_print_breakpoints", false);
AConsoleVar AStaticCVars::cvUseScratchPad("ps2_use_scratchpad", true);
AConsoleVar AStaticCVars::cvShowWaypoints("ai_show_waypoints", false);
AConsoleVar AStaticCVars::cvShowSteering("ai_show_steering", false);
AConsoleVar AStaticCVars::cvOptimisePath("ai_optimise_path", true);
AConsoleVar AStaticCVars::cvShowGoal("ai_show_goal", false);
AConsoleVar AStaticCVars::cvPlayerFollowMouseClick("ai_followmouse_click", false);
AConsoleVar AStaticCVars::cvNavigatorGoal("navigator_goal", false);
AConsoleVar AStaticCVars::cvVOVolume("VO_Volume", 1.0f);
AConsoleVar AStaticCVars::cvMovePCCameraSpeed("movepc_cameraspeed", 20.0f);
AConsoleVar AStaticCVars::cvEnemyTakeDamageMultiplier("enemy_takedamagemultiplier", 1);
AConsoleVar AStaticCVars::cvVortexDebug("vortex_debug", false);
AConsoleVar AStaticCVars::cvPickupsAccelerationMultiplier("pickups_accelerationmultiplier", 1.0f);
AConsoleVar AStaticCVars::cvDebugPickups("pickups_debug", false);
AConsoleVar AStaticCVars::cvDisablePlayerAI("player_disable_ai", false);
AConsoleVar AStaticCVars::cvDisableEnemyAI("enemy_disable_ai", false);
AConsoleVar AStaticCVars::cvProjectileDebug("projectile_debug", false);
AConsoleVar AStaticCVars::cvEntityOctTree("entity_show_octtree", false);
AConsoleVar AStaticCVars::cvEntityShowTicks("entity_show_ticking", false);
AConsoleVar AStaticCVars::cvShowSweptAABBCollisions("collision_show_sweptaabb", false);
AConsoleVar AStaticCVars::cvShowAABBCollisions("collision_show_aabb", false);
AConsoleVar AStaticCVars::cvShowSweptSphereCollisions("collision_show_sweptsphere", false);
AConsoleVar AStaticCVars::cvShowSphereCollisions("collision_show_spere", false);
AConsoleVar AStaticCVars::cvEnableParticles("particles_enable", true);
AConsoleVar AStaticCVars::cvEnableFXComposition("fxcomposition_enable", true);
AConsoleVar AStaticCVars::cvGEMAutoEndLevel("GEM_auto_end_level", false);
AConsoleVar AStaticCVars::cvCabbageTentaclePredictionLow("tentacle_pred_low", 0.1f);
AConsoleVar AStaticCVars::cvCabbageTentaclePredictionHigh("tentacle_pred_high", 0.4f);
AConsoleVar AStaticCVars::cvVortexShowCollisions("vortex_show_collisions", false);

void AStaticCVars::RegisterStaticCVars() {}
