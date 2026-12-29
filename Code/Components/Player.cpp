// Copyright 2017-2020 Crytek GmbH / Crytek Group. All rights reserved.
#include "StdAfx.h"
#include "Player.h"
#include "SpawnPoint.h"
#include "GamePlugin.h"
#include "Weapon.h"
#include "Item.h"
#include "CameraProxy.h"

#include <CryRenderer/IRenderAuxGeom.h>
#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/Elements/EnvFunction.h>
#include <CrySchematyc/Env/Elements/EnvSignal.h>
#include <CryCore/StaticInstanceList.h>
#include <CryNetwork/Rmi.h>
#include <CryCore/Platform/IPlatformOS.h>
#include <CryAction/IMaterialEffects.h>
#include <CryGame/GameUtils.h>

#include <cmath>

#define MOUSE_DELTA_TRESHOLD 0.0001f

namespace
{
	static void RegisterPlayerComponent(Schematyc::IEnvRegistrar& registrar)
	{
		Schematyc::CEnvRegistrationScope scope = registrar.Scope(IEntity::GetEntityScopeGUID());
		{
			Schematyc::CEnvRegistrationScope componentScope = scope.Register(SCHEMATYC_MAKE_ENV_COMPONENT(CPlayerComponent));

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::Jump, "{DF2A9AE7-7724-4684-89F6-9DF336F61AC2}"_cry_guid, "Jump");
				componentScope.Register(pFunction);
			}

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::Reload, "{88BBEC52-4EE3-49B8-BAAE-4A445F946EF4}"_cry_guid, "Reload");
				componentScope.Register(pFunction);
			}

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::StartShoot, "{899ADE13-94B7-417C-8F41-1B4D69F93904}"_cry_guid, "StartShoot");
				componentScope.Register(pFunction);
			}
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::StopShoot, "{8718B792-ED67-48F7-9E5E-5D9C46F866AA}"_cry_guid, "StopShoot");
				componentScope.Register(pFunction);
			}

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::StartShoot2, "{ECF8D323-48BB-417C-AF3A-64116B86E331}"_cry_guid, "StartShoot2");
				componentScope.Register(pFunction);
			}
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::StopShoot2, "{4049AE0A-9CD8-4A74-B29C-951A3CDB3F76}"_cry_guid, "StopShoot2");
				componentScope.Register(pFunction);
			}

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::SetMoveSpeed, "{C882D81E-1C87-428F-8418-B6896A85577B}"_cry_guid, "SetMoveSpeed");
				pFunction->BindInput(1, 'mspd', "Move Speed", "Movement Speed");
				componentScope.Register(pFunction);
			}
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::SetRotationSpeedMouse, "{67AB2303-58D1-4339-9635-341AB555B5C7}"_cry_guid, "SetRotationSpeedMouse");
				pFunction->BindInput(1, 'rspd', "Rotation Speed", "Rotation Speed");
				componentScope.Register(pFunction);
			}
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::SetRotationSpeedController, "{FBCEC922-5F6E-449A-9E1C-48F1748363AB}"_cry_guid, "SetRotationSpeedController");
				pFunction->BindInput(1, 'rspd', "Rotation Speed", "Rotation Speed");
				componentScope.Register(pFunction);
			}
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::SetRotationLimits, "{3AA0F21E-C6B8-4318-9900-77DDB6621B50}"_cry_guid, "SetRotationLimits");
				pFunction->BindInput(1, 'minp', "Min Pitch", "Minimum Pitch");
				pFunction->BindInput(2, 'maxp', "Max Pitch", "Maximum Pitch");
				componentScope.Register(pFunction);
			}
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::SetJumpHeight, "{0F5CE010-EE3B-4098-ACDE-7B85E3445B50}"_cry_guid, "Set Jump Height");
				pFunction->BindInput(1, 'jhgt', "Jump Height", "Jump Height");
				componentScope.Register(pFunction);
			}

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::IsLocalClient, "{29F94FB6-54BD-4E10-AB93-2B87EA095D0D}"_cry_guid, "IsLocalClient");
				pFunction->BindOutput(0, 'ilc', "Is Local Client", "Is Local Client");
				componentScope.Register(pFunction);
			}

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::IsServer, "{63088B52-55E6-4779-9ACB-B39349BC9EC0}"_cry_guid, "IsServer");
				pFunction->BindOutput(0, 'isrv', "Is Server", "Is Server");
				componentScope.Register(pFunction);
			}

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::QueueFragmentOnScope, "{4553E0A4-F1BA-4B45-ACD7-C2671B7F05D3}"_cry_guid, "QueueFragmentOnScope");
				pFunction->SetDescription("Queues a Mannequin fragment on a scope for playback");
				pFunction->SetFlags(Schematyc::EEnvFunctionFlags::Construction);
				pFunction->BindInput(1, 'frag', "Fragment Name");
				pFunction->BindInput(2, 'scop', "Scope");
				pFunction->BindInput(3, 'tru', "Override Previous Fragment");
				componentScope.Register(pFunction);
			}

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::SetDesiredFragmentOnScope, "{28BED6B2-A304-43AB-8854-95D28DEB7A0D}"_cry_guid, "SetDesiredFragment");
				pFunction->BindInput(1, 'frag', "Fragment", "Fragment Name");
				pFunction->BindInput(2, 'scop', "Scope");
				pFunction->BindInput(3, 'tru', "Override Previous Fragment");
				componentScope.Register(pFunction);
			}

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::RefreshFragmentsOnScopes, "{95E2CDF4-C429-46CD-8369-C594E2B82212}"_cry_guid, "RefreshFragmentsOnScopes");
				pFunction->BindInput(1, 'tpf', "Override Previous Fragment");
				pFunction->BindInput(2, 'sc01', "FullBody1P");
				pFunction->BindInput(3, 'sc02', "Torso1P");
				pFunction->BindInput(4, 'sc03', "Motion1P");
				pFunction->BindInput(5, 'sc04', "Sway1P");
				pFunction->BindInput(6, 'sc05', "GroundAlignment1P");
				pFunction->BindInput(7, 'sc06', "FullBody3P");
				pFunction->BindInput(8, 'sc07', "AimPose");
				pFunction->BindInput(9, 'sc08', "Torso3P");
				pFunction->BindInput(10, 'sc09', "GroundAlignment3P");
				pFunction->BindInput(11, 'sc10', "Weapon");
				componentScope.Register(pFunction);
			}

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::SetCrouching, "{C27EFC99-43AA-4AE6-A521-AF0BBC127D26}"_cry_guid, "SetCrouching");
				pFunction->SetDescription("Sets crouching");
				pFunction->BindInput(1, 'crch', "Crouching");
				componentScope.Register(pFunction);
			}
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::GetCrouching, "{81AD4871-5E02-4FDE-A263-9BDDF8B4BA0D}"_cry_guid, "GetCrouching");
				pFunction->SetDescription("Gets crouching");
				pFunction->BindOutput(0, 'crch', "Crouching");
				pFunction->SetFlags(Schematyc::EEnvFunctionFlags::Pure);
				componentScope.Register(pFunction);
			}

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::GetActiveWeapon, "{EEC48135-FBA0-40E2-9DDD-E076DABE5966}"_cry_guid, "GetActiveWeapon");
				pFunction->BindOutput(0, 'wid', "Weapon Entity");
				componentScope.Register(pFunction);
			}

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::SetSubTag, "{92F752EA-99E2-4127-A6BD-A2FE10C31B5F}"_cry_guid, "SetSubTag");
				pFunction->BindInput(1, 'tag', "Tag", "Tag");
				pFunction->BindInput(2, 'val', "Value", "Value");
				componentScope.Register(pFunction);
			}

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::SetFOV, "{66D61360-5387-4240-BC77-CC33232CA6D4}"_cry_guid, "SetFOV");
				pFunction->BindInput(1, 'fov', "FOV", "Field of View");
				componentScope.Register(pFunction);
			}

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::SetLookRotation, "{667A3670-7B5B-4585-8444-51BEDE83B21C}"_cry_guid, "SetLookOrientation");
				pFunction->BindInput(1, 'rot', "rotation", "rotation");
				componentScope.Register(pFunction);
			}
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::GetLookRotation, "{3288886A-7CB4-46A9-A630-F277D144D8DD}"_cry_guid, "GetLookOrientation");
				pFunction->BindOutput(0, 'rot', "rotation", "rotation");
				componentScope.Register(pFunction);
			}

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::SetAdditiveLookRotation, "{5AE906B3-A51D-4BD0-B941-8842716E55A0}"_cry_guid, "SetAdditiveLookOrientation");
				pFunction->BindInput(1, 'rot', "rotation", "rotation");
				componentScope.Register(pFunction);
			}
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::GetAdditiveLookRotation, "{F0169D8E-1D23-4665-BDAA-4BF546FA953B}"_cry_guid, "GetAdditiveLookOrientation");
				pFunction->BindOutput(0, 'rot', "rotation", "rotation");
				componentScope.Register(pFunction);
			}

			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::GetCurrentFPOffset, "{DEC48A5F-55DF-4098-AB48-804F154D4912}"_cry_guid, "GetCurrentFPOffset");
				pFunction->BindOutput(0, 'offs', "Offset", "Offset");
				componentScope.Register(pFunction);
			}
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::SetCurrentFPOffset, "{F803D936-61AF-405D-9E47-210D834F30CC}"_cry_guid, "SetCurrentFPOffset");
				pFunction->BindInput(1, 'offs', "Offset", "Offset");
				componentScope.Register(pFunction);
			}

			// These are here just for reference since you can get reflected component variables in Schematyc by default
			/*{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::GetMoveSpeed, "{0761CED9-067F-4C04-8E7F-170E0F5CFE66}"_cry_guid, "GetMoveSpeed");
				pFunction->BindOutput(0, 'mspd', "Move Speed", "Movement Speed");
				componentScope.Register(pFunction);
			}
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::GetRotationSpeedMouse, "{14867DF0-505C-4712-9DC1-17F1FD4C7CFF}"_cry_guid, "GetRotationSpeedMouse");
				pFunction->BindOutput(0, 'rspd', "Rotation Speed", "Rotation Speed");
				componentScope.Register(pFunction);
			}
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::GetRotationSpeedController, "{C3305B3F-E127-4FF2-A781-549E627526AC}"_cry_guid, "GetRotationSpeedController");
				pFunction->BindOutput(0, 'rspd', "Rotation Speed", "Rotation Speed");
				componentScope.Register(pFunction);
			}
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::GetRotationLimits, "{962F173C-E50C-4C5B-B751-8F718DA087B4}"_cry_guid, "GetRotationLimits");
				pFunction->BindOutput(1, 'minp', "Min Pitch", "Minimum Pitch");
				pFunction->BindOutput(2, 'maxp', "Max Pitch", "Maximum Pitch");
				componentScope.Register(pFunction);
			}
			{
				auto pFunction = SCHEMATYC_MAKE_ENV_FUNCTION(&CPlayerComponent::GetJumpHeight, "{D45E00F5-4259-4699-A86E-70168B324A73}"_cry_guid, "GetJumpHeight");
				pFunction->BindOutput(0, 'jhgt', "Jump Height", "Jump Height");
				componentScope.Register(pFunction);
			}*/

			componentScope.Register(SCHEMATYC_MAKE_ENV_SIGNAL(CPlayerComponent::SInitializeLocalPlayer));
			componentScope.Register(SCHEMATYC_MAKE_ENV_SIGNAL(CPlayerComponent::SRevive));
			componentScope.Register(SCHEMATYC_MAKE_ENV_SIGNAL(CPlayerComponent::SNoWeapons));
			componentScope.Register(SCHEMATYC_MAKE_ENV_SIGNAL(CPlayerComponent::SLanded));
		}
	}

	CRY_STATIC_AUTO_REGISTER_FUNCTION(&RegisterPlayerComponent);
}

static void ReflectType(Schematyc::CTypeDesc<CPlayerComponent::SInitializeLocalPlayer>& desc)
{
	desc.SetGUID("{A0411357-E8B6-4BDC-AF4F-DF49263897DF}"_cry_guid);
	desc.SetLabel("Initialize Local Player");
}

static void ReflectType(Schematyc::CTypeDesc<CPlayerComponent::SRevive>& desc)
{
	desc.SetGUID("{7297C852-9EB8-4530-A7AD-E81D1BBFA16A}"_cry_guid);
	desc.SetLabel("Revive");
}

static void ReflectType(Schematyc::CTypeDesc<CPlayerComponent::SNoWeapons>& desc)
{
	desc.SetGUID("{E3D134B9-7FE1-4EE0-B488-48264518A169}"_cry_guid);
	desc.SetLabel("No Weapons");
	desc.AddMember(&CPlayerComponent::SNoWeapons::pWeaponAnimCodeName, 'acn', "AnimCodeName", "Animation Code Name", "Weapon name in animation code (e.g. Mannequin tags and fragments)", "Weapon Code Name");
}

static void ReflectType(Schematyc::CTypeDesc<CPlayerComponent::SLanded>& desc)
{
	desc.SetGUID("{131DBB47-E8FF-433E-8597-3EAE7282C3B7}"_cry_guid);
	desc.SetLabel("Landed");
}

void CPlayerComponent::Initialize()
{
	// The character controller is responsible for maintaining player physics
	m_pCharacterController = m_pEntity->GetOrCreateComponent<Cry::DefaultComponents::CCharacterControllerComponent>();

	// Define the animation component's interface ID (from ReflectType)
	const CryInterfaceID animComponentID = "{3CD5DDC5-EE15-437F-A997-79C2391537FE}"_cry_guid;

	// Array to store all components of this type
	DynArray<IEntityComponent*> components;
	m_pEntity->GetComponentsByTypeId(animComponentID, components);

	// Get the advanced animation components, responsible for updating Mannequin and animating the player
	if (components.size() > 0)
		m_pAnimationComponent3P = static_cast<Cry::DefaultComponents::CAdvancedAnimationComponent*>(components[0]);

	if (components.size() > 1)
		m_pAnimationComponent1P = static_cast<Cry::DefaultComponents::CAdvancedAnimationComponent*>(components[1]);

	// Load the character and Mannequin data from file
	m_pAnimationComponent3P->LoadFromDisk();
	m_pAnimationComponent1P->LoadFromDisk();

	// Create the camera component, will automatically update the viewport every frame
	m_pCameraComponent = m_pEntity->GetOrCreateComponent<Cry::DefaultComponents::CCameraComponent>();
	
	m_pInventoryComponent = m_pEntity->GetOrCreateComponent<CInventoryComponent>();
	
	// Register the RemoteReviveOnClient function as a Remote Method Invocation (RMI) that can be executed by the server on clients
	SRmi<RMI_WRAP(&CPlayerComponent::RemoteReviveOnClient)>::Register(this, eRAT_NoAttach, false, eNRT_ReliableOrdered);
	SRmi<RMI_WRAP(&CPlayerComponent::RemoteReviveOnServer)>::Register(this, eRAT_NoAttach, false, eNRT_ReliableOrdered);

	SRmi<RMI_WRAP(&CPlayerComponent::RemoteReload)>::Register(this, eRAT_NoAttach, false, eNRT_ReliableOrdered);

	SRmi<RMI_WRAP(&CPlayerComponent::RemoteStartShoot)>::Register(this, eRAT_NoAttach, false, eNRT_ReliableOrdered);
	SRmi<RMI_WRAP(&CPlayerComponent::RemoteStopShoot)>::Register(this, eRAT_NoAttach, false, eNRT_ReliableOrdered);

	SRmi<RMI_WRAP(&CPlayerComponent::RemoteStartShoot2)>::Register(this, eRAT_NoAttach, false, eNRT_ReliableOrdered);
	SRmi<RMI_WRAP(&CPlayerComponent::RemoteStopShoot2)>::Register(this, eRAT_NoAttach, false, eNRT_ReliableOrdered);

	SRmi<RMI_WRAP(&CPlayerComponent::RemoteDieOnServer)>::Register(this, eRAT_NoAttach, false, eNRT_ReliableOrdered);
	SRmi<RMI_WRAP(&CPlayerComponent::RemoteDieOnClients)>::Register(this, eRAT_NoAttach, false, eNRT_ReliableOrdered);
}

void CPlayerComponent::InitializeLocalPlayer()
{
	m_bIsThirdPersonCamera = false;

	// Set the playermodel to always update when out of view
	if (ICharacterInstance* pCharacter = m_pAnimationComponent3P->GetCharacter())
	{
		pCharacter->SetFlags(pCharacter->GetFlags() | CS_FLAG_UPDATE_ALWAYS);

		if (ISkeletonPose* pPose = pCharacter->GetISkeletonPose())
		{
			pPose->SetForceSkeletonUpdate(2);
		}
	}
	if (ICharacterInstance* pCharacter = m_pAnimationComponent1P->GetCharacter())
	{
		pCharacter->SetFlags(pCharacter->GetFlags() | CS_FLAG_UPDATE_ALWAYS);

		if (ISkeletonPose* pPose = pCharacter->GetISkeletonPose())
		{
			pPose->SetForceSkeletonUpdate(2);
		}
	}

	m_pCameraComponent->Activate();

	// Get the input component, wraps access to action mapping so we can easily get callbacks when inputs are triggered
	m_pInputComponent = m_pEntity->GetOrCreateComponent<Cry::DefaultComponents::CInputComponent>();

	GetActionMapsFromProfile();

	// Register an action, and the callback that will be sent when it's triggered
	m_pInputComponent->RegisterAction("player", "moveleft", [this](int activationMode, float value) {m_movementDelta.x = -value; HandleInputFlagChange(EInputFlag::MoveLeft, (EActionActivationMode)activationMode); if (activationMode == eAAM_OnPress || activationMode == eAAM_OnRelease) { UpdateMovementRequest(0); }});
	// Bind the 'A' key the "moveleft" action
	m_pInputComponent->BindAction("player", "moveleft", eAID_KeyboardMouse, eKI_A);

	m_pInputComponent->RegisterAction("player", "moveright", [this](int activationMode, float value) {m_movementDelta.x = value; HandleInputFlagChange(EInputFlag::MoveRight, (EActionActivationMode)activationMode); if (activationMode == eAAM_OnPress || activationMode == eAAM_OnRelease) { UpdateMovementRequest(0); }});
	m_pInputComponent->BindAction("player", "moveright", eAID_KeyboardMouse, eKI_D);

	m_pInputComponent->RegisterAction("player", "moveforward", [this](int activationMode, float value) {m_movementDelta.y = value; HandleInputFlagChange(EInputFlag::MoveForward, (EActionActivationMode)activationMode); if (activationMode == eAAM_OnPress || activationMode == eAAM_OnRelease) { UpdateMovementRequest(0); }});
	m_pInputComponent->BindAction("player", "moveforward", eAID_KeyboardMouse, eKI_W);

	m_pInputComponent->RegisterAction("player", "moveback", [this](int activationMode, float value) {m_movementDelta.y = -value; HandleInputFlagChange(EInputFlag::MoveBack, (EActionActivationMode)activationMode); if (activationMode == eAAM_OnPress || activationMode == eAAM_OnRelease) { UpdateMovementRequest(0); }});
	m_pInputComponent->BindAction("player", "moveback", eAID_KeyboardMouse, eKI_S);

	m_pInputComponent->RegisterAction("player", "controller_move_x", [this](int activationMode, float value) {m_movementDelta.x = value; HandleInputFlagChange(EInputFlag::MoveLeft, (EActionActivationMode)activationMode);  if (m_movementDelta.x == 0 && m_movementDelta.y == 0) { isHeld = false; } if (!isHeld && (m_movementDelta.x > 0 || m_movementDelta.y < 0)) { UpdateMovementRequest(0); isHeld = true; } });
	m_pInputComponent->BindAction("player", "controller_move_x", eAID_XboxPad, eKI_XI_ThumbLX);

	m_pInputComponent->RegisterAction("player", "controller_move_y", [this](int activationMode, float value) {m_movementDelta.y = value; HandleInputFlagChange(EInputFlag::MoveForward, (EActionActivationMode)activationMode); if (m_movementDelta.x == 0 && m_movementDelta.y == 0) { isHeld = false; } if (!isHeld && (m_movementDelta.y > 0 || m_movementDelta.y < 0)) { UpdateMovementRequest(0); isHeld = true; } });
	m_pInputComponent->BindAction("player", "controller_move_y", eAID_XboxPad, eKI_XI_ThumbLY);

	m_pInputComponent->RegisterAction("player", "mouse_rotateyaw", [this](int activationMode, float value) { m_mouseDeltaRotation.x -= value; HandleInputFlagChange(EInputFlag::MouseMoved, (EActionActivationMode)activationMode); });
	m_pInputComponent->BindAction("player", "mouse_rotateyaw", eAID_KeyboardMouse, EKeyId::eKI_MouseX);

	m_pInputComponent->RegisterAction("player", "mouse_rotatepitch", [this](int activationMode, float value) { m_mouseDeltaRotation.y -= value; HandleInputFlagChange(EInputFlag::MouseMoved, (EActionActivationMode)activationMode); });
	m_pInputComponent->BindAction("player", "mouse_rotatepitch", eAID_KeyboardMouse, EKeyId::eKI_MouseY);

	m_pInputComponent->RegisterAction("player", "controller_rotateyaw", [this](int activationMode, float value) { m_controllerDeltaRotation.x = -value; HandleInputFlagChange(EInputFlag::MouseMoved, (EActionActivationMode)activationMode); });
	m_pInputComponent->BindAction("player", "controller_rotateyaw", eAID_XboxPad, EKeyId::eKI_XI_ThumbRX);

	m_pInputComponent->RegisterAction("player", "controller_rotatepitch", [this](int activationMode, float value) { m_controllerDeltaRotation.y = value; HandleInputFlagChange(EInputFlag::MouseMoved, (EActionActivationMode)activationMode); });
	m_pInputComponent->BindAction("player", "controller_rotatepitch", eAID_XboxPad, EKeyId::eKI_XI_ThumbRY);

	m_pInputComponent->RegisterAction("player", "toggleperspective", [this](int activationMode, float value) 
	{
		if (activationMode == eAAM_OnPress)
		{
			m_bIsThirdPersonCamera = !m_bIsThirdPersonCamera;

			if (!IsRagdoll())
			{
				SetCharacterThirdPerson(m_bIsThirdPersonCamera);

				if (IEntity* pWeapon = gEnv->pEntitySystem->GetEntity(m_pActiveWeapon))
				{
					if (auto* pWeaponComp = pWeapon->GetComponent<CWeaponComponent>())
					{
						pWeaponComp->SetShadowsOnly(!m_bIsThirdPersonCamera);
					}
				}
			}
			else
			{
				if (ICharacterInstance* pCharInstance = m_pAnimationComponent3P->GetCharacter())
				{
					if (IAttachmentManager* pAttachmentMgr = pCharInstance->GetIAttachmentManager())
					{
						if (m_bIsThirdPersonCamera)
						{
							if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("head"))
								pAttachment->HideAttachment(0);
						}
						else
						{
							if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("head"))
							{
								pAttachment->HideAttachment(1);
								pAttachment->HideInShadow(0);
							}
						}
					}
				}
			}
		}
	});
	m_pInputComponent->BindAction("player", "toggleperspective", eAID_KeyboardMouse, eKI_F1);

	m_pInputComponent->RegisterAction("player", "flymode", [this](int activationMode, float value)
	{
		if (activationMode == eAAM_OnPress)
		{
			flyMode = flyMode == 0 ? 1 : 0;

			if (IPhysicalEntity* pPhysEnt = m_pCharacterController->GetEntity()->GetPhysicalEntity())
			{
				pe_player_dynamics dynamics;
				pPhysEnt->GetParams(&dynamics);

				if (flyMode != 0)
				{
					dynamics.bSwimming = 1;
					dynamics.gravity.zero();
				}
				else
				{
					dynamics.bSwimming = 0;
				}

				pPhysEnt->SetParams(&dynamics);
			}
		}
	});
	m_pInputComponent->BindAction("player", "flymode", eAID_KeyboardMouse, eKI_F3);

	m_pInputComponent->RegisterAction("player", "suicide", [this](int activationMode, float value)
	{
		if (activationMode == eAAM_OnPress)
		{
			RemoteBlankParams params;

			SRmi<RMI_WRAP(&CPlayerComponent::RemoteDieOnServer)>::InvokeOnServer(this, std::move(params));
		}
	});
	m_pInputComponent->BindAction("player", "suicide", eAID_KeyboardMouse, eKI_L);

	m_pInputComponent->RegisterAction("player", "respawn", [this](int activationMode, float value)
	{
		if (activationMode == eAAM_OnPress)
		{
			RemoteBlankParams params;

			SRmi<RMI_WRAP(&CPlayerComponent::RemoteReviveOnServer)>::InvokeOnServer(this, std::move(params));
		}
	});
	m_pInputComponent->BindAction("player", "respawn", eAID_KeyboardMouse, eKI_P);

	m_pInputComponent->RegisterAction("player", "holsterweapon", [this](int activationMode, float value)
	{
		if (activationMode == eAAM_OnPress)
		{
			if (!m_pInventoryComponent->m_pItems.empty())
			{
				if (IEntity* pWeapon = gEnv->pEntitySystem->GetEntity(m_pActiveWeapon))
				{
					CryLogAlways("Current weapon is %s", gEnv->pEntitySystem->GetEntity(m_pActiveWeapon)->GetName());

					pWeapon->GetComponent<CWeaponComponent>()->Holster();
				}


				/*if (it != m_pInventoryComponent->m_pItems.end())
				{
					size_t currentIndex = std::distance(m_pInventoryComponent->m_pItems.begin(), it);
					size_t nextIndex = (currentIndex + 1) % m_pInventoryComponent->m_pItems.size();

					m_pActiveWeapon = m_pInventoryComponent->m_pItems[nextIndex];

					if (IEntity* pWeapon = gEnv->pEntitySystem->GetEntity(m_pActiveWeapon))
					{
						CryLogAlways("Switched ActiveWeapon to %s", gEnv->pEntitySystem->GetEntity(m_pActiveWeapon)->GetName());

						pWeapon->GetComponent<CWeaponComponent>()->Equip();
					}
				}*/
			}
		}
	});
	m_pInputComponent->BindAction("player", "holsterweapon", eAID_KeyboardMouse, EKeyId::eKI_1);

	m_pInputComponent->RegisterAction("player", "switchweapon", [this](int activationMode, float value)
	{
		if (activationMode == eAAM_OnPress)
		{
			if (m_pActiveWeapon == 0)
			{
				m_pActiveWeapon = m_pInventoryComponent->m_pItems[0];

				if (IEntity* pWeapon = gEnv->pEntitySystem->GetEntity(m_pActiveWeapon))
				{
					CryLogAlways("Switched ActiveWeapon to %s", gEnv->pEntitySystem->GetEntity(m_pActiveWeapon)->GetName());

					pWeapon->GetComponent<CWeaponComponent>()->Equip();
				}
			}
			else
			{
				auto it = std::find(m_pInventoryComponent->m_pItems.begin(), m_pInventoryComponent->m_pItems.end(), m_pActiveWeapon);

				if (it != m_pInventoryComponent->m_pItems.end())
				{
					size_t currentIndex = std::distance(m_pInventoryComponent->m_pItems.begin(), it);
					size_t nextIndex = (currentIndex + 1) % m_pInventoryComponent->m_pItems.size();

					m_pActiveWeapon = m_pInventoryComponent->m_pItems[nextIndex];

					if (IEntity* pWeapon = gEnv->pEntitySystem->GetEntity(m_pActiveWeapon))
					{
						CryLogAlways("Switched ActiveWeapon to %s", gEnv->pEntitySystem->GetEntity(m_pActiveWeapon)->GetName());

						pWeapon->GetComponent<CWeaponComponent>()->Equip();
					}
				}
			}
		}
	});
	m_pInputComponent->BindAction("player", "switchweapon", eAID_KeyboardMouse, EKeyId::eKI_2);

	m_pInputComponent->RegisterAction("player", "noweapons", [this](int activationMode, float value)
	{
		if (activationMode == eAAM_OnPress)
		{
			if (m_pActiveWeapon != 0)
			{
				if (IEntity* pWeapon = gEnv->pEntitySystem->GetEntity(m_pActiveWeapon))
				{
					if (Schematyc::IObject* const pSchematycObject = m_pEntity->GetSchematycObject())
					{
						m_pEntity->GetSchematycObject()->ProcessSignal(SNoWeapons(pWeapon->GetComponent<CWeaponComponent>()->m_pAnimCodeName), GetGUID());
					}

					pWeapon->GetComponent<CWeaponComponent>()->AttachToNone();
				}

				m_pActiveWeapon = 0;
			}
		}
	});
	m_pInputComponent->BindAction("player", "noweapons", eAID_KeyboardMouse, EKeyId::eKI_3);

	// Our local player has initialized, now call the Schematyc signal for it
	if (Schematyc::IObject* const pSchematycObject = m_pEntity->GetSchematycObject())
	{
		m_pEntity->GetSchematycObject()->ProcessSignal(SInitializeLocalPlayer(), GetGUID());
	}
}

Cry::Entity::EventFlags CPlayerComponent::GetEventMask() const
{
	return
		Cry::Entity::EEvent::BecomeLocalPlayer |
		Cry::Entity::EEvent::Update |
		Cry::Entity::EEvent::Remove |
		Cry::Entity::EEvent::TimerExpired |
		Cry::Entity::EEvent::Reset;
}

void CPlayerComponent::ProcessEvent(const SEntityEvent& event)
{
	switch (event.event)
	{
	case Cry::Entity::EEvent::BecomeLocalPlayer:
	{
		InitializeLocalPlayer();
	}
	break;
	case Cry::Entity::EEvent::Update:
	{
		// Don't update the player if we haven't spawned yet
		if(!m_isAlive)
			return;
		
		const float frameTime = event.fParam[0];

		if (IsLocalClient())
		{
			// Start by updating the movement request we want to send to the character controller
			// This results in the physical representation of the character moving
			UpdateMovementRequest(frameTime);

			// Process mouse input to update look orientation.
			UpdateLookDirectionRequest(frameTime);
		}

		// Update the animation state of the character
		UpdateAnimation(frameTime);

		if (IsLocalClient())
		{
			// Update the camera component offset
			UpdateCamera(frameTime);
		}

		// Water detection
		// Adjustable blend factor: 
		// 0.0f = feet height, 1.0f = camera height, 0.5f = halfway
		// TODO: Maybe move this to UpdateMovementRequest
		const float swimBlend = 0.8f;

		// Feet and camera positions
		Vec3 feetPos = m_pEntity->GetWorldPos();
		Vec3 camPos = gEnv->pSystem->GetViewCamera().GetPosition();

		// Water surface height at player's XY
		float waterHeight = gEnv->p3DEngine->GetWaterLevel(&feetPos, nullptr, true);

		// Blend between feet and camera
		float blendedZ = feetPos.z * (1.0f - swimBlend) + camPos.z * swimBlend;

		const float swimOffset = 0.0f; //0.1f; // small buffer, maybe tweak this later

		if (IPhysicalEntity* pPhysEnt = m_pCharacterController->GetEntity()->GetPhysicalEntity())
		{
			if (flyMode == 0)
			{
				pe_player_dynamics dynamics;
				pPhysEnt->GetParams(&dynamics);

				if (waterHeight > blendedZ + swimOffset)
				{
					dynamics.bSwimming = 1;
					dynamics.gravity.zero();
					//dynamics.kAirControl = 1.0f;
					//dynamics.kAirResistance = 0.0f;

				}
				else if (waterHeight < blendedZ - swimOffset)
				{
					dynamics.bSwimming = 0;
				}

				pPhysEnt->SetParams(&dynamics);
			}
		}

		//CryLogAlways("Component FOV: %.2f | Current FOV: %.2f", m_pCameraComponent->GetFieldOfView().ToDegrees(), currentFOV.ToDegrees());

		if (IsLocalClient())
		{
			
		}

		/*elapsedTime += frameTime;

		const float t = crymath::clamp(elapsedTime / duration, 0.0f, 1.0f);
		const float currentValue = fromValue + (toValue - fromValue) * t;

		CryLog("Value: %f", currentValue);*/

		// Debug log
		/*CryLogAlways(
			"WaterHeight=%.2f | FeetZ=%.2f | CamZ=%.2f | BlendZ=%.2f (Blend=%.2f) | Swimming=%d",
			waterHeight, feetPos.z, camPos.z, blendedZ, swimBlend, dynamics.bSwimming
		);*/

		if (m_pCharacterController->IsOnGround())
		{
			if (!m_bHasLanded)
			{
				Land();

				m_bHasLanded = true;
			}
		}
		else
		{
			m_bHasLanded = false;
		}

		// Only spawn weapon after we have finished revive function
		if (IsServer())
		{
			if (m_PostReviveReady)
			{
				SpawnDefaultWeapon();

				NetMarkAspectsDirty(WeaponAspect);

				m_PostReviveReady = false;
			}
		}
	}
	break;
	case Cry::Entity::EEvent::Remove:
	{
		if (gEnv->bServer)
		{
			for (EntityId id : m_pInventoryComponent->m_pItems)
			{
				if (gEnv->pEntitySystem->GetEntity(id))
				{
					gEnv->pEntitySystem->RemoveEntity(id);
				}
			}
		}
	}
	break;
	case Cry::Entity::EEvent::TimerExpired:
	{
		switch (event.nParam[0])
		{
		case 1:
		{
			CryLogAlways("[WeaponAspect] %s received weapon entity id: %u", m_pEntity->GetName(), m_pActiveWeapon);

			if (IEntity* pWeaponEntity = gEnv->pEntitySystem->GetEntity(m_pActiveWeapon))
			{
				if (auto* pItemComp = pWeaponEntity->GetComponent<CItemComponent>())
				{
					pItemComp->SetOwner(Schematyc::ExplicitEntityId(GetEntityId()));

					if (auto* pWeaponComp = pWeaponEntity->GetComponent<CWeaponComponent>())
					{
						pWeaponComp->Equip();
					}
				}
			}
		}
		break;
		}
	}
	break;
	case Cry::Entity::EEvent::Reset:
	{
		// Disable player when leaving game mode.
		m_isAlive = event.nParam[0] != 0;

		if (event.nParam[0] != 0)
		{
			// Reset player when entering game mode
			OnReadyForGameplayOnServer(true);
		}
		else
		{
			QueueFragmentOnScope("none", EPlayerScopes::Scope_1, true);
			QueueFragmentOnScope("none", EPlayerScopes::Scope_2, true);
			QueueFragmentOnScope("none", EPlayerScopes::Scope_3, true);
			QueueFragmentOnScope("none", EPlayerScopes::Scope_4, true);
			QueueFragmentOnScope("none", EPlayerScopes::Scope_5, true);

			m_pAnimationComponent1P->SetType(Cry::DefaultComponents::EMeshType::None);
		}
	}
	break;
	}
}

bool CPlayerComponent::NetSerialize(TSerialize ser, EEntityAspects aspect, uint8 profile, int flags)
{
	if(aspect == InputAspect)
	{
		ser.BeginGroup("PlayerInput");

		const CEnumFlags<EInputFlag> prevInputFlags = m_inputFlags;

		ser.Value("m_inputFlags", m_inputFlags.UnderlyingValue(), 'ui8');

		if (ser.IsReading())
		{
			const CEnumFlags<EInputFlag> changedKeys = prevInputFlags ^ m_inputFlags;

			const CEnumFlags<EInputFlag> pressedKeys = changedKeys & prevInputFlags;
			if (!pressedKeys.IsEmpty())
			{
				HandleInputFlagChange(pressedKeys, eAAM_OnPress);
			}

			const CEnumFlags<EInputFlag> releasedKeys = changedKeys & prevInputFlags;
			if (!releasedKeys.IsEmpty())
			{
				HandleInputFlagChange(pressedKeys, eAAM_OnRelease);
			}
		}

		// Serialize the player look orientation
		ser.Value("m_lookOrientation", m_lookOrientation, 'ori3');

		ser.EndGroup();
	}
	else if (aspect == WeaponAspect)
	{
		ser.BeginGroup("ActiveWeapon");

		// Set the new value from server
		ser.Value("m_pActiveWeapon", m_pActiveWeapon, 'eid');

		if (ser.IsReading() && m_pActiveWeapon != 0)
		{
			// Attach the weapon to player's hand on client side (using delay for now to fix timing issues on spawn)
			// TODO: Make this only delay upon spawn as it works fine without delay afterwards
			SetTimer(1, 50);
		}

		ser.EndGroup();
	}

	return true;
}

void CPlayerComponent::UpdateMovementRequest(float frameTime)
{
	if (!m_pCharacterController) return;

	// Base input vector
	Vec3 input = Vec3(m_movementDelta.x, m_movementDelta.y, 0.0f);
	if (input.GetLengthSquared() > 0.0f)
		input.Normalize();

	Vec3 finalVelocity = ZERO;

	// Look direction
	Ang3 ypr = CCamera::CreateAnglesYPR(Matrix33(m_lookOrientation));

	if (flyMode == 0)
	{
		if (IsSwimming())
		{
			if (m_pCameraComponent)
			{
				// Swimming movement: rotate input by camera rotation (includes pitch) for 3D swimming
				finalVelocity = Quat(CCamera::CreateOrientationYPR(ypr)) * input * m_targetMoveSpeed;
			}
		}
		else
		{
			ypr.y = 0;
			ypr.z = 0;

			// Land movement: rotate input by entity rotation (XY only)
			finalVelocity = Quat(CCamera::CreateOrientationYPR(ypr)) * input * m_targetMoveSpeed;
		}

		m_pCharacterController->SetVelocity(finalVelocity);
	}
	else
	{
		const float moveSpeed = 20.5f;
		Vec3 velocity = ZERO;

		// Check input to calculate local space velocity
		velocity += (Quat(CCamera::CreateOrientationYPR(ypr)) * input * moveSpeed);

		// Apply set position and rotation to the entity
		//m_pEntity->SetPos(m_pEntity->GetPos() + velocity);

		m_pCharacterController->ChangeVelocity(velocity, Cry::DefaultComponents::CCharacterControllerComponent::EChangeVelocityMode::Jump);
	}
}

void CPlayerComponent::UpdateLookDirectionRequest(float frameTime)
{
	// Apply smoothing filter to the mouse input
	//m_mouseDeltaRotation = m_mouseDeltaSmoothingFilter.Push(m_mouseDeltaRotation).Get();

	// Update angular velocity metrics
	m_horizontalAngularVelocity = ((m_mouseDeltaRotation.x * m_rotationSpeedMouse) + m_controllerDeltaRotation.x * m_rotationSpeedController) / frameTime;
	m_averagedHorizontalAngularVelocity.Push(m_horizontalAngularVelocity);

	//if (m_mouseDeltaRotation.IsEquivalent(ZERO, MOUSE_DELTA_TRESHOLD))
		//return;

	// Apply yaw around world up
	Quat yawRotation = Quat::CreateRotationAA((m_mouseDeltaRotation.x * m_rotationSpeedMouse) + (m_controllerDeltaRotation.x * m_rotationSpeedController * frameTime), Vec3(0, 0, 1));
	m_lookOrientation = yawRotation * m_lookOrientation;

	// Calculate current pitch
	Vec3 forward = m_lookOrientation.GetColumn1();

	float currentPitch = asin(clamp_tpl(forward.z, -1.0f, 1.0f));

	// Calculate requested pitch
	float newPitch = currentPitch + ((m_mouseDeltaRotation.y * m_rotationSpeedMouse) + (m_controllerDeltaRotation.y * m_rotationSpeedController * frameTime));

	// Clamp pitch
	newPitch = clamp_tpl(newPitch, m_rotationLimitsMinPitch, m_rotationLimitsMaxPitch);

	// Calculate permitted pitch rotation
	float pitchDelta = newPitch - currentPitch;

	// Apply pitch around camera right
	Vec3 right = m_lookOrientation.GetColumn0();
	Quat pitchRotation = Quat::CreateRotationAA(pitchDelta, right);

	m_lookOrientation = pitchRotation * m_lookOrientation;

	m_lookOrientation.Normalize();

	// Reset the mouse delta accumulator every frame
	m_mouseDeltaRotation = ZERO;
}

void CPlayerComponent::UpdateAnimation(float frameTime)
{
	const float angularVelocityTurningThreshold = 0.174; // [rad/s]

	// Update tags and motion parameters used for turning
	/*const bool isTurning = std::abs(m_averagedHorizontalAngularVelocity.Get()) > angularVelocityTurningThreshold;
	m_pAnimationComponent3P->SetTagWithId(m_rotateTagId, isTurning);
	if (isTurning)
	{
		// TODO: This is a very rough predictive estimation of eMotionParamID_TurnAngle that could easily be replaced with accurate reactive motion
		// if we introduced IK look/aim setup to the character's model and decoupled entity's orientation from the look direction derived from mouse input.

		const float turnDuration = 1.0f; // Expect the turning motion to take approximately one second.
		m_pAnimationComponent3P->SetMotionParameter(eMotionParamID_TurnAngle, m_horizontalAngularVelocity * turnDuration);
	}*/

	// Update active fragment
	/*const FragmentID& desiredFragmentId = m_pCharacterController->IsOnGround() ? m_walkFragmentId : m_idleFragmentId;
	if (m_activeFragmentId != desiredFragmentId)
	{
		m_activeFragmentId = desiredFragmentId;
		m_pAnimationComponent3P->QueueFragmentWithId(m_activeFragmentId);
	}*/

	// Update entity rotation as the player turns
	// We only want to affect Z-axis rotation, zero pitch and roll
	Ang3 ypr = CCamera::CreateAnglesYPR(Matrix33(m_lookOrientation));
	ypr.y = 0;
	ypr.z = 0;
	const Quat correctedOrientation = Quat(CCamera::CreateOrientationYPR(ypr));

	// Send updated transform to the entity, only orientation changes
	if (!IsRagdoll())
		m_pEntity->SetRotation(correctedOrientation);

	if (m_pEntity->GetSlotFlags(m_pAnimationComponent1P->GetEntitySlotId()) & ENTITY_FLAG_CASTSHADOW)
	{
		if (IRenderNode* pRenderNode = m_pEntity->GetSlotRenderNode(m_pAnimationComponent1P->GetEntitySlotId()))
		{
			uint32 slotFlags = m_pEntity->GetSlotFlags(m_pAnimationComponent1P->GetEntitySlotId());

			slotFlags &= ~ENTITY_SLOT_CAST_SHADOW;

			m_pEntity->SetSlotFlags(m_pAnimationComponent1P->GetEntitySlotId(), slotFlags);
		}
	}

	// Update AimPose Target Position
	// TODO: Organise this better, maybe also expose to Schematyc
	if (m_pCameraComponent)
	{
		if (ICharacterInstance* pCharacter = m_pAnimationComponent3P->GetCharacter())
		{
			// Set AimPose rotation
			if (IAnimationPoseBlenderDir* pAim = pCharacter->GetISkeletonPose()->GetIPoseBlenderAim())
			{
				Matrix34 cameraTM = m_pCameraComponent->GetWorldTransformMatrix();
				Vec3 cameraPos = cameraTM.GetTranslation();

				// Copy orientation
				Quat lookQuat = m_lookOrientation;

				// Convert to direction
				Vec3 forward = lookQuat.GetColumn1();
				forward.Normalize();

				// Extract yaw and pitch from direction
				float yaw = atan2f(forward.x, forward.y);
				float pitch = asinf(forward.z);

				// Clamp pitch
				pitch = clamp_tpl(pitch,
					DEG2RAD(-60.0f),
					DEG2RAD(60.0f));

				// Rebuild direction from clamped values
				Vec3 clampedForward;
				clampedForward.x = sinf(yaw) * cosf(pitch);
				clampedForward.y = cosf(yaw) * cosf(pitch);
				clampedForward.z = sinf(pitch);

				// Apply to AimPose
				Vec3 target = cameraPos + clampedForward * 1000.0f;

				pAim->SetTarget(target);
				pAim->SetPolarCoordinatesSmoothTimeSeconds(0.0f);
			}
		}
	}
}

void CPlayerComponent::UpdateCamera(float frameTime)
{
	// Start with getting look orientation from the latest input
	Ang3 ypr = CCamera::CreateAnglesYPR(Matrix33(m_lookOrientation));

	/*if (!IsRagdoll())
	{
		ypr.z = 0;
	}*/

	// Lerp the current base height
	// TODO: Simplify this to prevent duplicate code
	if (m_bCrouching)
	{
		m_currentBaseViewHeight += (m_baseViewHeightCrouching - m_currentBaseViewHeight) * 10 * frameTime;
	}
	else
	{
		m_currentBaseViewHeight += (m_baseViewHeight - m_currentBaseViewHeight) * 10 * frameTime;
	}

	// Start with changing view rotation to the requested mouse look orientation
	Matrix34 localTransform = IDENTITY;
	localTransform.SetRotation33((Matrix33(m_pEntity->GetWorldRotation().GetInverted()) * CCamera::CreateOrientationYPR(ypr)) * Matrix33(m_additiveLookOrientation));

	/** Alternate yaw relative leaning angle
	// Extract the yaw-only and pitch-only orientations
	Matrix33 yawOrientation = CCamera::CreateOrientationYPR(Ang3(ypr.x, 0.0f, 0.0f));
	Matrix33 pitchOrientation = CCamera::CreateOrientationYPR(Ang3(0.0f, ypr.y, 0.0f));

	// Apply lean between yaw and pitch
	localTransform.SetRotation33(Matrix33(m_pEntity->GetWorldRotation().GetInverted()) *yawOrientation *Matrix33(m_additiveLookOrientation) *pitchOrientation);
	*/

	float viewOffsetForward;
	float viewOffsetUp;

	if (!m_bIsThirdPersonCamera)
	{
		if (!IsRagdoll())
		{
			Vec3 finalOffset = Vec3(0, 0, m_currentBaseViewHeight) + (localTransform.GetColumn2() * m_torsoViewHeight);
			localTransform.SetTranslation(finalOffset);

			// Apply additive camera animation (disabled for now)
			// TODO: Add intensity blend value to make it more smooth and controllable
			/*if (ICharacterInstance *pCharacter = m_pAnimationComponent1P->GetCharacter())
			{
				const QuatT& animatedTransform = pCharacter->GetISkeletonPose()->GetAbsJointByID(m_cameraJointId1P);
				const QuatT& referenceTransform = pCharacter->GetIDefaultSkeleton().GetDefaultAbsJointByID(m_cameraJointId1P);

				QuatT delta = animatedTransform * referenceTransform.GetInverted();

				// Apply animation-driven camera offset
				finalOffset += delta.t;

				localTransform.SetTranslation(finalOffset);

				// Extract current camera rotation
				Matrix33 currentRotation;
				localTransform.GetRotation33(currentRotation);

				// Convert animation delta to a rotation matrix
				Matrix33 animationRotation(delta.q);

				// Apply additive animation rotation
				currentRotation = currentRotation * animationRotation;

				// Write rotation back into the transform
				localTransform.SetRotation33(currentRotation);
			}*/

			// Apply view bobbing
			if (!m_pCharacterController->IsOnGround())
			{
				m_bobCycle = 0.0f;
				Interpolate(m_bobOffset, Vec3(ZERO), 3.95f, frameTime);
			}
			else
			{
				const Vec3 velocity = m_pCharacterController->GetVelocity();
				const float speed = m_pCharacterController->GetVelocity().GetLength2D();
				const float standSpeed = m_moveSpeedWalking;

				if (standSpeed <= 0.001f)
					return;

				const bool sprinting = m_targetMoveSpeed == m_moveSpeedSprinting;

				// Bob settings
				constexpr float headBod = 0.1f;
				constexpr float headBobLimit = 1.5f;

				const float sprintMultiplier = sprinting ? g_pGameCVars->cl_bobSprintMultiplier : 1.0f;

				// Calculate normalized velocity
				Vec3 vSpeed = velocity / standSpeed;

				const float vSpeedLength = vSpeed.GetLength();
				if (vSpeedLength > 1.5f)
					vSpeed = vSpeed / vSpeedLength * 1.5f;

				// Calculate speed multiplier
				float speedMul = speed / standSpeed * 1.1f;
				speedMul = min(1.5f, speedMul);

				// Calculate vertical speed influence
				const float verticalSpeed = SATURATE(abs(vSpeed.z));

				// Calculate bobbing dimensions
				const float bobWidth = g_pGameCVars->cl_bobWidth * sprintMultiplier * (1.0f - verticalSpeed);
				const float bobHeight = min(g_pGameCVars->cl_bobHeight * sprintMultiplier * (verticalSpeed * g_pGameCVars->cl_bobVerticalMultiplier + 1.0f), g_pGameCVars->cl_bobMaxHeight);

				const float kBobWidth = bobWidth * speedMul;
				const float kBobHeight = bobHeight * speedMul;

				// Advance bob cycle
				m_bobCycle += frameTime * g_pGameCVars->cl_speedToBobFactor * standSpeed;

				if (speedMul < 0.1f)
					m_bobCycle = min(m_bobCycle + frameTime, 1.0f);

				if (m_bobCycle > 1.0f)
					m_bobCycle -= 1.0f;

				// Calculate bobbing movement
				Vec3 bobDir(sin_tpl(m_bobCycle * gf_PI2) * kBobWidth * speedMul, 0.0f, sin_tpl(m_bobCycle * gf_PI * 4.0f) * kBobHeight * speedMul);

				// Apply horizontal strafing influence
				if (speedMul > 0.01f)
				{
					Matrix33 cameraRot = CCamera::CreateOrientationYPR(ypr);
					const Vec3 viewRight = cameraRot.GetColumn0();

					const float dot = viewRight * vSpeed;
					bobDir.x -= dot * g_pGameCVars->cl_strafeHorzScale;
				}

				// Apply downward movement offset
				Vec3 targetOffset = bobDir;
				targetOffset -= m_pEntity->GetWorldTM().GetColumn2() * 0.035f * speedMul;

				// Scale overall bobbing intensity
				float headBobScale = 1.0f;

				if (standSpeed * standSpeed > 0.001f)
					headBobScale = min(1.0f, speed / standSpeed);

				targetOffset *= 2.0f * headBod * headBobScale;

				// Smooth transitions
				Interpolate(m_bobOffset, targetOffset, 3.95f, frameTime);
			}

			// Clamp maximum bobbing rotation offset
			const float bobLenSq = m_bobOffset.GetLengthSquared();

			if (bobLenSq > 1.5f * 1.5f)
			{
				const float bobLen = sqrt_tpl(bobLenSq);
				m_bobOffset *= 1.5f / bobLen;
			}

			// Apply additive bobbing rotation
			const Quat bobRotation(Ang3(m_bobOffset.z, m_bobOffset.x, m_bobOffset.x));

			Matrix33 currentRotation;
			localTransform.GetRotation33(currentRotation);
			currentRotation *= Matrix33(bobRotation);
			localTransform.SetRotation33(currentRotation);
		}
		else
		{
			if (ICharacterInstance *pCharacter = m_pAnimationComponent3P->GetCharacter())
			{
				// Get the local space orientation of the camera joint
				const QuatT &cameraOrientation = pCharacter->GetISkeletonPose()->GetAbsJointByID(m_cameraJointId3P);
				// Apply the offset to the camera
				localTransform.SetTranslation(cameraOrientation.t/* + Vec3(0, viewOffsetForward, viewOffsetUp)*/);
				localTransform.SetRotation33(Matrix33(cameraOrientation.q));
			}
		}
	}
	else
	{
		// Offset the player along the forward axis (normally back)
		// Also offset upwards
		viewOffsetForward = -4.0f;
		viewOffsetUp = 0.0f;

		Matrix33 cameraRot = Matrix33(m_pEntity->GetWorldRotation().GetInverted()) * CCamera::CreateOrientationYPR(ypr);

		Vec3 pivot(0, 0, m_currentBaseViewHeight + m_torsoViewHeight);
		Vec3 localOffset(0, viewOffsetForward, viewOffsetUp);

		/*if (IsRagdoll())
		{
			pivot = Vec3(0, 0, 1.375f);
			viewOffsetUp = 0.0f;

			localOffset = Vec3(0, viewOffsetForward, viewOffsetUp);
		}*/

		localTransform.SetRotation33(cameraRot);
		localTransform.SetTranslation(pivot + cameraRot * localOffset);
	}

	if (m_pCameraComponent) 
	{
		m_pCameraComponent->SetTransformMatrix(localTransform);
	}

	// Align ViewModel to player camera
	if (ICharacterInstance* pCharacter = m_pAnimationComponent1P->GetCharacter())
	{
		if (ISkeletonPose* pPose = pCharacter->GetISkeletonPose())
		{
			// Current animated camera bone
			QuatT camBone = pPose->GetAbsJointByID(m_cameraJointId1P);

			// Camera transform relative to the player
			Quat cameraQuat(localTransform);
			Vec3 cameraPos = localTransform.GetTranslation();

			// Rotate the entire mesh so the camera bone aligns with the camera
			Quat meshQuat = cameraQuat * camBone.q.GetInverted();

			// Rotate the camera bone offset into its new orientation
			Vec3 rotatedOffset = meshQuat * camBone.t;

			// Add FP offset
			QuatT FPOffset = m_pCurrentFPOffset.ToQuatT();

			Matrix34 tm = IDENTITY;
			tm.SetRotation33(Matrix33(meshQuat * FPOffset.q));
			tm.SetTranslation((cameraPos - rotatedOffset) + (meshQuat * FPOffset.t));

			m_pAnimationComponent1P->SetTransformMatrix(tm);
		}
	}

	if (!m_pCameraComponent)
	{
		gEnv->pRenderer->GetIRenderAuxGeom()->Draw2dLabel(50.0f, 50.0f, 1.5f, Col_Orange, false, "Player Schematyc was edited, please reopen the level if player isn't working propely");
	}
}

// TODO: Finish this
bool CPlayerComponent::GetActionMapsFromProfile()
{
	XmlNodeRef rootNode = GetISystem()->LoadXmlFromFile("libs/config/defaultProfile.xml");
	if (rootNode)
	{
		int version = -1;
		if (!rootNode->getAttr("version", version))
		{
			CryWarning(VALIDATOR_MODULE_GAME, VALIDATOR_WARNING, "Obsolete action map format - version info is missing");
			return false;
		}

		// get action map data
		int nChildren = rootNode->getChildCount();
		for (int i = 0; i < nChildren; ++i)
		{
			XmlNodeRef child = rootNode->getChild(i);
			if (!strcmp(child->getTag(), "actionmap"))
			{
				const char* actionMapName = child->getAttr("name");

				CryLogAlways("found action map: %s", actionMapName);

				// get action map data
				int nChildren = child->getChildCount();
				for (int i = 0; i < nChildren; ++i)
				{
					XmlNodeRef child2 = child->getChild(i);
					if (!strcmp(child2->getTag(), "action"))
					{
						CryLogAlways("found action: %s", child2->getAttr("name"));
					}
				}
			}
		}
	}
	else
	{
		CryWarning(VALIDATOR_MODULE_GAME, VALIDATOR_WARNING, "GetActionMapsFromProfile: Failed to open %s, action mappings loading will fail", "libs/config/defaultProfile.xml");
	}
	return false;
}

void CPlayerComponent::Jump()
{
	m_pCharacterController->AddVelocity(Vec3(0, 0, -m_pCharacterController->GetVelocity().z + m_jumpHeight));
}

void CPlayerComponent::Land()
{
	//CryLogAlways("PLAYER LANDED");

	if (Schematyc::IObject* const pSchematycObject = m_pEntity->GetSchematycObject())
	{
		m_pEntity->GetSchematycObject()->ProcessSignal(SLanded(), GetGUID());
	}
}

void CPlayerComponent::Reload()
{
	if (IEntity* weapon = gEnv->pEntitySystem->GetEntity(m_pActiveWeapon))
	{
		weapon->GetComponent<CWeaponComponent>()->Reload();
	}

	RemoteShootParams params;

	SRmi<RMI_WRAP(&CPlayerComponent::RemoteReload)>::InvokeOnServer(this, std::move(params));
}

void CPlayerComponent::StartShoot()
{
	if (IEntity* weapon = gEnv->pEntitySystem->GetEntity(m_pActiveWeapon))
	{
		weapon->GetComponent<CWeaponComponent>()->StartFire();
	}

	RemoteShootParams params;

	SRmi<RMI_WRAP(&CPlayerComponent::RemoteStartShoot)>::InvokeOnServer(this, std::move(params));
}

void CPlayerComponent::StopShoot()
{
	if (IEntity* weapon = gEnv->pEntitySystem->GetEntity(m_pActiveWeapon))
	{
		weapon->GetComponent<CWeaponComponent>()->StopFire();
	}

	RemoteShootParams params;

	SRmi<RMI_WRAP(&CPlayerComponent::RemoteStopShoot)>::InvokeOnServer(this, std::move(params));
}

void CPlayerComponent::StartShoot2()
{
	if (IEntity* weapon = gEnv->pEntitySystem->GetEntity(m_pActiveWeapon))
	{
		weapon->GetComponent<CWeaponComponent>()->StartAltFire();
	}

	RemoteShootParams params;

	SRmi<RMI_WRAP(&CPlayerComponent::RemoteStartShoot2)>::InvokeOnServer(this, std::move(params));
}

void CPlayerComponent::StopShoot2()
{
	if (IEntity* weapon = gEnv->pEntitySystem->GetEntity(m_pActiveWeapon))
	{
		weapon->GetComponent<CWeaponComponent>()->StopAltFire();
	}

	RemoteShootParams params;

	SRmi<RMI_WRAP(&CPlayerComponent::RemoteStopShoot2)>::InvokeOnServer(this, std::move(params));
}

bool CPlayerComponent::IsSwimming()
{
	if (m_pCharacterController)
	{
		if (IEntity* pEntity = m_pCharacterController->GetEntity())
		{
			if (IPhysicalEntity* pPhysEnt = pEntity->GetPhysicalEntity())
			{
				pe_player_dynamics dyn;
				pPhysEnt->GetParams(&dyn);

				return dyn.bSwimming;
			}
		}
	}

	return false;
}

bool CPlayerComponent::IsRagdoll()
{
	if (IPhysicalEntity* pPhys = m_pEntity->GetPhysicalEntity())
	{
		//CryLogAlways("%i", pPhys->GetType() == PE_ARTICULATED);

		return pPhys->GetType() == PE_ARTICULATED;
	}

	return false;
}

Schematyc::ExplicitEntityId CPlayerComponent::GetActiveWeapon()
{
	return Schematyc::ExplicitEntityId(m_pActiveWeapon);
}

void CPlayerComponent::SetSubTag(Schematyc::CSharedString tag, bool set)
{
	const std::string tagStr = tag.c_str();

	auto it = std::find(m_pSubTags.begin(), m_pSubTags.end(), tagStr);

	if (set)
	{
		// Add only if it doesn't exist
		if (it == m_pSubTags.end())
		{
			m_pSubTags.push_back(tagStr);
		}
	}
	else
	{
		// Remove only if it exists
		if (it != m_pSubTags.end())
		{
			m_pSubTags.erase(it);
		}
	}
}

void CPlayerComponent::SetFOV(CryTransform::CAngle angle)
{
	m_pCameraComponent->SetFieldOfView(angle);
}

void CPlayerComponent::QueueFragmentOnScope(Schematyc::CSharedString fragment, const EPlayerScopes& scope, bool trumpPreviousFragment)
{
	// Select the action related to the scope
	IActionPtr& actionRef = [&]() -> IActionPtr&
	{
		switch (scope)
		{
		case EPlayerScopes::Scope_1:
			return m_pFullBody1PAction;

		case EPlayerScopes::Scope_2:
			return m_pTorso1PAction;

		case EPlayerScopes::Scope_3:
			return m_pMotion1PAction;

		case EPlayerScopes::Scope_6:
			return m_pFullBody3PAction;

		case EPlayerScopes::Scope_7:
			return m_pAimPoseAction;

		case EPlayerScopes::Scope_8:
			return m_pTorso3PAction;

		default:
			return m_pFullBody1PAction; // fallback
		}
	}();

	// Select the priority related to the scope
	int& priority = [&]() -> int&
	{
		switch (scope)
		{
		case EPlayerScopes::Scope_1:
			return m_pFullBody1PPriority;

		case EPlayerScopes::Scope_2:
			return m_pTorso1PPriority;

		case EPlayerScopes::Scope_3:
			return m_pMotion1PPriority;

		case EPlayerScopes::Scope_6:
			return m_pFullBody3PPriority;

		case EPlayerScopes::Scope_7:
			return m_pAimPosePriority;

		case EPlayerScopes::Scope_8:
			return m_pTorso3PPriority;

		default:
			return m_pFullBody1PPriority; // fallback
		}
	}();

	if (trumpPreviousFragment)
	{
		priority++;
	}

	Cry::DefaultComponents::CAdvancedAnimationComponent* myComponent;

	// Use 1P character if we're using 1P scopes, or else use the 3P model
	if (scope == EPlayerScopes::Scope_1 || scope == EPlayerScopes::Scope_2 || scope == EPlayerScopes::Scope_3)
	{	
		myComponent = m_pAnimationComponent1P;
	}
	else
	{
		myComponent = m_pAnimationComponent3P;
	}

	if (actionRef)
	{
		actionRef->Stop();
		//actionRef = nullptr;
	}

	TagState fragTags;
	/*if (const CTagDefinition* pFragTagDef = myComponent->GetActionController()->GetTagDefinition(myComponent->GetFragmentId(fragment.c_str())))
	{
		pFragTagDef->Set(fragTags, pFragTagDef->Find("first"), true);
	}*/

	if (const CTagDefinition* pFragTagDef = myComponent->GetActionController()->GetTagDefinition(myComponent->GetFragmentId(fragment.c_str())))
	{
		for (const std::string& subTag : m_pSubTags)
		{
			TagID tagId = pFragTagDef->Find(subTag.c_str());

			if (tagId != TAG_ID_INVALID)
			{
				pFragTagDef->Set(fragTags, tagId, true);
			}
		}
	}

	uint32 flags = 0U;

	//flags = IAction::NoAutoBlendOut;
	
	actionRef = new TAction<SAnimationContext>(priority, myComponent->GetFragmentId(fragment.c_str()), fragTags, flags, scope, 0U);

	// TODO: Add this
	//actionRef->SetSpeedBias(speedMultiplier);

	myComponent->QueueCustomFragment(*actionRef);
}

void CPlayerComponent::SetDesiredFragmentOnScope(Schematyc::CSharedString fragment, const EPlayerScopes& scope, bool trumpPreviousFragment)
{
	std::string& activeFragment = [&]() -> std::string&
	{
		switch (scope)
		{
		case EPlayerScopes::Scope_1:
			return m_pActiveFragmentFullBody1P;

		case EPlayerScopes::Scope_2:
			return m_pActiveFragmentTorso1P;

		case EPlayerScopes::Scope_3:
			return m_pActiveFragmentMotion1P;

		case EPlayerScopes::Scope_6:
			return m_pActiveFragmentFullBody3P;

		case EPlayerScopes::Scope_7:
			return m_pActiveFragmentAimPose;

		case EPlayerScopes::Scope_8:
			return m_pActiveFragmentTorso3P;

		default:
			return m_pActiveFragmentFullBody1P; // fallback
		}
	}();

	if (activeFragment != fragment.c_str())
	{
		QueueFragmentOnScope(fragment.c_str(), scope, trumpPreviousFragment);

		activeFragment = fragment.c_str();
	}
}

void CPlayerComponent::RefreshFragmentsOnScopes(bool trumpPreviousFragment, bool Scope1, bool Scope2, bool Scope3, bool Scope4, bool Scope5, bool Scope6, bool Scope7, bool Scope8, bool Scope9, bool Scope10)
{
	if (Scope1) { QueueFragmentOnScope(m_pActiveFragmentFullBody1P.c_str(), EPlayerScopes::Scope_1, trumpPreviousFragment); }
	if (Scope2) { QueueFragmentOnScope(m_pActiveFragmentTorso1P.c_str(), EPlayerScopes::Scope_2, trumpPreviousFragment); }
	if (Scope3) { QueueFragmentOnScope(m_pActiveFragmentMotion1P.c_str(), EPlayerScopes::Scope_3, trumpPreviousFragment); }
	//if (Scope4) { QueueFragmentOnScope(activeFragmentSway1P.c_str(), EPlayerScopes::Scope_4, trumpPreviousFragment); }

	if (Scope6) { QueueFragmentOnScope(m_pActiveFragmentFullBody3P.c_str(), EPlayerScopes::Scope_6, trumpPreviousFragment); }
	if (Scope7) { QueueFragmentOnScope(m_pActiveFragmentAimPose.c_str(), EPlayerScopes::Scope_7, trumpPreviousFragment); }
	if (Scope8) { QueueFragmentOnScope(m_pActiveFragmentTorso3P.c_str(), EPlayerScopes::Scope_8, trumpPreviousFragment); }
}

void CPlayerComponent::Ragdollize()
{
	if (IsRagdoll())
		return;

	if (IsLocalClient())
	{
		if (!m_bIsThirdPersonCamera)
		{
			SetCharacterThirdPerson(true);

			if (IEntity* pWeapon = gEnv->pEntitySystem->GetEntity(m_pActiveWeapon))
			{
				if (auto* pWeaponComp = pWeapon->GetComponent<CWeaponComponent>())
				{
					pWeaponComp->SetShadowsOnly(false);
				}
			}

			if (ICharacterInstance* pCharInstance = m_pAnimationComponent3P->GetCharacter())
			{
				if (IAttachmentManager* pAttachmentMgr = pCharInstance->GetIAttachmentManager())
				{
					if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("head"))
					{
						pAttachment->HideAttachment(1);
						pAttachment->HideInShadow(0);
					}
				}
			}
		}
	}

	QueueFragmentOnScope("none", EPlayerScopes::Scope_1, true);
	QueueFragmentOnScope("none", EPlayerScopes::Scope_2, true);
	QueueFragmentOnScope("none", EPlayerScopes::Scope_3, true);
	QueueFragmentOnScope("none", EPlayerScopes::Scope_4, true);
	QueueFragmentOnScope("none", EPlayerScopes::Scope_5, true);

	Vec3 linearVelocity;
	Vec3 angularVelocity;

	// Copy velocity values from player
	if (IPhysicalEntity* pPhys = m_pEntity->GetPhysicalEntity())
	{
		pe_status_dynamics dynStatus;
		if (pPhys->GetStatus(&dynStatus))
		{
			linearVelocity = dynStatus.v;
			angularVelocity = dynStatus.w;
		}
	}

	SEntityPhysicalizeParams physParams;
	physParams.type = PE_ARTICULATED;
	physParams.nSlot = m_pEntity->GetComponent<Cry::DefaultComponents::CAdvancedAnimationComponent>()->GetEntitySlotId();
	physParams.mass = 80.0f;
	physParams.bCopyJointVelocities = true;
	physParams.fStiffnessScale = 0.5f;

	// Have to run this twice for some reason or else it won't work
	m_pEntity->Physicalize(physParams);
	m_pEntity->Physicalize(physParams);

	m_pEntity->UpdateComponentEventMask(this);

	// Set buoyancy params
	// TODO: Expose these params to Schematyc
	pe_params_buoyancy buoyancyParams;
	buoyancyParams.waterDensity = 75.0f;
	buoyancyParams.waterResistance = 10.0f;
	buoyancyParams.waterDamping = 0.0f;

	m_pEntity->GetPhysicalEntity()->SetParams(&buoyancyParams);

	// Set velocity values on ragdoll
	if (IPhysicalEntity* pPhys = m_pEntity->GetPhysicalEntity())
	{
		pe_action_set_velocity setVel;
		setVel.v = linearVelocity;
		setVel.w = angularVelocity;

		pPhys->Action(&setVel);
	}
}

void CPlayerComponent::SetAttachmentOpacity(ICharacterInstance* character, Schematyc::CSharedString attachmentName, int materialIndex, float opacity)
{
	IMaterial* currentMaterial;
	IMaterial* newMaterial;

	// Try to get replacement material first (defined in cdf), if it doesn't exist then get the model's one
	if (IMaterial* tempMaterial = character->GetIAttachmentManager()->GetInterfaceByName(attachmentName.c_str())->GetIAttachmentObject()->GetReplacementMaterial())
		newMaterial = tempMaterial;
	else if (IMaterial* tempMaterial = character->GetIAttachmentManager()->GetInterfaceByName(attachmentName.c_str())->GetIAttachmentSkin()->GetISkin()->GetIMaterial(0))
		newMaterial = tempMaterial;

	//CryLogAlways("Material is %s", newMaterial->GetName());

	currentMaterial = gEnv->p3DEngine->GetMaterialManager()->CloneMaterial(newMaterial); // One way of doing it

	gEnv->p3DEngine->GetMaterialManager()->CopyMaterial(newMaterial, currentMaterial, EMaterialCopyFlags::MTL_COPY_DEFAULT); // We can also copy the material and store it, newMaterial is material we want to copy, and currentMaterial is now the copy of it

	float newAlpha = opacity;

	// apply changes
	currentMaterial->GetSubMtl(materialIndex)->SetGetMaterialParamFloat("opacity", newAlpha, false);

	character->GetIAttachmentManager()->GetInterfaceByName(attachmentName.c_str())->GetIAttachmentObject()->SetReplacementMaterial(currentMaterial);
}

void CPlayerComponent::SetCharacterThirdPerson(bool thirdperson)
{
	if (!thirdperson)
	{
		if (ICharacterInstance* pCharInstance = m_pAnimationComponent3P->GetCharacter())
		{
			if (IAttachmentManager* pAttachmentMgr = pCharInstance->GetIAttachmentManager())
			{
				if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("head"))
				{
					pAttachment->HideAttachment(1);
					pAttachment->HideInShadow(0);
				}
				if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("jacket"))
				{
					pAttachment->HideAttachment(1);
					pAttachment->HideInShadow(0);
				}
				if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("upperbody"))
				{
					pAttachment->HideAttachment(1);
					pAttachment->HideInShadow(0);
				}
				if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("weapon"))
				{
					pAttachment->HideAttachment(1);
					pAttachment->HideInShadow(0);
				}
			}
		}

		m_pAnimationComponent1P->SetType(Cry::DefaultComponents::EMeshType::Render);

		if (ICharacterInstance* pCharInstance = m_pAnimationComponent1P->GetCharacter())
		{
			if (IAttachmentManager* pAttachmentMgr = pCharInstance->GetIAttachmentManager())
			{
				if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("head"))
					pAttachment->HideAttachment(1);
				if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("lower_body"))
					pAttachment->HideAttachment(1);
				if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("shoes"))
					pAttachment->HideAttachment(1);
			}
		}

		/*SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "head", 0, 0.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "head", 1, 0.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "head", 2, 0.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "head", 3, 0.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "head", 4, 0.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "head", 5, 0.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "head", 6, 0.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "head", 7, 0.0f);

		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "jacket", 0, 0.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "jacket", 1, 0.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "jacket", 2, 0.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "jacket", 3, 0.0f);

		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "upperbody", 0, 0.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "upperbody", 1, 0.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "upperbody", 2, 0.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "upperbody", 3, 0.0f);*/
	}
	else
	{
		if (ICharacterInstance* pCharInstance = m_pAnimationComponent3P->GetCharacter())
		{
			if (IAttachmentManager* pAttachmentMgr = pCharInstance->GetIAttachmentManager())
			{
				if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("head"))
					pAttachment->HideAttachment(0);
				if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("jacket"))
					pAttachment->HideAttachment(0);
				if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("upperbody"))
					pAttachment->HideAttachment(0);
				if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("weapon"))
					pAttachment->HideAttachment(0);
			}
		}

		m_pAnimationComponent1P->SetType(Cry::DefaultComponents::EMeshType::None);

		/*SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "head", 0, 1.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "head", 1, 1.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "head", 2, 1.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "head", 3, 1.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "head", 4, 1.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "head", 5, 1.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "head", 6, 0.99f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "head", 7, 0.99f);

		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "jacket", 0, 1.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "jacket", 1, 1.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "jacket", 2, 1.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "jacket", 3, 1.0f);

		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "upperbody", 0, 1.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "upperbody", 1, 1.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "upperbody", 2, 1.0f);
		SetAttachmentOpacity(m_pAnimationComponent3P->GetCharacter(), "upperbody", 3, 1.0f);*/
	}
}

void CPlayerComponent::SpawnDefaultWeapon()
{
	IEntityClass* pClass = gEnv->pEntitySystem->GetClassRegistry()->FindClass(m_defaultWeapon.value);

	// Don't try to spawn weapon if we can't find the class
	if (!pClass)
		return;

	SEntitySpawnParams spawnParams;
	spawnParams.pClass = pClass;
	spawnParams.sName = m_defaultWeapon.value;
	spawnParams.vPosition = GetWorldTransformMatrix().GetTranslation();

	// Spawn weapon on the server
	// TODO: Make AddToInventory function in ItemComponent to organise this
	if (IEntity* pEntity = gEnv->pEntitySystem->SpawnEntity(spawnParams))
	{
		m_pInventoryComponent->AddItem(Schematyc::ExplicitEntityId(pEntity->GetId()));

		// Tell other clients to add the item to inventory
		if (auto* pWeaponComponent = pEntity->GetComponent<CWeaponComponent>())
		{
			pWeaponComponent->NetMarkAspectsDirty(CItemComponent::ItemAspect);
		}

		m_pActiveWeapon = pEntity->GetId();

		CryLogAlways("MY ENTITY SPAWNED ID %u", pEntity->GetId());

		// Equip the player's weapon on the server, NetSerialize will handle it for clients
		if (IEntity* pWeaponEntity = gEnv->pEntitySystem->GetEntity(m_pActiveWeapon))
		{
			pWeaponEntity->GetComponent<CWeaponComponent>()->Equip();
		}
	}

	IEntityClass* pClass2 = gEnv->pEntitySystem->GetClassRegistry()->FindClass(m_defaultWeapon2.value);

	if (!pClass2)
		return;

	SEntitySpawnParams spawnParams2;
	spawnParams2.pClass = pClass2;
	spawnParams2.sName = m_defaultWeapon2.value;
	spawnParams2.vPosition = GetWorldTransformMatrix().GetTranslation();

	// Spawn the second weapon on the server
	// TODO: Make AddToInventory function in ItemComponent to organise this
	if (IEntity* pEntity = gEnv->pEntitySystem->SpawnEntity(spawnParams2))
	{
		m_pInventoryComponent->AddItem(Schematyc::ExplicitEntityId(pEntity->GetId()));

		// Tell other clients to add the item to inventory
		if (auto* pWeaponComponent = pEntity->GetComponent<CWeaponComponent>())
		{
			pWeaponComponent->NetMarkAspectsDirty(CItemComponent::ItemAspect);
		}

		CryLogAlways("MY SECOND ENTITY SPAWNED ID %u", pEntity->GetId());
	}
}

void CPlayerComponent::OnReadyForGameplayOnServer(bool firstSpawn)
{
	CRY_ASSERT(gEnv->bServer, "This function should only be called on the server!");

	const Matrix34 newTransform = CSpawnPointComponent::GetFirstSpawnPointTransform();
	
	Revive(newTransform);
	
	// Invoke the RemoteReviveOnClient function on all remote clients, to ensure that Revive is called across the network
	SRmi<RMI_WRAP(&CPlayerComponent::RemoteReviveOnClient)>::InvokeOnRemoteClients(this, RemoteReviveParams{ newTransform.GetTranslation(), Quat(newTransform) });

	if (firstSpawn)
	{
		// Go through all other players, and send the RemoteReviveOnClient on their instances to the new player that is ready for gameplay
		const int channelId = m_pEntity->GetNetEntity()->GetChannelId();
		CGamePlugin::GetInstance()->IterateOverPlayers([this, channelId](CPlayerComponent& player)
		{
			// Don't send the event for the player itself (handled in the RemoteReviveOnClient event above sent to all clients)
			if (player.GetEntityId() == GetEntityId())
				return;

			// Only send the Revive event to players that have already respawned on the server
			if (!player.m_isAlive)
				return;

			// Revive this player on the new player's machine, on the location the existing player was currently at
			const QuatT currentOrientation = QuatT(player.GetEntity()->GetWorldTM());
			SRmi<RMI_WRAP(&CPlayerComponent::RemoteReviveOnClient)>::InvokeOnClient(&player, RemoteReviveParams{ currentOrientation.t, currentOrientation.q }, channelId);
		});
	}
}

bool CPlayerComponent::RemoteDieOnServer(RemoteBlankParams&& params, INetChannel* pNetChannel)
{
	if (IEntity* pWeaponEntity = gEnv->pEntitySystem->GetEntity(m_pActiveWeapon))
	{
		if (ICharacterInstance* pCharInstance = m_pAnimationComponent1P->GetCharacter())
		{
			if (IAttachmentManager* pAttachmentMgr = pCharInstance->GetIAttachmentManager())
			{
				if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName("weapon"))
					pAttachment->ClearBinding();
			}
		}
	}

	for (EntityId id : m_pInventoryComponent->m_pItems)
	{
		if (IEntity* pEntity = gEnv->pEntitySystem->GetEntity(id))
		{
			gEnv->pEntitySystem->RemoveEntity(id);

			CryLogAlways("REMOVED %s FROM INVENTORY", pEntity->GetName());
		}
	}

	m_pInventoryComponent->m_pItems.clear();

	SRmi<RMI_WRAP(&CPlayerComponent::RemoteDieOnClients)>::InvokeOnAllClients(this, std::move(params));

	return true;
}
bool CPlayerComponent::RemoteDieOnClients(RemoteBlankParams&& params, INetChannel* pNetChannel)
{
	if (!IsRagdoll())
	{
		Ragdollize();

		m_pInventoryComponent->m_pItems.clear();
	}

	return true;
}

bool CPlayerComponent::RemoteReload(RemoteShootParams&& params, INetChannel* pNetChannel)
{
	if (!IsLocalClient())
	{
		if (IEntity* weapon = gEnv->pEntitySystem->GetEntity(m_pActiveWeapon))
		{
			weapon->GetComponent<CWeaponComponent>()->Reload();
		}
	}

	if (gEnv->bServer)
	{
		SRmi<RMI_WRAP(&CPlayerComponent::RemoteReload)>::InvokeOnRemoteClients(this, std::move(params), GetEntityId());
	}

	return true;
}

bool CPlayerComponent::RemoteStartShoot(RemoteShootParams&& params, INetChannel* pNetChannel)
{
	if (!IsLocalClient())
	{
		if (IEntity* weapon = gEnv->pEntitySystem->GetEntity(m_pActiveWeapon))
		{
			weapon->GetComponent<CWeaponComponent>()->StartFire();
		}
	}

	if (gEnv->bServer)
	{
		SRmi<RMI_WRAP(&CPlayerComponent::RemoteStartShoot)>::InvokeOnRemoteClients(this, std::move(params), GetEntityId());
	}

	return true;
}
bool CPlayerComponent::RemoteStopShoot(RemoteShootParams&& params, INetChannel* pNetChannel)
{
	if (!IsLocalClient())
	{
		if (IEntity* weapon = gEnv->pEntitySystem->GetEntity(m_pActiveWeapon))
		{
			weapon->GetComponent<CWeaponComponent>()->StopFire();
		}
	}

	if (gEnv->bServer)
	{
		SRmi<RMI_WRAP(&CPlayerComponent::RemoteStopShoot)>::InvokeOnRemoteClients(this, std::move(params), GetEntityId());
	}

	return true;
}

bool CPlayerComponent::RemoteStartShoot2(RemoteShootParams&& params, INetChannel* pNetChannel)
{
	if (!IsLocalClient())
	{
		if (IEntity* weapon = gEnv->pEntitySystem->GetEntity(m_pActiveWeapon))
		{
			weapon->GetComponent<CWeaponComponent>()->StartAltFire();
		}
	}

	if (gEnv->bServer)
	{
		SRmi<RMI_WRAP(&CPlayerComponent::RemoteStartShoot2)>::InvokeOnRemoteClients(this, std::move(params), GetEntityId());
	}

	return true;
}
bool CPlayerComponent::RemoteStopShoot2(RemoteShootParams&& params, INetChannel* pNetChannel)
{
	if (!IsLocalClient())
	{
		if (IEntity* weapon = gEnv->pEntitySystem->GetEntity(m_pActiveWeapon))
		{
			weapon->GetComponent<CWeaponComponent>()->StopAltFire();
		}
	}

	if (gEnv->bServer)
	{
		SRmi<RMI_WRAP(&CPlayerComponent::RemoteStopShoot2)>::InvokeOnRemoteClients(this, std::move(params), GetEntityId());
	}

	return true;
}

bool CPlayerComponent::RemoteReviveOnServer(RemoteBlankParams && params, INetChannel * pNetChannel)
{
	if (IsRagdoll())
		OnReadyForGameplayOnServer(false);

	return true;
}
bool CPlayerComponent::RemoteReviveOnClient(RemoteReviveParams&& params, INetChannel* pNetChannel)
{
	// Call the Revive function on this client
	Revive(Matrix34::Create(Vec3(1.f), params.rotation, params.position));

	return true;
}

void CPlayerComponent::Revive(const Matrix34& transform)
{
	m_isAlive = true;

	// Set the entity transformation, except if we are in the editor
	// In the editor case we always prefer to spawn where the viewport is
	if(!gEnv->IsEditor())
	{
		m_pEntity->SetWorldTM(transform);
	}
	
	// Apply the character to the entity and queue animations
	m_pAnimationComponent1P->ResetCharacter();
	m_pAnimationComponent3P->ResetCharacter();
	
	m_pCharacterController->Physicalize();

	IPhysicalEntity* pPhysEnt = m_pCharacterController->GetEntity()->GetPhysicalEntity();
	pe_player_dynamics dynamics;
	pPhysEnt->GetParams(&dynamics);
	// Remove the landing bob
	dynamics.nodSpeed = 0.f;
	pPhysEnt->SetParams(&dynamics);

	// Reset input now that the player respawned
	m_inputFlags.Clear();
	NetMarkAspectsDirty(InputAspect);
	
	m_movementDelta = ZERO;

	m_mouseDeltaRotation = ZERO;
	
	// Reset only pitch and roll of look rotation
	Ang3 angles = Ang3::GetAnglesXYZ(m_pEntity->GetRotation());
	angles.x = 0.0f;
	angles.y = 0.0f;
	m_lookOrientation = Quat::CreateRotationXYZ(angles);

	m_mouseDeltaSmoothingFilter.Reset();

	/*m_pFullBody1PAction = nullptr;
	m_pTorso1PAction = nullptr;
	m_pFullBody3PAction = nullptr;*/

	m_pActiveFragmentFullBody1P.clear();
	m_pActiveFragmentTorso1P.clear();
	m_pActiveFragmentMotion1P.clear();
	m_pActiveFragmentFullBody3P.clear();
	m_pActiveFragmentAimPose.clear();
	m_pActiveFragmentTorso3P.clear();

	m_horizontalAngularVelocity = 0.0f;
	m_averagedHorizontalAngularVelocity.Reset();

	if (IsLocalClient())
	{
		m_bIsThirdPersonCamera = false;
	}

	m_targetMoveSpeed = m_moveSpeedWalking;
	m_currentBaseViewHeight = m_baseViewHeight;

	flyMode = 0;

	if (IsLocalClient())
	{
		SetCharacterThirdPerson(m_bIsThirdPersonCamera);
	}

	if (ICharacterInstance *pCharacter = m_pAnimationComponent1P->GetCharacter())
	{
		// Cache the camera joint id so that we don't need to look it up every frame in UpdateView
		m_cameraJointId1P = pCharacter->GetIDefaultSkeleton().GetJointIDByName("Bip01 Camera");
	}
	if (ICharacterInstance *pCharacter = m_pAnimationComponent3P->GetCharacter())
	{
		// Cache the camera joint id so that we don't need to look it up every frame in UpdateView
		m_cameraJointId3P = pCharacter->GetIDefaultSkeleton().GetJointIDByName("Bip01 Camera");
	}

	if (IsLocalClient())
	{
		// Set active view to the first camera component's view proxy
		if (CCameraProxyComponent* testComponent = m_pEntity->GetOrCreateComponent<CCameraProxyComponent>())
		{
			if (&testComponent->viewProxies[0] != nullptr)
			{
				gEnv->pGameFramework->GetIViewSystem()->SetActiveView(testComponent->viewProxies[0].view);

				SViewParams params = *testComponent->viewProxies[0].view->GetCurrentParams();
				params.blend = false;
				testComponent->viewProxies[0].view->SetCurrentParams(params);
			}
		}
	}

	if (Schematyc::IObject* const pSchematycObject = m_pEntity->GetSchematycObject())
	{
		// Our player has revived, call the Schematyc signal for it now
		m_pEntity->GetSchematycObject()->ProcessSignal(SRevive(), GetGUID());
	}

	if (IsServer())
	{
		if (gEnv->IsEditor())
		{
			if (gEnv->IsEditorGameMode())
			{
				m_PostReviveReady = true;
			}
		}
		else
		{
			m_PostReviveReady = true;
		}
	}
}

void CPlayerComponent::HandleInputFlagChange(const CEnumFlags<EInputFlag> flags, const CEnumFlags<EActionActivationMode> activationMode, const EInputFlagType type)
{
	switch (type)
	{
	case EInputFlagType::Hold:
	{
		if (activationMode == eAAM_OnRelease)
		{
			m_inputFlags &= ~flags;
		}
		else
		{
			m_inputFlags |= flags;
		}
	}
	break;
	case EInputFlagType::Toggle:
	{
		if (activationMode == eAAM_OnRelease)
		{
			// Toggle the bit(s)
			m_inputFlags ^= flags;
		}
	}
	break;
	}
	
	if(IsLocalClient())
	{
		NetMarkAspectsDirty(InputAspect);
	}
}