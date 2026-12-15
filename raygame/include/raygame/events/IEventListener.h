#pragma once
#include <raygame/events/IEvent.h>

namespace rg
{
	/**
	 * @brief Event listener
	 */
	class IEventListener
	{
	public:
		IEventListener(const IEventListener&)            = delete;
		IEventListener& operator=(const IEventListener&) = delete;

		IEventListener(IEventListener&&)            = default;
		IEventListener& operator=(IEventListener&&) = default;

		virtual ~IEventListener() = default;

		/**
		 * @brief Event caster sends out events to the listeners
		 * @param event Event to consume
		 */
		virtual void onEvent(const IEvent& event) = 0;
	};
} // namespace rg