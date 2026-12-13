#pragma once

#include "StdAfx.h"

struct SCVars
{
	int g_godMode;

	float cl_speedToBobFactor;
	float cl_bobWidth;
	float cl_bobHeight;
	float cl_bobSprintMultiplier;
	float cl_bobVerticalMultiplier;
	float cl_bobMaxHeight;
	float cl_strafeHorzScale;

public:
	void InitCVars(IConsole *pConsole);
	void InitCCmds(IConsole *pConsole);

protected:
	static void CmdKill(IConsoleCmdArgs* pArgs);
};