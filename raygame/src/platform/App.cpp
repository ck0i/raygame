#include <raygame/platform/App.h>

// TODO: Support both 2D and 3D

namespace rg
{
	App::App(const std::string& gameTitle, const int width, const int height)
	    : m_width(width), m_height(height)
	{
		InitWindow(m_width, m_height, gameTitle.c_str());
	}

	App::~App()
	{
		CloseWindow();
	}

	void App::setTargetFps(std::uint32_t fps) const
	{
		SetTargetFPS(static_cast<int>(fps));
	}

	bool App::shouldDraw(Color color) const
	{
		if (WindowShouldClose()) return false;
		if (m_hasCalledBeginFrame)
			EndDrawing();

		BeginDrawing();
		ClearBackground(color);

		m_hasCalledBeginFrame = true;
		return true;
	}

	bool App::beginDrawMode(Camera3D camera)
	{
		if (m_drawMode == AppDrawMode::E3D)
			BeginMode3D(camera.getCamera());

		return true;
	}

	void App::endDrawMode()
	{
		switch (m_drawMode)
		{
		case AppDrawMode::E3D:
			EndMode3D();
			break;
		case AppDrawMode::E2D:
			EndMode2D();
			break;
		}
	}
} // namespace rg