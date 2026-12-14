#pragma once
#include <raygame/utils/Camera.h>

#include <raylib.h>

#include <string>
#include <cstdint>

namespace rg
{
	/**
	 * @brief Handles the application state creation
	 * Creates and initializes the window
	 */
	class App
	{
	public:
		App(const App&)            = delete;
		App& operator=(const App&) = delete;

		App(App&&)            = default;
		App& operator=(App&&) = default;

		/**
		 * @brief Creates a new raylib application
		 * @param gameTitle Window title
		 * @param width Window width
		 * @param height Window height
		 */
		App(const std::string& gameTitle, int width, int height);
		~App();

		/**
		 * @brief Set the mouse to be captured
		 * @param isCaptured Captures the mouse
		 */
		void setMouseCaptured(bool isCaptured) const;

		/**
		 * @brief Set the windows target FPS
		 * @param fps Target FPS
		 */
		void setTargetFps(std::uint32_t fps) const;

		/**
		 * @brief Sets the window state to close
		 */
		void close();

		/**
		 * @brief Defines if the application should draw
		 * Calls begin, and end drawing, per each loop.
		 * Checks if the window should be open and we can draw in it.
		 * @return true Application should draw
		 * @return false Application should not draw
		 */
		[[nodiscard]] bool shouldDraw(Color color) const;

	private:
		int m_width{};
		int m_height{};

		bool         m_shouldClose{};
		mutable bool m_hasCalledBeginFrame{};
	};
} // namespace rg