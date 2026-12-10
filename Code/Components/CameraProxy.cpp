// Copyright 2017-2019 Crytek GmbH / Crytek Group. All rights reserved.
#include "StdAfx.h"
#include "CameraProxy.h"

#include <CrySchematyc/Reflection/TypeDesc.h>
#include <CrySchematyc/Utils/EnumFlags.h>
#include <CrySchematyc/Env/IEnvRegistry.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>
#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/Elements/EnvFunction.h>
#include <CrySchematyc/Env/Elements/EnvSignal.h>
#include <CrySchematyc/ResourceTypes.h>
#include <CrySchematyc/MathTypes.h>
#include <CrySchematyc/Utils/SharedString.h>
#include <CryCore/StaticInstanceList.h>

static void RegisterCameraProxyComponent(Schematyc::IEnvRegistrar& registrar)
{
	Schematyc::CEnvRegistrationScope scope = registrar.Scope(IEntity::GetEntityScopeGUID());
	{
		Schematyc::CEnvRegistrationScope componentScope = scope.Register(SCHEMATYC_MAKE_ENV_COMPONENT(CCameraProxyComponent));
		{
		}
	}
}

CRY_STATIC_AUTO_REGISTER_FUNCTION(&RegisterCameraProxyComponent)

void CCameraProxyComponent::Initialize()
{
	
}

Cry::Entity::EventFlags CCameraProxyComponent::GetEventMask() const
{
	return
		Cry::Entity::EEvent::Initialize |
		Cry::Entity::EEvent::Update |
		Cry::Entity::EEvent::Remove;
}

void CCameraProxyComponent::ProcessEvent(const SEntityEvent& event)
{
	switch (event.event)
	{
	case Cry::Entity::EEvent::Initialize:
	{
		// Define the camera component's interface ID (from ReflectType)
		const CryInterfaceID cameraComponentGUID = "{A4CB0508-5F07-46B4-B6D4-AB76BFD550F4}"_cry_guid;

		// Array to store all components of this type
		DynArray<IEntityComponent*> components;
		m_pEntity->GetComponentsByTypeId(cameraComponentGUID, components);

		for (IEntityComponent* pComponent : components)
		{
			if (auto* pCameraComponent = static_cast<Cry::DefaultComponents::CCameraComponent*>(pComponent))
			{
				SEntitySpawnParams spawnParams;
				spawnParams.sName = "CameraProxy";

				if (IEntity* pProxyEntity = gEnv->pEntitySystem->SpawnEntity(spawnParams))
				{
					pProxyEntity->SetWorldTM(pCameraComponent->GetWorldTransformMatrix());

					if (IView* pView = gEnv->pGameFramework->GetIViewSystem()->CreateView())
					{
						pView->LinkTo(pProxyEntity);

						viewProxies.push_back({ pCameraComponent, pProxyEntity, pView });
					}
					else
					{
						gEnv->pEntitySystem->RemoveEntity(pProxyEntity->GetId());
						continue;
					}
				}
			}
		}
	}
	break;
	case Cry::Entity::EEvent::Update:
	{
		for (ViewProxy& proxy : viewProxies)
		{
			// Synchronize transform.
			proxy.entity->SetWorldTM(proxy.cameraComponent->GetWorldTransformMatrix());

			// Synchronize FOV.
			SViewParams params = *proxy.view->GetCurrentParams();
			params.fov = proxy.cameraComponent->GetFieldOfView().ToRadians();
			proxy.view->SetCurrentParams(params);
		}
	}
	break;
	case Cry::Entity::EEvent::Remove:
	{
		for (ViewProxy& proxy : viewProxies)
		{
			gEnv->pGameFramework->GetIViewSystem()->RemoveView(proxy.view);
			gEnv->pEntitySystem->RemoveEntity(proxy.entity->GetId());
		}

		viewProxies.clear();
	}
	break;
	}
}