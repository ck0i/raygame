#include <raygame/platform/App.h>

// TODO: Support both 2D and 3D

namespace rg
{
	App::App(const std::string& gameTitle, const int width, const int height)
	    : m_width(width), m_height(height)
	{
		InitWindow(m_width, m_height, gameTitle.c_str());
		SetExitKey(KEY_NULL); // Disable automatic close on key escape being pressed
	}

	App::~App()
	{
		if (m_hasCalledBeginFrame)
			EndDrawing();

		CloseWindow();
	}

	void App::setTargetFps(std::uint32_t fps) const
	{
		SetTargetFPS(static_cast<int>(fps));
	}

	void App::close()
	{
		m_shouldClose = true;
	}

	bool App::shouldDraw(Color color) const
	{
		if (WindowShouldClose() || m_shouldClose) return false;
		if (m_hasCalledBeginFrame)
			EndDrawing();

		BeginDrawing();
		ClearBackground(color);

		m_hasCalledBeginFrame = true;
		return true;
	}

	void App::setMouseCaptured(bool isCaptured) const
	{
		if (isCaptured)
		{
			DisableCursor();
			return;
		}

		EnableCursor();
	}
} // namespace rg