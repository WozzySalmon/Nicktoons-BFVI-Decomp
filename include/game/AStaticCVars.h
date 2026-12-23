#ifndef GAME_ASTATICCVARS_H
#define GAME_ASTATICCVARS_H

#include "game/AConsoleVar.h"

// The game's console variables, as in OpenToshi (de Blob). The console itself
// isn't in the game. Code in game/Unk7F0110B0.cpp.
class AStaticCVars {
public:
    static void RegisterStaticCVars();

    static AConsoleVar cvCollisionBump;                 // "collision_bump"
    static AConsoleVar cvCollisionFriction;             // "collision_friction"
    static AConsoleVar cvCollisionOffset;               // "collision_offset"
    static AConsoleVar cvNetworkBuildSegment;           // "network_build_segment"
    static AConsoleVar cvNetworkClearIsolatedNodes;     // "network_clear_isolated_nodes"
    static AConsoleVar cvNetworkShowVisitedNodes;       // "network_show_visited_nodes"
    static AConsoleVar cvNetworkRender;                 // "network_render"
    static AConsoleVar cvShowEntityClassName;           // "entity_show_classname"
    static AConsoleVar cvShowEntityName;                // "entity_show_name"
    static AConsoleVar cvShowEntityPosition;            // "entity_show_position"
    static AConsoleVar cvShowAxis;                      // "entity_show_axis"
    static AConsoleVar cvShowBBox;                      // "entity_show_bbox"
    static AConsoleVar cvShowCollisionObjects;          // "entity_show_collision_obj"
    static AConsoleVar cvShowVisSpheres;                // "entity_show_vissphere"
    static AConsoleVar cvShowRenderingVisSpheres;       // "entity_show_rendering_vissphere"
    static AConsoleVar cvShaderLineZTest;               // "shader_line_ztest"
    static AConsoleVar cvSlowTime;                      // "slow_time"
    static AConsoleVar cvShowState;                     // "entity_show_state"
    static AConsoleVar cvPauseGame;                     // "pause_game"
    static AConsoleVar cvOptimiseLinksTolerance;        // "network_optimiselink_tolerance"
    static AConsoleVar cvLockRenderFrustum;             // "render_lock_frustum"
    static AConsoleVar cvRenderSkinned;                 // "render_skinned"
    static AConsoleVar cvRenderInstanced;               // "render_instanced"
    static AConsoleVar cvRenderWorld;                   // "render_world"
    static AConsoleVar cvSoundPrintBreakpoints;         // "sound_print_breakpoints"
    static AConsoleVar cvUseScratchPad;                 // "ps2_use_scratchpad"
    static AConsoleVar cvShowWaypoints;                 // "ai_show_waypoints"
    static AConsoleVar cvShowSteering;                  // "ai_show_steering"
    static AConsoleVar cvOptimisePath;                  // "ai_optimise_path"
    static AConsoleVar cvShowGoal;                      // "ai_show_goal"
    static AConsoleVar cvPlayerFollowMouseClick;        // "ai_followmouse_click"
    static AConsoleVar cvNavigatorGoal;                 // "navigator_goal"
    static AConsoleVar cvVOVolume;                      // "VO_Volume"
    static AConsoleVar cvMovePCCameraSpeed;             // "movepc_cameraspeed"
    static AConsoleVar cvEnemyTakeDamageMultiplier;     // "enemy_takedamagemultiplier"
    static AConsoleVar cvVortexDebug;                   // "vortex_debug"
    static AConsoleVar cvPickupsAccelerationMultiplier; // "pickups_accelerationmultiplier"
    static AConsoleVar cvDebugPickups;                  // "pickups_debug"
    static AConsoleVar cvDisablePlayerAI;               // "player_disable_ai"
    static AConsoleVar cvDisableEnemyAI;                // "enemy_disable_ai"
    static AConsoleVar cvProjectileDebug;               // "projectile_debug"
    static AConsoleVar cvEntityOctTree;                 // "entity_show_octtree"
    static AConsoleVar cvEntityShowTicks;               // "entity_show_ticking"
    static AConsoleVar cvShowSweptAABBCollisions;       // "collision_show_sweptaabb"
    static AConsoleVar cvShowAABBCollisions;            // "collision_show_aabb"
    static AConsoleVar cvShowSweptSphereCollisions;     // "collision_show_sweptsphere"
    static AConsoleVar cvShowSphereCollisions;          // "collision_show_spere"
    static AConsoleVar cvEnableParticles;               // "particles_enable"
    static AConsoleVar cvEnableFXComposition;           // "fxcomposition_enable"
    static AConsoleVar cvGEMAutoEndLevel;               // "GEM_auto_end_level"
    static AConsoleVar cvCabbageTentaclePredictionLow;  // "tentacle_pred_low"
    static AConsoleVar cvCabbageTentaclePredictionHigh; // "tentacle_pred_high"
    static AConsoleVar cvVortexShowCollisions;          // "vortex_show_collisions"
};

#endif
