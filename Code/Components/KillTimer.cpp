#include "StdAfx.h"
#include "KillTimer.h"

#include <CrySchematyc/Env/Elements/EnvComponent.h>
#include <CrySchematyc/Env/Elements/EnvFunction.h>
#include <CrySchematyc/Env/Elements/EnvSignal.h>
#include <CrySchematyc/Env/IEnvRegistrar.h>

namespace
{
	static void RegisterKillTimerComponent(Schematyc::IEnvRegistrar& registrar)
	{
		Schematyc::CEnvRegistrationScope scope = registrar.Scope(IEntity::GetEntityScopeGUID());
		{
			Schematyc::CEnvRegistrationScope componentScope = scope.Register(SCHEMATYC_MAKE_ENV_COMPONENT(CKillTimerComponent));
		}
	}

	CRY_STATIC_AUTO_REGISTER_FUNCTION(&RegisterKillTimerComponent);
}

CKillTimerComponent::CKillTimerComponent() 
{
}

CKillTimerComponent::~CKillTimerComponent()
{
}

void CKillTimerComponent::Initialize()
{
	
}

Cry::Entity::EventFlags CKillTimerComponent::GetEventMask() const
{
	return
		Cry::Entity::EEvent::TimerExpired |
		Cry::Entity::EEvent::Update |
		Cry::Entity::EEvent::Reset |
		Cry::Entity::EEvent::Remove;
}

void CKillTimerComponent::ProcessEvent(const SEntityEvent& event)
{
	switch (event.event)
	{
	case Cry::Entity::EEvent::Update:
	{
		if (gEnv->pEntitySystem->GetEntity(parentEntity))
		{
			if (animComponent)
			{
				if (ICharacterInstance* pCharInstance = animComponent->GetCharacter())
				{
					if (IAttachmentManager* pAttachmentMgr = pCharInstance->GetIAttachmentManager())
					{
						if (IAttachment* pAttachment = pAttachmentMgr->GetInterfaceByName(attachmentName.c_str()))
						{
							m_pEntity->SetWorldTM(Matrix34(pAttachment->GetAttWorldAbsolute()));
						}
					}
				}
			}
		}

		if (PFX1Emitter)
			PFX1Emitter->SetLocation(QuatTS(m_pEntity->GetWorldTM()));
	}
	break;
	case Cry::Entity::EEvent::TimerExpired:
	{
		switch (event.nParam[0])
		{
		case 1:
		{
			gEnv->pEntitySystem->RemoveEntity(m_pEntity->GetId());
		}
		break;
		}
	}
	break;
	case Cry::Entity::EEvent::Remove:
	{
		if (PFX1Emitter)
		{
			if (gEnv->IsEditor())
			{
				if (gEnv->IsEditorGameMode())
					PFX1Emitter->Kill();
			}
			else
			{
				PFX1Emitter->Kill();
			}
		}
	}
	break;
	}
}