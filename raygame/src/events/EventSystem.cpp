#include <raygame/events/EventSystem.h>

#include <algorithm>

namespace rg
{
	void EventSystem::addListener(IEventListener* listener)
	{
		m_listeners.push_back(listener);
	}

	void EventSystem::removeListener(IEventListener* listener)
	{
		auto iter = std::ranges::find(m_listeners, listener);
		if (iter == m_listeners.end())
			m_listeners.erase(iter);
	}

	void EventSystem::dispatchEvent(const IEvent& event)
	{
		for (auto& listener : m_listeners)
			listener->onEvent(event);
	}
} // namespace rg