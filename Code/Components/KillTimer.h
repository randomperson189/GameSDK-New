#pragma once

#include <CryCore/StaticInstanceList.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CrySchematyc/Utils/SharedString.h>

#include <DefaultComponents/Geometry/AdvancedAnimationComponent.h>

////////////////////////////////////////////////////////
// Physicalized bullet shot from weaponry, expires on collision with another object
////////////////////////////////////////////////////////
class CKillTimerComponent final : public IEntityComponent
{
public:
	CKillTimerComponent();
	virtual ~CKillTimerComponent();

	// IEntityComponent
	virtual void Initialize() override;

	// Reflect type to set a unique identifier for this component
	static void ReflectType(Schematyc::CTypeDesc<CKillTimerComponent>& desc)
	{
		desc.SetGUID("{371EE2E9-9671-43EA-A776-9A7D4CF0A0AF}"_cry_guid);

		desc.SetComponentFlags({ IEntityComponent::EFlags::Singleton });
	}
	
	virtual Cry::Entity::EventFlags GetEventMask() const override;

	virtual void ProcessEvent(const SEntityEvent& event) override;
	// ~IEntityComponent

	//CryTransform::CTransform offset;
	//EntityId parentEntity;
	Cry::DefaultComponents::CAdvancedAnimationComponent* animComponent;
	Schematyc::CSharedString attachmentName;

	IParticleEmitter* PFX1Emitter;
};