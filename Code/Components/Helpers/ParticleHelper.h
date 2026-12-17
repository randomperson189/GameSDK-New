#pragma once

#include <CryCore/StaticInstanceList.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <CrySchematyc/Utils/SharedString.h>

#include <DefaultComponents/Effects/ParticleComponent.h>

////////////////////////////////////////////////////////
// Physicalized bullet shot from weaponry, expires on collision with another object
////////////////////////////////////////////////////////
class CParticleHelperComponent final : public IEntityComponent
{
public:
	CParticleHelperComponent();
	virtual ~CParticleHelperComponent();

	// IEntityComponent
	virtual void Initialize() override;

	// Reflect type to set a unique identifier for this component
	static void ReflectType(Schematyc::CTypeDesc<CParticleHelperComponent>& desc)
	{
		desc.SetGUID("{8F1BC066-5A60-4D96-9638-D98BA360AB0B}"_cry_guid);

		desc.SetEditorCategory("Helpers");
		desc.SetLabel("Particle Helper");
		desc.SetDescription("Component to help with particles");
		desc.SetComponentFlags({ IEntityComponent::EFlags::Singleton });
	}
	// ~IEntityComponent

	void CreateParticleOneShot(Schematyc::ParticleEffectName effect, CryTransform::CTransform transform, Schematyc::ExplicitEntityId parentEntity, CryTransform::CTransform parentOffset, Schematyc::CSharedString attachmentName, int animComponentIndex, int killTime);
	void CreateLegacyParticleOneShot(Schematyc::CSharedString effect, CryTransform::CTransform transform, Schematyc::ExplicitEntityId parentEntity, CryTransform::CTransform parentOffset, Schematyc::CSharedString attachmentName, int animComponentIndex, int killTime);
};