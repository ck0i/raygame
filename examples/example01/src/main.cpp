#include <raygame/platform/App.h>

constexpr int DEFAULT_WIDTH  = 800;
constexpr int DEFAULT_HEIGHT = 600;

int main(int argc, const char* argv[])
{
	rg::App example("Example-01", DEFAULT_WIDTH, DEFAULT_HEIGHT);

	while (example.shouldDraw(RAYWHITE))
	{
		DrawText("Test", 150, 150, 20, BLACK);
	}

	return 0;
}