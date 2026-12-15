#pragma once
#include <raygame/events/IEventListener.h>

#include <vector>

namespace rg
{
	/**
	 * @brief Handles syncronizing events, with their listeners
	 * Registers events to the queue
	 */
	class EventSystem
	{
	public:
		EventSystem() = default;

		/**
		 * @brief Adds a new listener to the event system
		 * @param listener Event listener
		 */
		void addListener(IEventListener* listener);

		/**
		 * @brief Removes a listener
		 * @param listener Event listener to remove
		 */
		void removeListener(IEventListener* listener);

		/**
		 * @brief Dispatches an event to the subscribed
		 * @param event Event to dispatch to the listeners
		 */
		void dispatchEvent(const IEvent& event);

	private:
		std::vector<IEventListener*> m_listeners;
	};
} // namespace rg