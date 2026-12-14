#include <raygame/platform/App.h>
#include <raygame/utils/Camera.h>

constexpr int DEFAULT_WIDTH  = 800;
constexpr int DEFAULT_HEIGHT = 600;

constexpr int TARGET_FPS = 120;

int main(int argc, const char* argv[])
{
	rg::App example("Example-01", DEFAULT_WIDTH, DEFAULT_HEIGHT);
	example.setTargetFps(TARGET_FPS);

	rg::Camera camera;
	camera.setPerspective(rg::Camera3DPerspective::PERSPECTIVE);

	camera.setPosition({.x = 10.0F, .y = 10.0F, .z = 10.0F});
	camera.setRotation({.x = 0.0F, .y = 4.0F, .z = 0.0F});

	example.setMouseCaptured(true);
	while (example.shouldDraw(BLUE))
	{
		camera.updateCamera();

		if (example.beginDrawMode(camera))
		{
			DrawGrid(10, 1.0F);
			example.endDrawMode();
		}

		DrawText("Test", 150, 150, 20, BLACK);
	}

	return 0;
}