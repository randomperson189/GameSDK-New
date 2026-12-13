#pragma once

#include "Components/WeaponBehavior.h"

class CRifleBehaviorComponent : public CWeaponBehaviorComponent
{
public:
	CRifleBehaviorComponent();
	virtual ~CRifleBehaviorComponent();

	// IEntityComponent
	virtual void Initialize() override;

	/*virtual Cry::Entity::EventFlags GetEventMask() const override;
	virtual void ProcessEvent(const SEntityEvent& event) override;*/

	static void ReflectType(Schematyc::CTypeDesc<CRifleBehaviorComponent>& desc)
	{
		desc.SetGUID("{EEA7B8B2-397F-4F13-86AA-DE21A17F4A80}"_cry_guid);

		desc.SetEditorCategory("Gameplay");
		desc.SetLabel("Rifle");
		desc.SetDescription("Component for C++ Rifle behavior");
		desc.SetComponentFlags({ IEntityComponent::EFlags::HideFromInspector, IEntityComponent::EFlags::Singleton });
		desc.AddBase<CWeaponBehaviorComponent>();
	}
	// ~IEntityComponent

	virtual void Equip() override;
	virtual void Holster() override;

	virtual void Reload() override;

	virtual void StartFire() override;
	virtual void StopFire() override;

	virtual void StartAltFire() override;
	virtual void StopAltFire() override;
};