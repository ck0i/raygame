#pragma once
#include <raygame/utils/Camera3D.h>

#include <raylib.h>

#include <string>
#include <cstdint>

namespace rg
{
	enum class AppDrawMode : std::uint8_t
	{
		E3D = 0,
		E2D
	};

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
		 * @brief Sets the draw mode for the application
		 * @param mode New draw mode
		 */
		void setDrawMode(AppDrawMode mode);

		/**
		 * @brief Begins drawing in the targeted drawmode
		 * @param camera Camera to draw with
		 * @return true Can draw in the targeted mode
		 * @return false Can not draw in the targeted mode
		 */
		bool beginDrawMode(Camera3D camera);

		/**
		 * @brief Ends drawing in the targeted mode
		 */
		void endDrawMode();

		/**
		 * @brief Set the windows target FPS
		 * @param fps Target FPS
		 */
		void setTargetFps(std::uint32_t fps) const;

		/**
		 * @brief Defines if the application should draw
		 * Calls begin, and end drawing, per each loop.
		 * Checks if the window should be open and we can draw in it.
		 * @return true Application should draw
		 * @return false Application should not draw
		 */
		[[nodiscard]] bool shouldDraw(Color color) const;

		/**
		 * @brief Get the apps current draw mode
		 * @return AppDrawMode Applications draw mode
		 */
		[[nodiscard]] AppDrawMode getDrawMode() { return m_drawMode; }

	private:
		int m_width{};
		int m_height{};

		AppDrawMode m_drawMode{AppDrawMode::E3D};

		mutable bool m_hasCalledBeginFrame{};
	};
} // namespace rg