#include <FoundationEngine/World/ECS/Component/ComponentBehaviour.h>
#include <FoundationEngine/World/Actor/Actor.h>
#include <FoundationEngine/World/Actor/ActorAccessor.h>
#include <FoundationEngine/World/ECS/Component/Name.h>
#include <FoundationEngine/Log/Exception.h>
#include <FoundationEngine/World/World.h>

namespace SeedCore
{
	Actor ComponentBehaviour::GetActor()const
	{
		if (!world_)
		{
			return Actor();
		}
		return ActorAccessor::Make(*world_, entity_);
	}

	World& ComponentBehaviour::GetWorld()const
	{
		return *world_;
	}

	const String& ComponentBehaviour::GetName()const
	{
		return id_->name_;
	}

	void ComponentBehaviour::DispatchAttach()
	{
		if (id_ && id_->hooks_ && id_->hooks_->attach_)
		{
#if SC_DEBUG || SC_DEVELOP
			if (faulted_)
			{
				return;
			}

			EXCEPTION_RECORD record{};
			Bool faulted = [this, &record]() -> Bool
				{
					__try
					{
						id_->hooks_->attach_(this);
						return false;
					}
					__except (record = *GetExceptionInformation()->ExceptionRecord, EXCEPTION_EXECUTE_HANDLER)
					{
						return true;
					}
				}();
			if (faulted && !faulted_)
			{
				faulted_ = true;
				const Name* name = GetActor().GetComponent<Name>();
				SC_LOG_EXCEPTION(record, "[{}] OnAttach (Actor: {})", id_->name_.c_str(), name ? name->name_.c_str() : "名前なし");
			}
#else
			id_->hooks_->attach_(this);
#endif
		}
	}

	void ComponentBehaviour::DispatchDetach()
	{
		if (id_ && id_->hooks_ && id_->hooks_->detach_)
		{
#if SC_DEBUG || SC_DEVELOP
			if (faulted_)
			{
				return;
			}

			EXCEPTION_RECORD record{};
			Bool faulted = [this, &record]() -> Bool
				{
					__try
					{
						id_->hooks_->detach_(this);
						return false;
					}
					__except (record = *GetExceptionInformation()->ExceptionRecord, EXCEPTION_EXECUTE_HANDLER)
					{
						return true;
					}
				}();
			if (faulted && !faulted_)
			{
				faulted_ = true;
				const Name* name = GetActor().GetComponent<Name>();
				SC_LOG_EXCEPTION(record, "[{}] OnDetach (Actor: {})", id_->name_.c_str(), name ? name->name_.c_str() : "名前なし");
			}
#else
			id_->hooks_->detach_(this);
#endif
		}
	}

	void ComponentBehaviour::DispatchAwake()
	{
		if (id_ && id_->hooks_ && id_->hooks_->awake_)
		{
#if SC_DEBUG || SC_DEVELOP
			if (faulted_)
			{
				return;
			}

			EXCEPTION_RECORD record{};
			Bool faulted = [this, &record]() -> Bool
				{
					__try
					{
						id_->hooks_->awake_(this);
						return false;
					}
					__except (record = *GetExceptionInformation()->ExceptionRecord, EXCEPTION_EXECUTE_HANDLER)
					{
						return true;
					}
				}();
			if (faulted && !faulted_)
			{
				faulted_ = true;
				const Name* name = GetActor().GetComponent<Name>();
				SC_LOG_EXCEPTION(record, "[{}] OnAwake (Actor: {})", id_->name_.c_str(), name ? name->name_.c_str() : "名前なし");
			}
#else
			id_->hooks_->awake_(this);
#endif
		}
	}

	void ComponentBehaviour::DispatchStart()
	{
		if (id_ && id_->hooks_ && id_->hooks_->start_)
		{
#if SC_DEBUG || SC_DEVELOP
			if (faulted_)
			{
				return;
			}

			EXCEPTION_RECORD record{};
			Bool faulted = [this, &record]() -> Bool
				{
					__try
					{
						id_->hooks_->start_(this);
						return false;
					}
					__except (record = *GetExceptionInformation()->ExceptionRecord, EXCEPTION_EXECUTE_HANDLER)
					{
						return true;
					}
				}();
			if (faulted && !faulted_)
			{
				faulted_ = true;
				const Name* name = GetActor().GetComponent<Name>();
				SC_LOG_EXCEPTION(record, "[{}] OnStart (Actor: {})", id_->name_.c_str(), name ? name->name_.c_str() : "名前なし");
			}
#else
			id_->hooks_->start_(this);
#endif
		}
	}

	void ComponentBehaviour::DispatchTick(Float elapsedTime)
	{
		if (id_ && id_->hooks_ && id_->hooks_->tick_)
		{
#if SC_DEBUG || SC_DEVELOP
			if (faulted_)
			{
				return;
			}

			EXCEPTION_RECORD record{};
			Bool faulted = [this, elapsedTime, &record]() -> Bool
				{
					__try
					{
						id_->hooks_->tick_(this, elapsedTime);
						return false;
					}
					__except (record = *GetExceptionInformation()->ExceptionRecord, EXCEPTION_EXECUTE_HANDLER)
					{
						return true;
					}
				}();
			if (faulted && !faulted_)
			{
				faulted_ = true;
				const Name* name = GetActor().GetComponent<Name>();
				SC_LOG_EXCEPTION(record, "[{}] OnTick (Actor: {})", id_->name_.c_str(), name ? name->name_.c_str() : "名前なし");
			}
#else
			id_->hooks_->tick_(this, elapsedTime);
#endif
		}
	}

	void ComponentBehaviour::DispatchFixedTick(Float elapsedTime)
	{
		if (id_ && id_->hooks_ && id_->hooks_->fixedTick_)
		{
#if SC_DEBUG || SC_DEVELOP
			if (faulted_)
			{
				return;
			}

			EXCEPTION_RECORD record{};
			Bool faulted = [this, elapsedTime, &record]() -> Bool
				{
					__try
					{
						id_->hooks_->fixedTick_(this, elapsedTime);
						return false;
					}
					__except (record = *GetExceptionInformation()->ExceptionRecord, EXCEPTION_EXECUTE_HANDLER)
					{
						return true;
					}
				}();
			if (faulted && !faulted_)
			{
				faulted_ = true;
				const Name* name = GetActor().GetComponent<Name>();
				SC_LOG_EXCEPTION(record, "[{}] OnFixedTick (Actor: {})", id_->name_.c_str(), name ? name->name_.c_str() : "名前なし");
			}
#else
			id_->hooks_->fixedTick_(this, elapsedTime);
#endif
		}
	}

	void ComponentBehaviour::DispatchLateTick(Float elapsedTime)
	{
		if (id_ && id_->hooks_ && id_->hooks_->lateTick_)
		{
#if SC_DEBUG || SC_DEVELOP
			if (faulted_)
			{
				return;
			}

			EXCEPTION_RECORD record{};
			Bool faulted = [this, elapsedTime, &record]() -> Bool
				{
					__try
					{
						id_->hooks_->lateTick_(this, elapsedTime);
						return false;
					}
					__except (record = *GetExceptionInformation()->ExceptionRecord, EXCEPTION_EXECUTE_HANDLER)
					{
						return true;
					}
				}();
			if (faulted && !faulted_)
			{
				faulted_ = true;
				const Name* name = GetActor().GetComponent<Name>();
				SC_LOG_EXCEPTION(record, "[{}] OnLateTick (Actor: {})", id_->name_.c_str(), name ? name->name_.c_str() : "名前なし");
			}
#else
			id_->hooks_->lateTick_(this, elapsedTime);
#endif
		}
	}

	void ComponentBehaviour::DispatchEditorTick(Float elapsedTime)
	{
		if (id_ && id_->hooks_ && id_->hooks_->editorTick_)
		{
#if SC_DEBUG || SC_DEVELOP
			if (faulted_)
			{
				return;
			}

			EXCEPTION_RECORD record{};
			Bool faulted = [this, elapsedTime, &record]() -> Bool
				{
					__try
					{
						id_->hooks_->editorTick_(this, elapsedTime);
						return false;
					}
					__except (record = *GetExceptionInformation()->ExceptionRecord, EXCEPTION_EXECUTE_HANDLER)
					{
						return true;
					}
				}();
			if (faulted && !faulted_)
			{
				faulted_ = true;
				const Name* name = GetActor().GetComponent<Name>();
				SC_LOG_EXCEPTION(record, "[{}] OnEditorTick (Actor: {})", id_->name_.c_str(), name ? name->name_.c_str() : "名前なし");
			}
#else
			id_->hooks_->editorTick_(this, elapsedTime);
#endif
		}
	}

	void ComponentBehaviour::DispatchDestroy()
	{
		if (id_ && id_->hooks_ && id_->hooks_->destroy_)
		{
#if SC_DEBUG || SC_DEVELOP
			if (faulted_)
			{
				return;
			}

			EXCEPTION_RECORD record{};
			Bool faulted = [this, &record]() -> Bool
				{
					__try
					{
						id_->hooks_->destroy_(this);
						return false;
					}
					__except (record = *GetExceptionInformation()->ExceptionRecord, EXCEPTION_EXECUTE_HANDLER)
					{
						return true;
					}
				}();
			if (faulted && !faulted_)
			{
				faulted_ = true;
				const Name* name = GetActor().GetComponent<Name>();
				SC_LOG_EXCEPTION(record, "[{}] OnDestroy (Actor: {})", id_->name_.c_str(), name ? name->name_.c_str() : "名前なし");
			}
#else
			id_->hooks_->destroy_(this);
#endif
		}
	}

	void ComponentBehaviour::DispatchInspectorGUI()
	{
		if (id_ && id_->hooks_ && id_->hooks_->inspectorGUI_)
		{
#if SC_DEBUG || SC_DEVELOP
			if (faulted_)
			{
				return;
			}

			EXCEPTION_RECORD record{};
			Bool faulted = [this, &record]() -> Bool
				{
					__try
					{
						id_->hooks_->inspectorGUI_(this);
						return false;
					}
					__except (record = *GetExceptionInformation()->ExceptionRecord, EXCEPTION_EXECUTE_HANDLER)
					{
						return true;
					}
				}();
			if (faulted && !faulted_)
			{
				faulted_ = true;
				const Name* name = GetActor().GetComponent<Name>();
				SC_LOG_EXCEPTION(record, "[{}] OnInspectorGUI (Actor: {})", id_->name_.c_str(), name ? name->name_.c_str() : "名前なし");
			}
#else
			id_->hooks_->inspectorGUI_(this);
#endif
		}
	}

	void ComponentBehaviour::DispatchCollisionEnter(const Actor& other)
	{
		if (id_ && id_->hooks_ && id_->hooks_->collisionEnter_)
		{
#if SC_DEBUG || SC_DEVELOP
			if (faulted_)
			{
				return;
			}

			EXCEPTION_RECORD record{};
			Bool faulted = [this, other, &record]() -> Bool
				{
					__try
					{
						id_->hooks_->collisionEnter_(this, other);
						return false;
					}
					__except (record = *GetExceptionInformation()->ExceptionRecord, EXCEPTION_EXECUTE_HANDLER)
					{
						return true;
					}
				}();
			if (faulted && !faulted_)
			{
				faulted_ = true;
				const Name* name = GetActor().GetComponent<Name>();
				SC_LOG_EXCEPTION(record, "[{}] OnCollisionEnter (Actor: {})", id_->name_.c_str(), name ? name->name_.c_str() : "名前なし");
			}
#else
			id_->hooks_->collisionEnter_(this, other);
#endif
		}
	}

	void ComponentBehaviour::DispatchCollisionStay(const Actor& other)
	{
		if (id_ && id_->hooks_ && id_->hooks_->collisionStay_)
		{
#if SC_DEBUG || SC_DEVELOP
			if (faulted_)
			{
				return;
			}

			EXCEPTION_RECORD record{};
			Bool faulted = [this, other, &record]() -> Bool
				{
					__try
					{
						id_->hooks_->collisionStay_(this, other);
						return false;
					}
					__except (record = *GetExceptionInformation()->ExceptionRecord, EXCEPTION_EXECUTE_HANDLER)
					{
						return true;
					}
				}();
			if (faulted && !faulted_)
			{
				faulted_ = true;
				const Name* name = GetActor().GetComponent<Name>();
				SC_LOG_EXCEPTION(record, "[{}] OnCollisionStay (Actor: {})", id_->name_.c_str(), name ? name->name_.c_str() : "名前なし");
			}
#else
			id_->hooks_->collisionStay_(this, other);
#endif
		}
	}

	void ComponentBehaviour::DispatchCollisionExit(const Actor& other)
	{
		if (id_ && id_->hooks_ && id_->hooks_->collisionExit_)
		{
#if SC_DEBUG || SC_DEVELOP
			if (faulted_)
			{
				return;
			}

			EXCEPTION_RECORD record{};
			Bool faulted = [this, other, &record]() -> Bool
				{
					__try
					{
						id_->hooks_->collisionExit_(this, other);
						return false;
					}
					__except (record = *GetExceptionInformation()->ExceptionRecord, EXCEPTION_EXECUTE_HANDLER)
					{
						return true;
					}
				}();
			if (faulted && !faulted_)
			{
				faulted_ = true;
				const Name* name = GetActor().GetComponent<Name>();
				SC_LOG_EXCEPTION(record, "[{}] OnCollisionExit (Actor: {})", id_->name_.c_str(), name ? name->name_.c_str() : "名前なし");
			}
#else
			id_->hooks_->collisionExit_(this, other);
#endif
		}
	}

	void ComponentBehaviour::DispatchTriggerEnter(const Actor& other)
	{
		if (id_ && id_->hooks_ && id_->hooks_->triggerEnter_)
		{
#if SC_DEBUG || SC_DEVELOP
			if (faulted_)
			{
				return;
			}

			EXCEPTION_RECORD record{};
			Bool faulted = [this, other, &record]() -> Bool
				{
					__try
					{
						id_->hooks_->triggerEnter_(this, other);
						return false;
					}
					__except (record = *GetExceptionInformation()->ExceptionRecord, EXCEPTION_EXECUTE_HANDLER)
					{
						return true;
					}
				}();
			if (faulted && !faulted_)
			{
				faulted_ = true;
				const Name* name = GetActor().GetComponent<Name>();
				SC_LOG_EXCEPTION(record, "[{}] OnTriggerEnter (Actor: {})", id_->name_.c_str(), name ? name->name_.c_str() : "名前なし");
			}
#else
			id_->hooks_->triggerEnter_(this, other);
#endif
		}
	}

	void ComponentBehaviour::DispatchTriggerStay(const Actor& other)
	{
		if (id_ && id_->hooks_ && id_->hooks_->triggerStay_)
		{
#if SC_DEBUG || SC_DEVELOP
			if (faulted_)
			{
				return;
			}

			EXCEPTION_RECORD record{};
			Bool faulted = [this, other, &record]() -> Bool
				{
					__try
					{
						id_->hooks_->triggerStay_(this, other);
						return false;
					}
					__except (record = *GetExceptionInformation()->ExceptionRecord, EXCEPTION_EXECUTE_HANDLER)
					{
						return true;
					}
				}();
			if (faulted && !faulted_)
			{
				faulted_ = true;
				const Name* name = GetActor().GetComponent<Name>();
				SC_LOG_EXCEPTION(record, "[{}] OnTriggerStay (Actor: {})", id_->name_.c_str(), name ? name->name_.c_str() : "名前なし");
			}
#else
			id_->hooks_->triggerStay_(this, other);
#endif
		}
	}

	void ComponentBehaviour::DispatchTriggerExit(const Actor& other)
	{
		if (id_ && id_->hooks_ && id_->hooks_->triggerExit_)
		{
#if SC_DEBUG || SC_DEVELOP
			if (faulted_)
			{
				return;
			}

			EXCEPTION_RECORD record{};
			Bool faulted = [this, other, &record]() -> Bool
				{
					__try
					{
						id_->hooks_->triggerExit_(this, other);
						return false;
					}
					__except (record = *GetExceptionInformation()->ExceptionRecord, EXCEPTION_EXECUTE_HANDLER)
					{
						return true;
					}
				}();
			if (faulted && !faulted_)
			{
				faulted_ = true;
				const Name* name = GetActor().GetComponent<Name>();
				SC_LOG_EXCEPTION(record, "[{}] OnTriggerExit (Actor: {})", id_->name_.c_str(), name ? name->name_.c_str() : "名前なし");
			}
#else
			id_->hooks_->triggerExit_(this, other);
#endif
		}
	}

	void ComponentBehaviour::DispatchRevision()
	{
		if (id_ && id_->hooks_ && id_->hooks_->revision_)
		{
#if SC_DEBUG || SC_DEVELOP
			if (faulted_)
			{
				return;
			}

			EXCEPTION_RECORD record{};
			Bool faulted = [this, &record]() -> Bool
				{
					__try
					{
						id_->hooks_->revision_(this);
						return false;
					}
					__except (record = *GetExceptionInformation()->ExceptionRecord, EXCEPTION_EXECUTE_HANDLER)
					{
						return true;
					}
				}();
			if (faulted && !faulted_)
			{
				faulted_ = true;
				const Name* name = GetActor().GetComponent<Name>();
				SC_LOG_EXCEPTION(record, "[{}] OnRevision (Actor: {})", id_->name_.c_str(), name ? name->name_.c_str() : "名前なし");
			}
#else
			id_->hooks_->revision_(this);
#endif
		}
	}

	void ComponentBehaviour::ResetLifecycle()
	{
		awoken_ = false;
		started_ = false;
		faulted_ = false;
	}
}
