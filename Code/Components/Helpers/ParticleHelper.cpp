#include "StdAfx.h"
#include "ParticleHelper.h"
#include "Components/KillTimer.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/Elements/EnvFunction.h>
#include <CrySchematyc/Env/Elements/EnvSignal.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>

#include <CryParticleSystem/ParticleParams.h>

namespace
{
	static void RegisterParticleHelperComponent(Schematyc::IEnvRegistrar& registrar)
	{
		Schematyc::CEnvRegistrationScope scope = registrar.Scope(IEntity::GetEntityScopeGUID());
		{
			Schematyc::CEnvRegistrationScope componentScope = scope.Register(SCHEMATYC_MAKE_ENV_COMPONENT(CParticleHelperComponent));

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CParticleHelperComponent::CreateParticleOneShot, "{E9E50D92-B6F0-487D-BA79-91A2B117E9E3}"_cry_guid, "CreateParticleOneShot");
				pFunction->BindInput(1, 'efct', "Effect", nullptr);
				pFunction->BindInput(2, 'tran', "Transform", nullptr);
				pFunction->BindInput(3, 'prnt', "Parent Entity", nullptr);
				pFunction->BindInput(4, 'poff', "Parent Offset", nullptr);
				pFunction->BindInput(5, 'atcn', "Attachment Name", nullptr);
				pFunction->BindInput(6, 'aci', "Anim Component Index", nullptr);
				pFunction->BindInput(7, 'kill', "Kill Time", "Set this to your particle's life time", 1);
				componentScope.Register(pFunction);
			}
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CParticleHelperComponent::CreateLegacyParticleOneShot, "{911812C0-3EFD-451E-8CB8-7ED198EE3659}"_cry_guid, "CreateLegacyParticleOneShot");
				pFunction->BindInput(1, 'efct', "Effect", nullptr);
				pFunction->BindInput(2, 'tran', "Transform", nullptr);
				pFunction->BindInput(3, 'prnt', "Parent Entity", nullptr);
				pFunction->BindInput(4, 'poff', "Parent Offset", nullptr);
				pFunction->BindInput(5, 'atcn', "Attachment Name", nullptr);
				pFunction->BindInput(6, 'aci', "Anim Component Index", nullptr);
				pFunction->BindInput(7, 'kill', "Kill Time", "Set this to your particle's life time", 1);
				componentScope.Register(pFunction);
			}
		}
	}

	CRY_STATIC_AUTO_REGISTER_FUNCTION(&RegisterParticleHelperComponent);
}

CParticleHelperComponent::CParticleHelperComponent()
{
}

CParticleHelperComponent::~CParticleHelperComponent()
{
}

void CParticleHelperComponent::Initialize()
{
}

void CParticleHelperComponent::CreateParticleOneShot(Schematyc::ParticleEffectName effect, CryTransform::CTransform transform, Schematyc::ExplicitEntityId parentEntity, CryTransform::CTransform parentOffset, Schematyc::CSharedString attachmentName, int animComponentIndex, int killTime)
{
	if (IParticleEffect* pEffect = gEnv->pParticleManager->FindEffect(effect.value, "effect"))
	{
		SEntitySpawnParams params;
		params.sName = "ParticleEffect";
		params.vPosition = transform.GetTranslation();
		params.qRotation = transform.GetRotation().ToQuat();

		if (IEntity* pEntity = gEnv->pEntitySystem->SpawnEntity(params))
		{
			if (IEntity* pParentEntity = gEnv->pEntitySystem->GetEntity(static_cast<EntityId>(parentEntity)))
			{
				if (CKillTimerComponent* pKillTimer = pEntity->CreateComponent<CKillTimerComponent>())
				{
					pKillTimer->SetTimer(1, killTime * 1000);

					if (Cry::DefaultComponents::CParticleComponent* pParticleComponent = pEntity->CreateComponent<Cry::DefaultComponents::CParticleComponent>())
					{
						bool foundAttachment = false;

						// Array to store all components of this type
						DynArray<IEntityComponent*> components;
						m_pEntity->GetComponentsByTypeId("{3CD5DDC5-EE15-437F-A997-79C2391537FE}"_cry_guid, components);

						if (Cry::DefaultComponents::CAdvancedAnimationComponent* animationComponent = static_cast<Cry::DefaultComponents::CAdvancedAnimationComponent*>(components[animComponentIndex]))
						{
							if (ICharacterInstance* pCharInstance = animationComponent->GetCharacter())
							{
								if (IAttachmentManager* pAttachmentMgr = pCharInstance->GetIAttachmentManager())
								{
									if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName(attachmentName.c_str()))
									{
										pKillTimer->animComponent = animationComponent;
										pKillTimer->attachmentName = attachmentName;

										foundAttachment = true;
									}
								}
							}
						}

						if (!foundAttachment)
						{
							pParentEntity->AttachChild(pEntity);
							pEntity->SetWorldTM(pParentEntity->GetWorldTM());
							pEntity->SetLocalTM(parentOffset.ToMatrix34());
						}

						pParticleComponent->SetEffectName(effect.value);
						pParticleComponent->LoadEffect(true);
					}
				}
			}
		}
	}
}

void CParticleHelperComponent::CreateLegacyParticleOneShot(Schematyc::CSharedString effect, CryTransform::CTransform transform, Schematyc::ExplicitEntityId parentEntity, CryTransform::CTransform parentOffset, Schematyc::CSharedString attachmentName, int animComponentIndex, int killTime)
{
	if (IParticleEffect* pEffect = gEnv->pParticleManager->FindEffect(effect.c_str(), "effect"))
	{
		SEntitySpawnParams params;
		params.sName = "ParticleEffect";
		params.vPosition = transform.GetTranslation();
		params.qRotation = transform.GetRotation().ToQuat();

		if (IEntity* pEntity = gEnv->pEntitySystem->SpawnEntity(params))
		{
			if (IEntity* pParentEntity = gEnv->pEntitySystem->GetEntity(static_cast<EntityId>(parentEntity)))
			{
				if (CKillTimerComponent* pKillTimer = pEntity->CreateComponent<CKillTimerComponent>())
				{
					pKillTimer->parentEntity = pParentEntity->GetId();
					pKillTimer->SetTimer(1, killTime * 1000);

					ParticleParams params;
					SpawnParams sparams;

					if (IParticleEmitter* pEmitter = gEnv->p3DEngine->GetParticleManager()->CreateEmitter(transform.GetTranslation(), params, &sparams))
					{
						pEmitter->SetEffect(pEffect);
						pKillTimer->PFX1Emitter = pEmitter;

						bool foundAttachment = false;

						// Array to store all components of this type
						DynArray<IEntityComponent*> components;
						pParentEntity->GetComponentsByTypeId("{3CD5DDC5-EE15-437F-A997-79C2391537FE}"_cry_guid, components);

						// Try to do attachment positioning first
						if (Cry::DefaultComponents::CAdvancedAnimationComponent* animationComponent = static_cast<Cry::DefaultComponents::CAdvancedAnimationComponent*>(components[animComponentIndex]))
						{
							if (ICharacterInstance* pCharInstance = animationComponent->GetCharacter())
							{
								if (IAttachmentManager* pAttachmentMgr = pCharInstance->GetIAttachmentManager())
								{
									if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName(attachmentName.c_str()))
									{
										pKillTimer->animComponent = animationComponent;
										pKillTimer->attachmentName = attachmentName;

										foundAttachment = true;
									}
								}
							}
						}

						// Attachment not found, go to parent + offset positioning
						if (!foundAttachment)
						{
							pParentEntity->AttachChild(pEntity);
							pEntity->SetWorldTM(pParentEntity->GetWorldTM());
							pEntity->SetLocalTM(parentOffset.ToMatrix34());
						}

						pEmitter->EmitParticle();
					}
				}
			}
		}
	}
}
