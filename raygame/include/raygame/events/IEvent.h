#pragma once

namespace rg
{
	/**
	 * @brief Event base class
	 */
	class IEvent
	{
	public:
		IEvent(const IEvent&)            = delete;
		IEvent& operator=(const IEvent&) = delete;

		IEvent(IEvent&& other) noexcept            = default;
		IEvent& operator=(IEvent&& other) noexcept = default;

		virtual ~IEvent() = default;
	};
} // namespace rg