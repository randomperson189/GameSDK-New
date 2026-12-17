#include "Weapon.h"
#include "WeaponBehavior.h"
#include <DefaultComponents/Input/InputComponent.h>
#include <CryParticleSystem/ParticleParams.h>

namespace
{
	static void RegisterWeaponComponent(Schematyc::IEnvRegistrar& registrar)
	{
		Schematyc::CEnvRegistrationScope scope = registrar.Scope(IEntity::GetEntityScopeGUID());
		{
			Schematyc::CEnvRegistrationScope componentScope = scope.Register(SCHEMATYC_MAKE_ENV_COMPONENT(CWeaponComponent));

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CWeaponComponent::SetMesh, "{92A2650A-0917-45D0-AAB1-50180C4FACD7}"_cry_guid, "SetMesh");
				pFunction->BindInput(1, 'fpth', "FilePath", "Mesh File Path");
				pFunction->SetFlags({ Schematyc::EEnvFunctionFlags::Construction });
				componentScope.Register(pFunction);
			}
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CWeaponComponent::SetAnimationMesh, "{029F2E59-04B7-4388-864D-C5F1B84217AA}"_cry_guid, "SetAnimatedMesh");
				pFunction->BindInput(1, 'fpth', "FilePath", "Animation Mesh File Path");
				pFunction->SetFlags({ Schematyc::EEnvFunctionFlags::Construction });
				componentScope.Register(pFunction);
			}
			/*{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CWeaponComponent::SetMeshTransform, "{BEB132ED-EC95-49C3-9D07-931F509DF270}"_cry_guid, "SetMeshTransform");
				pFunction->BindInput(1, 'tr', "Transform", "Transform");
				pFunction->SetFlags({ Schematyc::EEnvFunctionFlags::Construction });
				componentScope.Register(pFunction);
			}*/
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CWeaponComponent::SetAnimationDatabase, "{9B3D2F78-4B00-438C-830D-7626E471554F}"_cry_guid, "SetAnimationDatabase");
				pFunction->BindInput(1, 'fpth', "FilePath", "Animation Database File Path");
				pFunction->SetFlags({ Schematyc::EEnvFunctionFlags::Construction });
				componentScope.Register(pFunction);
			}

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CWeaponComponent::SetDisplayName, "{E12F467B-7380-4EAA-A642-0300462643B2}"_cry_guid, "SetDisplayName");
				pFunction->BindInput(1, 'name', "Name", "Name");
				pFunction->SetFlags({ Schematyc::EEnvFunctionFlags::Construction });
				componentScope.Register(pFunction);
			}
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CWeaponComponent::SetWeaponType, "{3B1864EC-427A-4E58-B5A1-C6ADB3540746}"_cry_guid, "SetWeaponType");
				pFunction->BindInput(1, 'name', "Name", "Name");
				pFunction->SetFlags({ Schematyc::EEnvFunctionFlags::Construction });
				componentScope.Register(pFunction);
			}
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CWeaponComponent::SetAnimationCodeName, "{BBEB37A5-138A-44FB-B86F-BBE7DF6EFCB2}"_cry_guid, "SetAnimationCodeName");
				pFunction->BindInput(1, 'name', "Name", "Name");
				pFunction->SetFlags({ Schematyc::EEnvFunctionFlags::Construction });
				componentScope.Register(pFunction);
			}

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CWeaponComponent::QueueFragmentOnScopes, "{2AF3E2BA-93E9-423C-A6C9-73909BF9CDF6}"_cry_guid, "QueueFragmentOnScopes");
				pFunction->BindInput(1, 'frag', "Fragment Name");
				pFunction->BindInput(2, 'tru', "Override Previous Fragment");
				pFunction->SetFlags({ Schematyc::EEnvFunctionFlags::Construction });
				componentScope.Register(pFunction);
			}

			/*{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CWeaponComponent::DoMuzzleFlash, "{4D2028AA-EA82-4E14-B615-5D61B4AEB4E7}"_cry_guid, "DoMuzzleFlash");
				componentScope.Register(pFunction);
			}*/
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CWeaponComponent::DoLegacyPFX1MuzzleFlash, "{470B8312-2FA5-4981-8CC4-0DABBCB8D9B8}"_cry_guid, "DoLegacyPFX1MuzzleFlash");
				componentScope.Register(pFunction);
			}

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CWeaponComponent::SetMuzzleFlashOffset3P, "{0B235A0D-D65B-4319-A978-0C8B4E9A3E46}"_cry_guid, "SetMuzzleFlashOffset3P");
				pFunction->BindInput(1, 'tran', "Transform", "Transform");
				pFunction->SetFlags({ Schematyc::EEnvFunctionFlags::Construction });
				componentScope.Register(pFunction);
			}

			componentScope.Register(SCHEMATYC_MAKE_ENV_SIGNAL(CWeaponComponent::SEquip));
			componentScope.Register(SCHEMATYC_MAKE_ENV_SIGNAL(CWeaponComponent::SHolster));

			componentScope.Register(SCHEMATYC_MAKE_ENV_SIGNAL(CWeaponComponent::SReload));

			componentScope.Register(SCHEMATYC_MAKE_ENV_SIGNAL(CWeaponComponent::SStartFire));
			componentScope.Register(SCHEMATYC_MAKE_ENV_SIGNAL(CWeaponComponent::SStopFire));

			componentScope.Register(SCHEMATYC_MAKE_ENV_SIGNAL(CWeaponComponent::SStartAltFire));
			componentScope.Register(SCHEMATYC_MAKE_ENV_SIGNAL(CWeaponComponent::SStopAltFire));
		}
	}

	CRY_STATIC_AUTO_REGISTER_FUNCTION(&RegisterWeaponComponent);
}

CWeaponComponent::CWeaponComponent() 
{

}

CWeaponComponent::~CWeaponComponent() 
{
}

static void ReflectType(Schematyc::CTypeDesc<CWeaponComponent::SHolster>& desc)
{
	desc.SetGUID("{BCF9AA3F-8FD1-4F8C-A66B-B73C6E23F19B}"_cry_guid);
	desc.SetLabel("Holster");
}

static void ReflectType(Schematyc::CTypeDesc<CWeaponComponent::SEquip>& desc)
{
	desc.SetGUID("{5F201F39-B6FE-434B-80A6-ED38896781DE}"_cry_guid);
	desc.SetLabel("Equip");
}

static void ReflectType(Schematyc::CTypeDesc<CWeaponComponent::SReload>& desc)
{
	desc.SetGUID("{79BA51DD-BE6E-4DD7-9E1D-7D46A6BDACD7}"_cry_guid);
	desc.SetLabel("Reload");
}

static void ReflectType(Schematyc::CTypeDesc<CWeaponComponent::SStartFire>& desc)
{
	desc.SetGUID("{2116C7EC-CBCA-46A9-A4D9-68EB37DFEF15}"_cry_guid);
	desc.SetLabel("Start Fire");
}
static void ReflectType(Schematyc::CTypeDesc<CWeaponComponent::SStopFire>& desc)
{
	desc.SetGUID("{0D1BA24E-E29D-4B4F-AA3B-1043E6CE6430}"_cry_guid);
	desc.SetLabel("Stop Fire");
}

static void ReflectType(Schematyc::CTypeDesc<CWeaponComponent::SStartAltFire>& desc)
{
	desc.SetGUID("{13C1835A-29CD-4E9A-BCCD-537ED14C3B68}"_cry_guid);
	desc.SetLabel("Start AltFire");
}
static void ReflectType(Schematyc::CTypeDesc<CWeaponComponent::SStopAltFire>& desc)
{
	desc.SetGUID("{51F0A319-4A79-4D9B-96ED-B8DD1C2EB365}"_cry_guid);
	desc.SetLabel("Stop AltFire");
}

void CWeaponComponent::Initialize()
{
	m_pMeshComponent = m_pEntity->GetOrCreateComponent<Cry::DefaultComponents::CStaticMeshComponent>();
	m_pAnimationComponent = m_pEntity->GetOrCreateComponent<Cry::DefaultComponents::CAdvancedAnimationComponent>();
	m_pItemComponent = m_pEntity->GetOrCreateComponent<CItemComponent>();
	
	// Setup legacy PFX1 emitters
	if (IParticleEffect* pEffect1P = gEnv->pParticleManager->FindEffect("weapon_fx.pistol.muzzle_flash.muzzle_flash_fp", "1PMF"))
	{
		ParticleParams params;
		SpawnParams sparams;

		m_pPFX1MuzzleFlashEmitter1P = gEnv->p3DEngine->GetParticleManager()->CreateEmitter(Vec3(0, 0, 0), params, &sparams);
		m_pPFX1MuzzleFlashEmitter1P->SetEffect(pEffect1P);
		m_pPFX1MuzzleFlashEmitter1P->SetLocation(QuatTS(m_pEntity->GetWorldTM()));
	}
	if (IParticleEffect* pEffect3P = gEnv->pParticleManager->FindEffect("weapon_fx.pistol.muzzle_flash.muzzle_flash_tp", "3PMF"))
	{
		m_pPFX1MuzzleFlashEmitter3P = m_pEntity->GetParticleEmitter(m_pEntity->LoadParticleEmitter(-1, pEffect3P));
		m_pPFX1MuzzleFlashEmitter3P->SetEffect(pEffect3P);
	}
}

Cry::Entity::EventFlags CWeaponComponent::GetEventMask() const 
{
	return
		Cry::Entity::EEvent::TimerExpired |
		Cry::Entity::EEvent::Update |
		Cry::Entity::EEvent::Reset |
		Cry::Entity::EEvent::Remove;
}

void CWeaponComponent::ProcessEvent(const SEntityEvent& event) 
{
	switch (event.event)
	{
	case Cry::Entity::EEvent::TimerExpired:
	{
		switch (event.nParam[0])
		{
		case 1:
		{

		}
		break;
		}
	}
	break;
	case Cry::Entity::EEvent::Update:
	{
		// Set 1P emitter location to the weapon's muzzleflash attachment
		if (m_pAnimationComponent)
		{
			if (ICharacterInstance* pCharInstance = m_pAnimationComponent->GetCharacter())
			{
				if (IAttachmentManager* pAttachmentMgr = pCharInstance->GetIAttachmentManager())
				{
					if (IAttachment* pMuzzleAttachment = pAttachmentMgr->GetInterfaceByName(MuzzleFlashAttachment1P.c_str()))
					{
						if (m_pPFX1MuzzleFlashEmitter1P)
						{
							QuatTS muzzleTM = pMuzzleAttachment->GetAttWorldAbsolute();

							m_pPFX1MuzzleFlashEmitter1P->SetLocation(muzzleTM);
						}
					}
				}
			}
		}
	}
	break;
	case Cry::Entity::EEvent::Remove:
	{
		// Remove the Audio context from the weapon
		IMannequin &mannequinSys = gEnv->pGameFramework->GetMannequinInterface();
		IAnimationDatabaseManager& animationDatabaseManager = mannequinSys.GetAnimationDatabaseManager();

		const SControllerDef* pControllerDef = animationDatabaseManager.LoadControllerDef(m_pAnimationComponent->GetControllerDefinitionFile());
		const TagID scopeContextSound = pControllerDef->m_scopeContexts.Find("Audio");

		if (m_pAnimationComponent)
		{
			if (IActionController* pActionController = m_pAnimationComponent->GetActionController())
			{
				pActionController->ClearScopeContext(scopeContextSound);
			}
		}
	}
	break;
	}
}

void CWeaponComponent::QueueFragmentOnScopes(Schematyc::CSharedString fragment, bool trumpPreviousFragment)
{
	if (!m_pAnimationComponent || !m_pAnimationComponent->GetCharacter())
		return;

	if (trumpPreviousFragment)
	{
		m_pWeaponPriority++;
	}

	if (m_pWeaponAction) 
	{ 
		m_pWeaponAction->Stop(); 
	}

	TagState fragTags;
	if (const CTagDefinition* pFragTagDef = m_pAnimationComponent->GetActionController()->GetTagDefinition(m_pAnimationComponent->GetFragmentId(fragment.c_str())))
	{
		pFragTagDef->Set(fragTags, pFragTagDef->Find("first"), true);
	}

	m_pWeaponAction = new TAction<SAnimationContext>(m_pWeaponPriority, m_pAnimationComponent->GetFragmentId(fragment.c_str()), fragTags, 0U, EPlayerScopes::Scope_10, 0U);

	m_pAnimationComponent->QueueCustomFragment(*m_pWeaponAction);
}

void CWeaponComponent::DoMuzzleFlash(Schematyc::ParticleEffectName effectName)
{
	/*if (m_pPFX2MuzzleFlashComponent1P)
	{
		m_pPFX2MuzzleFlashComponent1P->SetEffectName(effectName.value);
		m_pPFX2MuzzleFlashComponent1P->LoadEffect(true);
	}
	if (m_pPFX2MuzzleFlashComponent3P)
	{
		m_pPFX2MuzzleFlashComponent3P->SetEffectName(effectName.value);
		m_pPFX2MuzzleFlashComponent3P->LoadEffect(true);
	}*/
}

void CWeaponComponent::DoLegacyPFX1MuzzleFlash()
{
	if (IEntity* pOwner = gEnv->pEntitySystem->GetEntity((EntityId)m_pItemComponent->GetOwner()))
	{
		if (auto* pPlayerComponent = pOwner->GetComponent<CPlayerComponent>())
		{
			if (pPlayerComponent->IsLocalClient() && !pPlayerComponent->m_bIsThirdPersonCamera)
			{
				if (m_pAnimationComponent)
				{
					if (ICharacterInstance* pCharInstance = m_pAnimationComponent->GetCharacter())
					{
						if (IAttachmentManager* pAttachmentMgr = pCharInstance->GetIAttachmentManager())
						{
							if (IAttachment* pMuzzleAttachment = pAttachmentMgr->GetInterfaceByName(MuzzleFlashAttachment1P.c_str()))
							{
								if (m_pPFX1MuzzleFlashEmitter1P)
								{
									QuatTS muzzleTM = pMuzzleAttachment->GetAttWorldAbsolute();

									m_pPFX1MuzzleFlashEmitter1P->EmitParticle(nullptr, nullptr);
								}
							}
						}
					}
				}
			}
			else if (m_pPFX1MuzzleFlashEmitter3P)
			{
				Matrix34 offsetTM = MuzzleFlashOffset3P.ToMatrix34();
				Matrix34 muzzleFlashTM = m_pEntity->GetWorldTM() * offsetTM;

				QuatTS location(muzzleFlashTM);
				
				m_pPFX1MuzzleFlashEmitter3P->EmitParticle(nullptr, nullptr, &location);
			}
		}
	}
}

void CWeaponComponent::AttachToHand()
{
	// Switch to the active weapon now
	// TODO: Make this work with inventory component
	if (IEntity* pOwner = gEnv->pEntitySystem->GetEntity((EntityId)m_pItemComponent->GetOwner()))
	{
		if (auto* pPlayerComponent = pOwner->GetComponent<CPlayerComponent>())
		{
			// For firstperson character, attach a proxy CDF or CGF, depending on what weapon model it is
			if (ICharacterInstance* pCharInstance = pPlayerComponent->m_pAnimationComponent1P->GetCharacter())
			{
				if (IAttachmentManager* pAttachmentMgr = pCharInstance->GetIAttachmentManager())
				{
					if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("weapon"))
						pAttachment->ClearBinding();

					// First try to attach the dynamic weapon model (CDF), if not then try attaching the static weapon model (CGF) instead
					if (ICharacterInstance* pCharacter = m_pEntity->GetComponent<Cry::DefaultComponents::CAdvancedAnimationComponent>()->GetCharacter())
					{
						CSKELAttachment* pSKELAttachment = new CSKELAttachment();
						pSKELAttachment->m_pCharInstance = pCharacter;

							if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("weapon"))
								pAttachment->AddBinding(pSKELAttachment);
					}
					else if (IStatObj* pStatObj = gEnv->p3DEngine->LoadStatObj(m_pEntity->GetComponent<Cry::DefaultComponents::CStaticMeshComponent>()->GetFilePath()))
					{
						CCGFAttachment* pCGFAttachment = new CCGFAttachment();
						pCGFAttachment->pObj = pStatObj;

						if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("weapon"))
							pAttachment->AddBinding(pCGFAttachment);
					}
				}
			}

			// For thirdperson character, attach the actual weapon entity so sounds can play properly
			if (ICharacterInstance* pCharInstance = pPlayerComponent->m_pAnimationComponent3P->GetCharacter())
			{
				if (IAttachmentManager* pAttachmentMgr = pCharInstance->GetIAttachmentManager())
				{
					if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("weapon"))
						pAttachment->ClearBinding();

					CEntityAttachment* pEntityAttachment = new CEntityAttachment();
					pEntityAttachment->SetEntityId(GetEntityId());

					if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("weapon"))
						pAttachment->AddBinding(pEntityAttachment);
				}
			}

			// Set the 3P weapon mesh to shadows only based on player thirdperson camera parameter
			if (IEntity* pOwner = gEnv->pEntitySystem->GetEntity((EntityId)m_pItemComponent->GetOwner()))
			{
				if (auto* pPlayerComponent = pOwner->GetComponent<CPlayerComponent>())
				{
					if (pPlayerComponent->IsLocalClient())
					{
						SetShadowsOnly(!pPlayerComponent->m_bIsThirdPersonCamera);
					}
				}
			}

			if (m_pAnimationComponent)
			{
				if (m_pAnimationComponent->GetCharacter())
				{
					// Detach weapon CDF from this entity because it's now attached to the player's firstperson arms
					m_pEntity->SetCharacter(nullptr, m_pAnimationComponent->GetEntitySlotId(), false);

					// Add the Audio context to the weapon
					IMannequin &mannequinSys = gEnv->pGameFramework->GetMannequinInterface();
					IAnimationDatabaseManager& animationDatabaseManager = mannequinSys.GetAnimationDatabaseManager();

					const SControllerDef* pControllerDef = animationDatabaseManager.LoadControllerDef(m_pAnimationComponent->GetControllerDefinitionFile());

					const IAnimationDatabase* pSoundDatabase = animationDatabaseManager.Load("Animations/Mannequin/ADB/playerSounds.adb");
					const TagID scopeContextSound = pControllerDef->m_scopeContexts.Find("Audio");

					m_pAnimationComponent->GetActionController()->SetScopeContext(scopeContextSound, *GetEntity(), m_pAnimationComponent->GetCharacter(), pSoundDatabase);
				}
			}
		}
	}
}

void CWeaponComponent::AttachToBack()
{
	// Attach weapon to the playermodel's back
	// TODO: Implement this
}

void CWeaponComponent::AttachToNone()
{
	if (IEntity* pOwner = gEnv->pEntitySystem->GetEntity((EntityId)m_pItemComponent->GetOwner()))
	{
		if (auto* pPlayerComponent = pOwner->GetComponent<CPlayerComponent>())
		{
			if (ICharacterInstance* pCharInstance = pPlayerComponent->m_pAnimationComponent1P->GetCharacter())
			{
				if (IAttachmentManager* pAttachmentMgr = pCharInstance->GetIAttachmentManager())
				{
					if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("weapon"))
						pAttachment->ClearBinding();
				}
			}

			if (ICharacterInstance* pCharInstance = pPlayerComponent->m_pAnimationComponent3P->GetCharacter())
			{
				if (IAttachmentManager* pAttachmentMgr = pCharInstance->GetIAttachmentManager())
				{
					if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("weapon"))
						pAttachment->ClearBinding();
				}
			}
		}
	}
}

void CWeaponComponent::Equip()
{
	if (!m_pEntity)
		return;
	
	AttachToHand();

	if (auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>())
	{
		pBehaviorComponent->Equip();
	}
	if (Schematyc::IObject* const pSchematycObject = m_pEntity->GetSchematycObject())
	{
		pSchematycObject->ProcessSignal(SEquip(), GetGUID());
	}
}
void CWeaponComponent::Holster()
{
	if (!m_pEntity)
		return;

	if (auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>())
	{
		pBehaviorComponent->Holster();
	}
	if (Schematyc::IObject* const pSchematycObject = m_pEntity->GetSchematycObject())
	{
		pSchematycObject->ProcessSignal(SHolster(), GetGUID());
	}
}

void CWeaponComponent::Reload()
{
	if (!m_pEntity)
		return;

	if (auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>())
	{
		pBehaviorComponent->Reload();
	}
	if (Schematyc::IObject* const pSchematycObject = m_pEntity->GetSchematycObject())
	{
		pSchematycObject->ProcessSignal(SReload(), GetGUID());
	}
}

void CWeaponComponent::StartFire()
{
	if (!m_pEntity)
		return;

	if (auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>())
	{
		pBehaviorComponent->StartFire();
	}

	if (Schematyc::IObject* const pSchematycObject = m_pEntity->GetSchematycObject())
	{
		pSchematycObject->ProcessSignal(SStartFire(), GetGUID());
	}
}
void CWeaponComponent::StopFire()
{
	if (!m_pEntity)
		return;

	if (auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>())
	{
		pBehaviorComponent->StopFire();
	}
	if (Schematyc::IObject* const pSchematycObject = m_pEntity->GetSchematycObject())
	{
		pSchematycObject->ProcessSignal(SStopFire(), GetGUID());
	}
}

void CWeaponComponent::StartAltFire()
{
	if (!m_pEntity)
		return;

	if (auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>())
	{
		pBehaviorComponent->StartAltFire();
	}
	if (Schematyc::IObject* const pSchematycObject = m_pEntity->GetSchematycObject())
	{
		pSchematycObject->ProcessSignal(SStartAltFire(), GetGUID());
	}
}
void CWeaponComponent::StopAltFire()
{
	if (!m_pEntity)
		return;

	if (auto* pBehaviorComponent = m_pEntity->GetComponent<CWeaponBehaviorComponent>())
	{
		pBehaviorComponent->StopAltFire();
	}
	if (Schematyc::IObject* const pSchematycObject = m_pEntity->GetSchematycObject())
	{
		pSchematycObject->ProcessSignal(SStopAltFire(), GetGUID());
	}
}

void CWeaponComponent::SetMesh(Schematyc::GeomFileName FilePath)
{
	if (m_pMeshComponent)
	{
		if (FilePath.value != "")
		{
			m_pMeshComponent->SetFilePath(FilePath.value);
			m_pMeshComponent->LoadFromDisk();
			m_pMeshComponent->ResetObject();
		}
	}
}
void CWeaponComponent::SetAnimationMesh(Schematyc::CharacterFileName FilePath)
{
	if (m_pAnimationComponent)
	{
		if (FilePath.value != "")
		{
			m_pAnimationComponent->SetCharacterFile(FilePath.value);
			m_pAnimationComponent->LoadFromDisk();
			m_pAnimationComponent->ResetCharacter();
		}
	}
}

// Might add this later
/*void CWeaponComponent::SetMeshTransform(CryTransform::CTransform transform)
{
	if (Cry::DefaultComponents::CStaticMeshComponent* meshComponent = m_pEntity->GetComponent<Cry::DefaultComponents::CStaticMeshComponent>())
	{
		meshComponent->SetTransformMatrix(transform.ToMatrix34());
	}
}*/

void CWeaponComponent::SetDisplayName(Schematyc::CSharedString name)
{
	m_pDisplayName = name;
}

void CWeaponComponent::SetWeaponType(Schematyc::CSharedString name)
{
	m_pWeaponType = name;
}

void CWeaponComponent::SetAnimationCodeName(Schematyc::CSharedString name)
{
	m_pAnimCodeName = name;
}

void CWeaponComponent::SetAnimationDatabase(Schematyc::MannequinAnimationDatabasePath FilePath)
{
	m_pAnimationComponent->SetMannequinAnimationDatabaseFile(FilePath.value);
	m_pAnimationComponent->LoadFromDisk();
	m_pAnimationComponent->ResetCharacter();
}

void CWeaponComponent::SetShadowsOnly(bool shadowsOnly)
{
	if (IStatObj* statObj = m_pEntity->GetStatObj(m_pMeshComponent->GetEntitySlotId()))
	{
		SetMaterialOpacity(statObj, 1, shadowsOnly ? 0.0f : 1.0f);
	}
}

void CWeaponComponent::SetMaterialOpacity(IStatObj* obj, int materialIndex, float opacity)
{
	IMaterial* original = obj->GetMaterial();

	IMaterial* clone = gEnv->p3DEngine->GetMaterialManager()->CloneMaterial(original);

	gEnv->p3DEngine->GetMaterialManager()->CopyMaterial(original, clone, MTL_COPY_DEFAULT);

	for (int i = 0; i < clone->GetSubMtlCount(); ++i)
	{
		clone->GetSubMtl(i)->SetGetMaterialParamFloat("opacity", opacity, false);
	}

	m_pEntity->SetSlotMaterial(m_pMeshComponent->GetEntitySlotId(), clone);
}
