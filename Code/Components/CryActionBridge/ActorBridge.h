// Copyright 2016-2019 Crytek GmbH / Crytek Group. All rights reserved.
#pragma once

#include "StdAfx.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CryCore/StaticInstanceList.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CryPhysics/physinterface.h>
#include <CryEntitySystem/IEntitySystem.h>

#include <IActorSystem.h>

class CActionBridgeActorComponent final : public IActor
{
	// IGameObjectExtension
	// Summary
	//   Initialize the extension
	// Parameters
	//   pGameObject - a pointer to the game object which will use the extension
	// Remarks
	//   IMPORTANT: It's very important that the implementation of this function
	//   call the protected function SetGameObject() during the execution of the
	//   Init() function. Unexpected results would happen otherwise.
	virtual bool Init(IGameObject* pGameObject) override { return true; };

	// Summary
	//   Post-initialize the extension
	// Description
	//   During the post-initialization, the extension is now contained in the
	//   game object
	// Parameters
	//   pGameObject - a pointer to the game object which owns the extension
	virtual void PostInit(IGameObject* pGameObject) override {};

	// Summary
	//   Initialize the extension (client only)
	// Description
	//   This initialization function should be use to initialize resource only
	//   used in the client
	// Parameters
	//   channelId - id of the server channel of the client to receive the
	//               initialization
	virtual void InitClient(int channelId) override {};

	// Summary
	//   Post-initialize the extension (client only)
	// Description
	//   This initialization function should be use to initialize resource only
	//   used in the client. During the post-initialization, the extension is now
	//   contained in the game object
	// Parameters
	//   channelId - id of the server channel of the client to receive the
	//               initialization
	virtual void PostInitClient(int channelId) override {};

	// Summary
	//   Reload the extension
	// Description
	//   Called when owning entity is reloaded
	// Parameters
	//   pGameObject - a pointer to the game object which owns the extension
	// Returns
	//   TRUE if the extension should be kept, FALSE if it should be removed
	// Remarks
	//   IMPORTANT: It's very important that the implementation of this function
	//   call the protected function ResetGameObject() during the execution of the
	//   ReloadExtension() function. Unexpected results would happen otherwise.
	virtual bool ReloadExtension(IGameObject* pGameObject, const SEntitySpawnParams& params) override { return true; };

	// Summary
	//   Post-reload the extension
	// Description
	//   Called when owning entity is reloaded and all its extensions have either
	//   either been reloaded or destroyed
	// Parameters
	//   pGameObject - a pointer to the game object which owns the extension
	virtual void PostReloadExtension(IGameObject* pGameObject, const SEntitySpawnParams& params) override {};

	// Summary
	//   Performs the serialization the extension
	// Parameters
	//   ser - object used to serialize values
	//   aspect - serialization aspect, used for network serialization
	//   profile - which profile to serialize; 255 == don't care
	//   flags - physics flags to be used for serialization
	// See Also
	//   ISerialize
	virtual void FullSerialize(TSerialize ser) override {};
	virtual bool NetSerialize(TSerialize ser, EEntityAspects aspect, uint8 profile, int pflags) override { return true; };

	// Summary
	//   Return the aspects NetSerialize serializes.
	//   Overriding this to return only the aspects used will speed up the net bind of the object.
	virtual NetworkAspectType GetNetSerializeAspects() { return eEA_All; }

	// Summary
	//   Performs post serialization fixes
	virtual void PostSerialize() override {};

	// Summary
	//   Performs the serialization of special spawn information
	// Parameters
	//   ser - object used to serialize values
	// See Also
	//   Serialize, ISerialize
	virtual void                 SerializeSpawnInfo(TSerialize ser) override {};

	virtual ISerializableInfoPtr GetSpawnInfo() override { return {}; };

	// Summary
	//   Performs frame dependent extension updates
	// Parameters
	//   ctx - Update context
	//   updateSlot - updateSlot
	// See Also
	//   PostUpdate, SEntityUpdateContext, IGameObject::EnableUpdateSlot
	virtual void Update(SEntityUpdateContext& ctx, int updateSlot) override {};

	// Summary
	//   Processes game specific events
	// Parameters
	//   event - game event
	// See Also
	//   SGameObjectEvent
	virtual void HandleEvent(const SGameObjectEvent& event) override {};

	virtual void GameSerialize(TSerialize ser) override { FullSerialize(ser); };                         //!< From IEntityComponent

	// Summary
	//   Retrieves the RMI Base pointer
	// Description
	//   Internal function used for RMI. It's usually implemented by
	//   CGameObjectExtensionHelper provides a way of checking who should
	//   receive some RMI call.
	virtual const void* GetRMIBase() const override { return nullptr; };

	// Summary
	//   Performs an additional update
	// Parameters
	//   frameTime - time elapsed since the last frame update
	// See Also
	//   Update, IGameObject::EnablePostUpdates, IGameObject::DisablePostUpdates
	virtual void PostUpdate(float frameTime) override {};

	// Summary
	virtual void PostRemoteSpawn() override {};
	// ~IGameObjectExtension

	// IActor
	virtual void                  SetHealth(float health) override {};
	virtual float                 GetHealth() const override { return 0; };
	virtual int                   GetHealthAsRoundedPercentage() const override { return 0; };
	virtual void                  SetMaxHealth(float maxHealth) override {};
	virtual float                 GetMaxHealth() const override { return 0; };
	virtual int                   GetArmor() const override { return 0; };
	virtual int                   GetMaxArmor() const override { return 0; };
	virtual int                   GetTeamId() const override { return 0; };

	virtual bool                  IsFallen() const override { return false; };
	virtual bool                  IsDead() const override { return false; };
	virtual int                   IsGod() override { return 0; };
	virtual void                  Fall(Vec3 hitPos = Vec3(0, 0, 0)) override {};
	virtual bool                  AllowLandingBob() override { return false; };

	virtual void                  PlayAction(const char* action, const char* extension, bool looping = false) override {};
	virtual IAnimationGraphState* GetAnimationGraphState() override { return {}; };
	virtual void                  ResetAnimationState() override {};

	virtual void                  CreateScriptEvent(const char* event, float value, const char* str = NULL) override {};
	virtual bool                  BecomeAggressiveToAgent(EntityId entityID) override { return false; };

	virtual void                  SetFacialAlertnessLevel(int alertness) override {};
	virtual void                  RequestFacialExpression(const char* pExpressionName = NULL, f32* sequenceLength = NULL) override {};
	virtual void                  PrecacheFacialExpression(const char* pExpressionName) override {};

	virtual EntityId              GetGrabbedEntityId() const override { return {}; };

	virtual void                  HideAllAttachments(bool isHiding) override {};

	virtual void                  SetIKPos(const char* pLimbName, const Vec3& goalPos, int priority) override {};

	virtual void                  SetViewInVehicle(Quat viewRotation) override {};
	virtual void                  SetViewRotation(const Quat& rotation) override {};
	virtual Quat                  GetViewRotation() const override { return {}; };

	virtual bool                  IsFriendlyEntity(EntityId entityId, bool bUsingAIIgnorePlayer = true) const override { return true; };

	//virtual Vec3 GetViewAngleOffset() override {};
	virtual Vec3                 GetLocalEyePos() const override { return {}; };

	virtual void                 CameraShake(float angle, float shift, float duration, float frequency, Vec3 pos, int ID, const char* source = "") override {};

	virtual IItem*               GetHolsteredItem() const override { return {}; };
	virtual void                 HolsterItem(bool holster, bool playSelect = true, float selectSpeedBias = 1.0f, bool hideLeftHandObject = true) override {};
	//virtual IItem *GetCurrentItem() const override {};
	virtual IItem*               GetCurrentItem(bool includeVehicle = false) const override { return {}; };
	virtual bool                 DropItem(EntityId itemId, float impulseScale = 1.0f, bool selectNext = true, bool byDeath = false) override { return true; };
	virtual IInventory*          GetInventory() const override { return {}; };
	virtual void                 NotifyCurrentItemChanged(IItem* newItem) override {};

	virtual IMovementController* GetMovementController() const override { return {}; };

	// get currently linked vehicle, or NULL
	virtual IEntity* LinkToVehicle(EntityId vehicleId) override { return {}; };

	virtual IEntity* GetLinkedEntity() const override { return {}; };

	virtual uint8    GetSpectatorMode() const override { return 0; };

	virtual bool     IsThirdPerson() const override { return false; };
	virtual void     ToggleThirdPerson() override {};

	virtual bool     IsStillWaitingOnServerUseResponse() const { return false; }
	virtual void     SetStillWaitingOnServerUseResponse(bool waiting) {}

	virtual void     SetFlyMode(uint8 flyMode) {};
	virtual uint8    GetFlyMode() const { return 0; };

	//virtual void SendRevive(const Vec3& position, const Quat& orientation, int team, bool clearInventory) override {};

	virtual void                      Release() override {};

	virtual bool                      IsPlayer() const override { return true; };
	virtual bool                      IsClient() const override { return (m_pEntity->GetFlags() & ENTITY_FLAG_LOCAL_PLAYER) != 0; };
	virtual bool                      IsMigrating() const override { return false; };
	virtual void                      SetMigrating(bool isMigrating) override {};

	virtual void                      InitLocalPlayer() override {};

	virtual const char*               GetActorClassName() const override { return ""; };
	virtual ActorClass                GetActorClass() const override { return {}; };

	virtual const char*               GetEntityClassName() const override { return m_pEntity->GetClass()->GetName(); };

	virtual void                      SerializeLevelToLevel(TSerialize& ser) override {};
	virtual void                      ProcessEvent(const SEntityEvent& event) override {};

	virtual IAnimatedCharacter*       GetAnimatedCharacter() override { return {}; };
	virtual const IAnimatedCharacter* GetAnimatedCharacter() const override { return {}; };
	virtual void                      PlayExactPositioningAnimation(const char* sAnimationName, bool bSignal, const Vec3& vPosition, const Vec3& vDirection, float startWidth, float startArcAngle, float directionTolerance) override {};
	virtual void                      CancelExactPositioningAnimation() override {};
	virtual void                      PlayAnimation(const char* sAnimationName, bool bSignal) override {};

	// Respawn the actor to some intiial data (used by CheckpointSystem)
	virtual bool Respawn()
	{
		CryWarning(VALIDATOR_MODULE_GAME, VALIDATOR_WARNING, "Use of IActor::Respawn when not implemented!");
		return false;
	}

	// Reset the actor to its initial location (used by CheckpointSystem)
	virtual void ResetToSpawnLocation()
	{
		CryWarning(VALIDATOR_MODULE_GAME, VALIDATOR_WARNING, "Use of IActor::ResetToSpawnLocation when not implemented!");
	}

	// Can the actor currently break through glass (used by ActionGame)
	virtual bool CanBreakGlass() const
	{
		return false;
	}

	// Forces the actor break through glass if allowed (used by ActionGame)
	virtual bool MustBreakGlass() const
	{
		return false;
	}

	// Enables/Disables time demo mode.
	// Some movement/view direction things work differently when running under time demo.
	virtual void EnableTimeDemo(bool bTimeDemo) override {};

	uint16       GetChannelId() const
	{
		return GetGameObject()->GetChannelId();
	}
	void SetChannelId(uint16 id)
	{
		GetGameObject()->SetChannelId(id);
	}

	virtual void SwitchDemoModeSpectator(bool activate) override {};

	//virtual void NotifyLeaveFallAndPlay() override {};
	//virtual void NotifyInventoryAmmoChange(IEntityClass* pAmmoClass, int amount) override {};

	virtual void SetCustomHead(const char* customHead) {};// override {};

	// IVehicle
	virtual IVehicle* GetLinkedVehicle() const override { return {}; };
	virtual bool      GetValidPositionNearby(const Vec3& proposedPosition, Vec3& adjustedPosition) const override { return true; };
	virtual void      SetExpectedPhysicsPos(const Vec3& expectedPosition) override {};

	virtual void      OnAIProxyEnabled(bool enabled) override {};
	virtual void      OnReturnedToPool() override {};
	virtual void      OnPreparedFromPool() override {};
	virtual void      OnShiftWorld() override {};

	virtual void      MountedGunControllerEnabled(bool val) {};
	virtual bool      MountedGunControllerEnabled() const { return false; }

	virtual bool      ShouldMuteWeaponSoundStimulus() const override { return false; };

	// Populates list of physics entities to skip for IK raycasting. returns num Entities to skip
	virtual int  GetPhysicalSkipEntities(IPhysicalEntity** pSkipList, const int maxSkipSize) const { return 0; }

	virtual void OnReused(IEntity* pEntity, SEntitySpawnParams& params) override {};

	virtual bool IsInteracting() const override { return false; };
	//~IActor

public:
	CActionBridgeActorComponent();
	virtual ~CActionBridgeActorComponent();

	// IEntityComponent
	virtual void Initialize() override {};

	// Reflect type to set a unique identifier for this component
	static void ReflectType(Schematyc::CTypeDesc<CActionBridgeActorComponent>& desc)
	{
		desc.SetGUID("{658ABCA6-82A8-4B7A-B763-B13956121FB9}"_cry_guid);
		desc.SetComponentFlags({ IEntityComponent::EFlags::Singleton, IEntityComponent::EFlags::HiddenFromUser });
	}

	virtual Cry::Entity::EventFlags GetEventMask() const override { return {}; };
	// ~IEntityComponent
};