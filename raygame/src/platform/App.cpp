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

	bool App::beginDrawMode(Camera& camera)
	{
		m_currentCamera = &camera;

		switch (camera.getDrawMode())
		{
		case CameraDrawMode::E3D:
			BeginMode3D(camera.getCamera3D());
			break;
		case CameraDrawMode::E2D:
			BeginMode2D(camera.getCamera2D());
			break;
		}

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

	void App::endDrawMode()
	{
		if (m_currentCamera == nullptr)
		{
			return; // TODO: Setup a callback for debug logging
		}

		switch (m_currentCamera->getDrawMode())
		{
		case CameraDrawMode::E3D:
			EndMode3D();
			break;
		case CameraDrawMode::E2D:
			EndMode2D();
			break;
		}
	}
} // namespace rg