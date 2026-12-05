#include "ActorBridge.h"

namespace
{
	static void RegisterActorBridgeComponent(Schematyc::IEnvRegistrar& registrar)
	{
		Schematyc::CEnvRegistrationScope scope = registrar.Scope(IEntity::GetEntityScopeGUID());
		{
			Schematyc::CEnvRegistrationScope componentScope = scope.Register(SCHEMATYC_MAKE_ENV_COMPONENT(CActionBridgeActorComponent));
		}
	}

	CRY_STATIC_AUTO_REGISTER_FUNCTION(&RegisterActorBridgeComponent);
}

CActionBridgeActorComponent::CActionBridgeActorComponent() 
{

}

CActionBridgeActorComponent::~CActionBridgeActorComponent() 
{

}