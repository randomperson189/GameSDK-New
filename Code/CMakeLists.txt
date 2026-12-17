cmake_minimum_required (VERSION 3.14)
set(CRYENGINE_DIR "C:/Users/User/AppData/Local/Programs/CRYENGINE Launcher/Engines/crytek/cryengine-57-lts/5.7.1" CACHE STRING "CRYENGINE root directory.")
set(TOOLS_CMAKE_DIR "${CRYENGINE_DIR}/Tools/CMake")

set(PROJECT_BUILD 1)
set(PROJECT_DIR "${CMAKE_SOURCE_DIR}/../")

include("${TOOLS_CMAKE_DIR}/InitialSetup.cmake")
include("${TOOLS_CMAKE_DIR}/CommonOptions.cmake")

add_subdirectory("${CRYENGINE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/CRYENGINE")

include("${TOOLS_CMAKE_DIR}/Configure.cmake")
start_sources()

sources_platform(ALL)
add_sources("Code_uber.cpp"
    PROJECTS GameSDK-New
    SOURCE_GROUP "Root"
		"GameCVars.cpp"
		"GamePlugin.cpp"
		"GameRulesManager.cpp"
		"ScreenResolution.cpp"
		"StdAfx.cpp"
		"GameCVars.h"
		"GamePlugin.h"
		"GameRulesManager.h"
		"ScreenResolution.h"
		"StdAfx.h"
)
add_sources("BehaviorTree_uber.cpp"
    PROJECTS GameSDK-New
    SOURCE_GROUP "BehaviorTree"
		"BehaviorTree/BehaviorTreeNodes_Custom.cpp"
		"BehaviorTree/ExecuteSchematycNode.cpp"
		"BehaviorTree/BehaviorTreeNodes_Custom.h"
)
add_sources("Components_uber.cpp"
    PROJECTS GameSDK-New
    SOURCE_GROUP "Components"
		"Components/AdvancedAudio.cpp"
		"Components/AreaTrigger.cpp"
		"Components/CameraProxy.cpp"
		"Components/GameRules.cpp"
		"Components/GameRulesBehavior.cpp"
		"Components/Health.cpp"
		"Components/Inventory.cpp"
		"Components/Item.cpp"
		"Components/KillTimer.cpp"
		"Components/LipSync.cpp"
		"Components/NPC.cpp"
		"Components/Player.cpp"
		"Components/ProximityTrigger.cpp"
		"Components/SpawnPoint.cpp"
		"Components/Team.cpp"
		"Components/Timer.cpp"
		"Components/TriggerAreas.cpp"
		"Components/Weapon.cpp"
		"Components/WeaponBehavior.cpp"
		"Components/AdvancedAudio.h"
		"Components/AreaTrigger.h"
		"Components/CameraProxy.h"
		"Components/GameRules.h"
		"Components/GameRulesBehavior.h"
		"Components/Health.h"
		"Components/Inventory.h"
		"Components/Item.h"
		"Components/KillTimer.h"
		"Components/LipSync.h"
		"Components/NPC.h"
		"Components/Player.h"
		"Components/ProximityTrigger.h"
		"Components/SpawnPoint.h"
		"Components/Team.h"
		"Components/Timer.h"
		"Components/TriggerAreas.h"
		"Components/Weapon.h"
		"Components/WeaponBehavior.h"
)
add_sources("CryActionBridge_uber.cpp"
    PROJECTS GameSDK-New
    SOURCE_GROUP "Components\\\\CryActionBridge"
		"Components/CryActionBridge/ActorBridge.cpp"
		"Components/CryActionBridge/GameRulesBridge.cpp"
		"Components/CryActionBridge/ActorBridge.h"
		"Components/CryActionBridge/GameRulesBridge.h"
)
add_sources("GameRules_uber.cpp"
    PROJECTS GameSDK-New
    SOURCE_GROUP "Components\\\\GameRules"
		"Components/GameRules/Singleplayer.cpp"
		"Components/GameRules/Singleplayer.h"
)
add_sources("Helpers_uber.cpp"
    PROJECTS GameSDK-New
    SOURCE_GROUP "Components\\\\Helpers"
		"Components/Helpers/AdvancedAnimationHelper.cpp"
		"Components/Helpers/AttachmentHelper.cpp"
		"Components/Helpers/BehaviorTreeHelper.cpp"
		"Components/Helpers/CameraHelper.cpp"
		"Components/Helpers/CharacterControllerHelper.cpp"
		"Components/Helpers/CVarHelper.cpp"
		"Components/Helpers/MaterialHelper.cpp"
		"Components/Helpers/NetworkHelper.cpp"
		"Components/Helpers/ParticleHelper.cpp"
		"Components/Helpers/PhysicsHelper.cpp"
		"Components/Helpers/RagdollHelper.cpp"
		"Components/Helpers/TransformHelper.cpp"
		"Components/Helpers/AdvancedAnimationHelper.h"
		"Components/Helpers/AttachmentHelper.h"
		"Components/Helpers/BehaviorTreeHelper.h"
		"Components/Helpers/CameraHelper.h"
		"Components/Helpers/CharacterControllerHelper.h"
		"Components/Helpers/CVarHelper.h"
		"Components/Helpers/MaterialHelper.h"
		"Components/Helpers/NetworkHelper.h"
		"Components/Helpers/ParticleHelper.h"
		"Components/Helpers/PhysicsHelper.h"
		"Components/Helpers/RagdollHelper.h"
		"Components/Helpers/TransformHelper.h"
)
add_sources("Weapons_uber.cpp"
    PROJECTS GameSDK-New
    SOURCE_GROUP "Components\\\\Weapons"
		"Components/Weapons/Pistol.cpp"
		"Components/Weapons/Rifle.cpp"
		"Components/Weapons/Shotgun.cpp"
		"Components/Weapons/Pistol.h"
		"Components/Weapons/Rifle.h"
		"Components/Weapons/Shotgun.h"
)
add_sources("FlowNodes_uber.cpp"
    PROJECTS GameSDK-New
    SOURCE_GROUP "FlowNodes"
		"FlowNodes/AreaTriggerNode.cpp"
		"FlowNodes/AreaTriggerNode.h"
)
add_sources("ProcClips_uber.cpp"
    PROJECTS GameSDK-New
    SOURCE_GROUP "ProcClips"
		"ProcClips/ProceduralClipRagdoll.cpp"
		"ProcClips/ProceduralContextRagdoll.cpp"
		"ProcClips/ProceduralWeaponAnimation.cpp"
		"ProcClips/ProceduralWeaponClip.cpp"
		"ProcClips/ProceduralWeaponContext.cpp"
		"ProcClips/WeaponBumpOffset.cpp"
		"ProcClips/WeaponLookOffset.cpp"
		"ProcClips/WeaponOffset.cpp"
		"ProcClips/WeaponOffsetInput.cpp"
		"ProcClips/WeaponRecoilOffset.cpp"
		"ProcClips/WeaponStrafeOffset.cpp"
		"ProcClips/WeaponZoomOffset.cpp"
		"ProcClips/ProceduralContextRagdoll.h"
		"ProcClips/ProceduralWeaponAnimation.h"
		"ProcClips/ProceduralWeaponContext.h"
		"ProcClips/WeaponBumpOffset.h"
		"ProcClips/WeaponLookOffset.h"
		"ProcClips/WeaponOffset.h"
		"ProcClips/WeaponOffsetInput.h"
		"ProcClips/WeaponRecoilOffset.h"
		"ProcClips/WeaponStrafeOffset.h"
		"ProcClips/WeaponZoomOffset.h"
)
add_sources("Schematyc_uber.cpp"
    PROJECTS GameSDK-New
    SOURCE_GROUP "Schematyc"
		"Schematyc/CustomSchematycFunctions.cpp"
)
add_sources("UI_uber.cpp"
    PROJECTS GameSDK-New
    SOURCE_GROUP "UI"
		"UI/Option.cpp"
		"UI/ProfileOptions.cpp"
		"UI/Option.h"
		"UI/ProfileOptions.h"
)
add_sources("Utility_uber.cpp"
    PROJECTS GameSDK-New
    SOURCE_GROUP "Utility"
		"Utility/CryHash.cpp"
		"Utility/Wiggle.cpp"
		"Utility/CryDebugLog.h"
		"Utility/CryHash.h"
		"Utility/DoubleLinkedList.h"
		"Utility/Hermite.h"
		"Utility/MaskedVar.h"
		"Utility/Wiggle.h"
)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/CVarOverrides.h")
    add_sources("NoUberFile"
        PROJECTS Game
        SOURCE_GROUP "Root"
            "CVarOverrides.h"
    )
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/EngineDefineOverrides.h")
    add_sources("NoUberFile"
        PROJECTS Game
        SOURCE_GROUP "Root"
            "EngineDefineOverrides.h"
    )
endif()
end_sources()

CryGameModule(GameSDK-New FORCE_SHARED PCH "StdAfx.cpp" SOLUTION_FOLDER "Project")

target_include_directories(${THIS_PROJECT}
PRIVATE
    "${CRYENGINE_DIR}/Code/CryEngine/CryCommon"
    "${CRYENGINE_DIR}/Code/CryEngine/CryAction"
    "${CRYENGINE_DIR}/Code/CryEngine/CrySchematyc/Core/Interface"
    "${CRYENGINE_DIR}/Code/CryPlugins/CryDefaultEntities/Module"
)

if(CMAKE_CXX_COMPILER_ID MATCHES "[Cc]lang")
    target_compile_options(${THIS_PROJECT} PRIVATE
        -Wno-unused-variable
        -Wno-reorder
        -Wno-unknown-pragmas
        -Wno-parentheses
        -Wno-switch
        -Wno-format
        -Wno-dynamic-class-memaccess
        -Wno-unused-private-field
        -Wno-unused-value
        -Wno-invalid-offsetof
        -Wno-multichar
        -Wno-char-subscripts
        -Wno-null-conversion
        -Wno-empty-body
        -Wno-unused-lambda-capture
        -Wno-unused-function
        -Wno-tautological-constant-out-of-range-compare
    )
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(${THIS_PROJECT} PRIVATE
        -Wno-unused-function
        -Wno-unused-value
        -Wno-unused-variable
        -Wno-aligned-new
        -Wno-int-in-bool-context
        -Wno-invalid-offsetof
        -Wno-comment
        -Wno-sign-compare
        -Wno-unused-but-set-variable
        -Wno-maybe-uninitialized
        -Wno-misleading-indentation
        -Wno-unused-result
        -Wno-unknown-pragmas
        -Wno-multichar
        -Wno-strict-aliasing
        -Wno-char-subscripts
        -Wno-conversion-null
        -Wno-reorder
        -Wno-parentheses
        -Wno-format
        -Wno-switch
    )
endif()


if(OPTION_ENGINE)
    if(NOT EXISTS "${CRYENGINE_DIR}/Code/Sandbox/EditorQt")
        add_library(Editor STATIC "${CRYENGINE_DIR}/Code/CryEngine/CryCommon/CryCore/Platform/platform.h")
        set_target_properties(Editor PROPERTIES LINKER_LANGUAGE CXX)
        if (WIN32)
            set_visual_studio_debugger_command(Editor "${CRYENGINE_DIR}/bin/win_x64/Sandbox.exe" "-project \"${PROJECT_DIR}/GameSDK-New.cryproject\"")
        endif()
    endif()
else()
    add_library(GameLauncher STATIC "${CRYENGINE_DIR}/Code/CryEngine/CryCommon/CryCore/Platform/platform.h")
    set_target_properties(GameLauncher PROPERTIES LINKER_LANGUAGE CXX)
    if (WIN32)
        set_visual_studio_debugger_command(GameLauncher "${CRYENGINE_DIR}/bin/win_x64/GameLauncher.exe" "-project \"${PROJECT_DIR}/GameSDK-New.cryproject\"")
    endif()

    add_library(Editor STATIC "${CRYENGINE_DIR}/Code/CryEngine/CryCommon/CryCore/Platform/platform.h")
    set_target_properties(Editor PROPERTIES LINKER_LANGUAGE CXX)
    if (WIN32)
        set_visual_studio_debugger_command(Editor "${CRYENGINE_DIR}/bin/win_x64/Sandbox.exe" "-project \"${PROJECT_DIR}/GameSDK-New.cryproject\"")
    endif()

    add_library(GameServer STATIC "${CRYENGINE_DIR}/Code/CryEngine/CryCommon/CryCore/Platform/platform.h")
    set_target_properties(GameServer PROPERTIES LINKER_LANGUAGE CXX)
    if (WIN32)
        set_visual_studio_debugger_command(GameServer "${CRYENGINE_DIR}/bin/win_x64/Game_Server.exe" "-project \"${PROJECT_DIR}/GameSDK-New.cryproject\"")
    endif()
endif()

# Set StartUp project in Visual Studio
set_solution_startup_target(GameLauncher)

if (WIN32)
    set_visual_studio_debugger_command( ${THIS_PROJECT} "${CRYENGINE_DIR}/bin/win_x64/GameLauncher.exe" "-project \"${PROJECT_DIR}/GameSDK-New.cryproject\"" )
endif()

#BEGIN-CUSTOM
# Make any custom changes here, modifications outside of the block will be discarded on regeneration.
#END-CUSTOM