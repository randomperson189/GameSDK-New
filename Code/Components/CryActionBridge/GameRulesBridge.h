// Copyright 2016-2019 Crytek GmbH / Crytek Group. All rights reserved.
#pragma once

#include "StdAfx.h"

#include <CryCore/StaticInstanceList.h>
#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CryEntitySystem/IEntitySystem.h>
#include <IGameRulesSystem.h>

class CActionBridgeGameRulesComponent final : public IGameRules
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

	virtual void SetChannelId(uint16 id) {};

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

	// IGameRules
	// Summary
	//   Returns wether the disconnecting client should be kept for a few more moments or not.
	virtual bool ShouldKeepClient(int channelId, EDisconnectionCause cause, const char* desc) const override { return true; };

	// Summary
	//   Called after level loading, to precache anything needed.
	virtual void PrecacheLevel() override {};

	// Summary
	//   Called from different subsystem to pre-cache needed game resources for the level
	virtual void PrecacheLevelResource(const char* resourceName, EGameResourceType resourceType) override {};

	// Summary
	//	 Checks to see whether the xml node ref exists in the precache map, keyed by filename. If it does, it returns it. If it doesn't, it returns a NULL ref
	virtual XmlNodeRef FindPrecachedXmlFile(const char* sFilename) override { return {}; };

	// client notification
	virtual void OnDisconnect(EDisconnectionCause cause, const char* desc) override {}; // notification to the client that he has been disconnected

	// Summary
	//   Notifies the server when a client is connecting
	virtual bool OnClientConnect(int channelId, bool isReset) override { return true; };

	// Summary
	//   Notifies the server when a client is disconnecting
	virtual void OnClientDisconnect(int channelId, EDisconnectionCause cause, const char* desc, bool keepClient) override {};

	// Summary
	//   Notifies the server when a client has entered the current game
	virtual bool OnClientEnteredGame(int channelId, bool isReset) override { return true; };

	// Summary
	//   Notifies when an entity has spawn
	virtual void OnEntitySpawn(IEntity* pEntity) override {};

	// Summary
	//   Notifies when an entity has been removed
	virtual void OnEntityRemoved(IEntity* pEntity) override {};

	// Summary
	//   Notifies when an entity has been reused
	virtual void OnEntityReused(IEntity* pEntity, SEntitySpawnParams& params, EntityId prevId) override {};

	// Summary
	//   Broadcasts a message to the clients in the game
	// Parameters
	//   type - indicated the message type
	//   msg - the message to be sent
	virtual void SendTextMessage(ETextMessageType type, const char* msg, uint32 to = eRMI_ToAllClients, int channelId = -1,
		const char* p0 = 0, const char* p1 = 0, const char* p2 = 0, const char* p3 = 0) override {};

	// Summary
	//   Broadcasts a chat message to the clients in the game which are part of the target
	// Parameters
	//   type - indicated the message type
	//   sourceId - EntityId of the sender of this message
	//   targetId - EntityId of the target, used in case type is set to eChatToTarget
	//   msg - the message to be sent
	virtual void SendChatMessage(EChatMessageType type, EntityId sourceId, EntityId targetId, const char* msg) override {};

	// Summary
	//   Performs client tasks needed for an hit
	// Parameters
	//   hitInfo - structure holding all the information about the hit
	// See Also
	//   ServerHit, ServerSimpleHit
	virtual void ClientHit(const HitInfo& hitInfo) override {};

	// Summary
	//   Performs server tasks needed for an hit
	// Parameters
	//   hitInfo - structure holding all the information about the hit
	// See Also
	//   ClientHit, ServerSimpleHit
	virtual void ServerHit(const HitInfo& hitInfo) override {};

	// Summary
	//   Returns the Id of an HitType from its name
	// Parameters
	//   type - name of the HitType
	// Returns
	//   Id of the HitType
	// See Also
	//   HitInfo, GetHitType
	virtual int GetHitTypeId(const uint32 crc) const override { return 0; };
	virtual int GetHitTypeId(const char* type) const override { return 0; };

	// Summary
	//   Returns the name of an HitType from its id
	// Parameters
	//   id - Id of the HitType
	// Returns
	//   Name of the HitType
	// See Also
	//   HitInfo, GetHitTypeId
	virtual const char* GetHitType(int id) const override { return ""; };

	// Summary
	//   Notifies that a vehicle got destroyed
	virtual void OnVehicleDestroyed(EntityId id) override {};

	// Summary
	//   Notifies that a vehicle got submerged
	virtual void OnVehicleSubmerged(EntityId id, float ratio) override {};

	// Summary
	//   Check if a player should be able to enter a vehicle
	// Parameters
	//   playerId - Id of the player attempting to enter a vehicle
	virtual bool CanEnterVehicle(EntityId playerId) override { return true; };

	// Summary
	//   Resolves Vehicle event
	virtual void OnVehicleEvent(IVehicle* pVehicle, EVehicleEvent event, const SVehicleEventParams& params) {}

	// Summary
	//   Prepares an entity to be allowed to respawn
	// Parameters
	//   entityId - Id of the entity which needs to respawn
	// See Also
	//   HasEntityRespawnData, ScheduleEntityRespawn, AbortEntityRespawn
	virtual void CreateEntityRespawnData(EntityId entityId) override {};

	// Summary
	//   Indicates if an entity has respawn data
	// Description
	//   Respawn data can be created used the function CreateEntityRespawnData.
	// Parameters
	//   entityId - Id of the entity which needs to respawn
	// See Also
	//   CreateEntityRespawnData, ScheduleEntityRespawn, AbortEntityRespawn
	virtual bool HasEntityRespawnData(EntityId entityId) const override { return true; };

	// Summary
	//   Schedules an entity to respawn
	// Parameters
	//   entityId - Id of the entity which needs to respawn
	//   unique - if set to true, this will make sure the entity isn't spawn a
	//            second time in case it currently exist
	//   timer - time in second until the entity is respawned
	// See Also
	//   CreateEntityRespawnData, HasEntityRespawnData, AbortEntityRespawn
	virtual void ScheduleEntityRespawn(EntityId entityId, bool unique, float timer) override {};

	// Summary
	//   Aborts a scheduled respawn of an entity
	// Parameters
	//   entityId - Id of the entity which needed to respawn
	//   destroyData - will force the respawn data set by CreateEntityRespawnData
	//                 to be removed
	// See Also
	//   CreateEntityRespawnData, CreateEntityRespawnData, ScheduleEntityRespawn
	virtual void AbortEntityRespawn(EntityId entityId, bool destroyData) override {};

	// Summary
	//   Schedules an entity to be removed from the level
	// Parameters
	//   entityId - EntityId of the entity to be removed
	//   timer - time in seconds until which the entity should be removed
	//   visibility - performs a visibility check before removing the entity
	// Remarks
	//   If the visibility check has been requested, the timer will be restarted
	//   in case the entity is visible at the time the entity should have been
	//   removed.
	// See Also
	//   AbortEntityRemoval
	virtual void ScheduleEntityRemoval(EntityId entityId, float timer, bool visibility) override {};

	// Summary
	//   Cancel the scheduled removal of an entity
	// Parameters
	//   entityId - EntityId of the entity which was scheduled to be removed
	virtual void AbortEntityRemoval(EntityId entityId) override {};

	// Summary
	//   Registers a listener which will be called every time for every hit.
	// Parameters
	//   pHitListener - a pointer to the hit listener
	// See Also
	//   RemoveHitListener, IHitListener
	virtual void AddHitListener(IHitListener* pHitListener) override {};

	// Summary
	//   Removes a registered hit listener
	// Parameters
	//   pHitListener - a pointer to the hit listener
	// See Also
	//   AddHitListener
	virtual void RemoveHitListener(IHitListener* pHitListener) override {};

	// Summary
	//		Gets called when two entities collide, gamerules should dispatch this
	//		call also to Script functions
	// Parameters
	//  pEvent - physics event containing the necessary info
	virtual bool OnCollision(const SGameCollision& event) override { return true; };

	// Summary
	//		Gets called when two entities collide, and determines if AI should receive stiulus
	// Parameters
	//  pEvent - physics event containing the necessary info
	virtual void OnCollision_NotifyAI(const EventPhys* pEvent) override {};

	// allows gamerules to extend the 'status' command
	virtual void ShowStatus() override {};

	// Summary
	//    Checks if game time is limited
	virtual bool IsTimeLimited() const override { return false; };

	// Summary
	//    Gets remaining game time
	virtual float GetRemainingGameTime() const override { return 0; };

	// Summary
	//    Sets remaining game time
	virtual void SetRemainingGameTime(float seconds) override {};

	// Clear all migrating players' details
	virtual void ClearAllMigratingPlayers(void) override {};

	// Summary
	// Set the game channel for a migrating player name, returns the entityId for that player
	virtual EntityId SetChannelForMigratingPlayer(const char* name, uint16 channelID) override { return {}; };

	// Summary
	// Store the details of a migrating player
	virtual void StoreMigratingPlayer(IActor* pActor) override {};

	// Summary
	// Get the name of the team with the specified ID, or NULL if no team with that ID is known
	virtual const char* GetTeamName(int teamId) const override { return ""; };
	// ~IGameRules

public:
	CActionBridgeGameRulesComponent();
	virtual ~CActionBridgeGameRulesComponent();

	// IEntityComponent
	virtual void Initialize() override {};

	// Reflect type to set a unique identifier for this component
	static void ReflectType(Schematyc::CTypeDesc<CActionBridgeGameRulesComponent>& desc)
	{
		desc.SetGUID("{8C3072E1-6BF1-4944-9DF6-95AA5848F4DB}"_cry_guid);
		desc.SetComponentFlags({ IEntityComponent::EFlags::Singleton, IEntityComponent::EFlags::HiddenFromUser });
	}

	virtual Cry::Entity::EventFlags GetEventMask() const override { return {}; };

	virtual void ProcessEvent(const SEntityEvent& event) override {};
	// ~IEntityComponent
};