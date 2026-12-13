#include "GameCVars.h"
#include <CrySystem/ConsoleRegistration.h>

// game related cvars must start with an g_
// game server related cvars must start with sv_
// game client related cvars must start with cl_
// no other types of cvars are allowed to be defined here!
void SCVars::InitCVars(IConsole * pConsole)
{
	REGISTER_CVAR(g_godMode, 0, VF_CHEAT, "God Mode");
	REGISTER_CVAR(cl_speedToBobFactor, 0.35f, 0, "Frequency of bobbing effect based on players speed");
	REGISTER_CVAR(cl_bobWidth, 0.025f, 0, "Desired amount of horizontal camera movement while the player is moving");
	REGISTER_CVAR(cl_bobHeight, 0.04f, 0, "Desired amount of vertical camera movement while the player is moving. Value cannot be larger than cl_bobMaxHeight");
	REGISTER_CVAR(cl_bobSprintMultiplier, 1.5f, 0, "Multiplier to add additional camera bobbing while player is sprinting");
	REGISTER_CVAR(cl_bobVerticalMultiplier, 4.0f, 0, "Multiplier to add additional camera bobbing while the player is moving vertically");
	REGISTER_CVAR(cl_bobMaxHeight, 0.08f, 0, "Clamps the maximum amount of vertical camera movement while the player is moving at maximum speed");
	REGISTER_CVAR(cl_strafeHorzScale, 0.05f, 0, "Desired amount of horizontal camera movement while the player is strafing");
}

void SCVars::InitCCmds(IConsole * pConsole)
{
	REGISTER_COMMAND("kill", CmdKill, VF_RESTRICTEDMODE, "Kills the player.");
}

void SCVars::CmdKill(IConsoleCmdArgs * pArgs)
{
	CryLogAlways("TEST!!!!!!!");
}