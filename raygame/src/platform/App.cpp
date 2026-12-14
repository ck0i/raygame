#include <raygame/platform/App.h>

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
} // namespace rg