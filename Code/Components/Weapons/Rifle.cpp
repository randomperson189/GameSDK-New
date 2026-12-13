#include "StdAfx.h"
#include "Rifle.h"

namespace
{
	static void RegisterRifleBehaviorComponent(Schematyc::IEnvRegistrar& registrar)
	{
		Schematyc::CEnvRegistrationScope scope = registrar.Scope(IEntity::GetEntityScopeGUID());
		{
			Schematyc::CEnvRegistrationScope componentScope = scope.Register(SCHEMATYC_MAKE_ENV_COMPONENT(CRifleBehaviorComponent));
		}
	}

	CRY_STATIC_AUTO_REGISTER_FUNCTION(&RegisterRifleBehaviorComponent);
}

CRifleBehaviorComponent::CRifleBehaviorComponent() 
{
}

CRifleBehaviorComponent::~CRifleBehaviorComponent()
{
}

void CRifleBehaviorComponent::Initialize()
{
}

/*Cry::Entity::EventFlags CRifleBehaviorComponent::GetEventMask() const
{
}

void CRifleBehaviorComponent::ProcessEvent(const SEntityEvent & event)
{
}*/

void CRifleBehaviorComponent::Equip()
{

}
void CRifleBehaviorComponent::Holster()
{

}

void CRifleBehaviorComponent::Reload()
{

}

void CRifleBehaviorComponent::StartFire()
{
	/*if (IEntity* owner = gEnv->pEntitySystem->GetEntity(m_Owner))
	{
		if (auto* playercomp = owner->GetComponent<CPlayerComponent>())
		{
			// Define the animation component's interface ID (from ReflectType)
			const CryInterfaceID animComponentID = "{3CD5DDC5-EE15-437F-A997-79C2391537FE}"_cry_guid;

			// Array to store all components of this type
			DynArray<IEntityComponent*> components;
			owner->GetComponentsByTypeId(animComponentID, components);

			// Get the advanced animation components, responsible for updating Mannequin and animating the player
			if (components.size() > 0)
			{
				if (Cry::DefaultComponents::CAdvancedAnimationComponent* m_pAnimationComponent3P = static_cast<Cry::DefaultComponents::CAdvancedAnimationComponent*>(components[0]))
				{
					m_pAnimationComponent3P->SetTag("SDKRifle", true);
				}
			}
			if (components.size() > 1)
			{
				if (Cry::DefaultComponents::CAdvancedAnimationComponent* m_pAnimationComponent1P = static_cast<Cry::DefaultComponents::CAdvancedAnimationComponent*>(components[1]))
				{
					m_pAnimationComponent1P->SetTag("SDKRifle", true);
				}
			}

			playercomp->QueueFragmentOnScope("select", EPlayerScopes::Scope_2, 99, false);
		}
	}

	CryLogAlways("Rifle fired from C++");*/
}
void CRifleBehaviorComponent::StopFire()
{

}

void CRifleBehaviorComponent::StartAltFire()
{

}
void CRifleBehaviorComponent::StopAltFire()
{

}