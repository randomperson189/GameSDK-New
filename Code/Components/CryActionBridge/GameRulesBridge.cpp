#include "GameRulesBridge.h"

namespace
{
	static void RegisterActionBridgeGameRulesComponent(Schematyc::IEnvRegistrar& registrar)
	{
		Schematyc::CEnvRegistrationScope scope = registrar.Scope(IEntity::GetEntityScopeGUID());
		{
			Schematyc::CEnvRegistrationScope componentScope = scope.Register(SCHEMATYC_MAKE_ENV_COMPONENT(CActionBridgeGameRulesComponent));
		}
	}

	CRY_STATIC_AUTO_REGISTER_FUNCTION(&RegisterActionBridgeGameRulesComponent);
}

CActionBridgeGameRulesComponent::CActionBridgeGameRulesComponent() 
{

}

CActionBridgeGameRulesComponent::~CActionBridgeGameRulesComponent() 
{

}