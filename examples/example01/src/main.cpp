#include <raygame/platform/App.h>

#include <raygame/utils/Camera.h>
#include <raygame/utils/Model.h>
#include <raygame/utils/Texture.h>

#include <raygame/math/Transform3D.h>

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

	rg::Transform3D modelTransform{};
	modelTransform.setScale({.x = 1.0F, .y = 1.0F, .z = 1.0F});

	rg::Model model("resources/models/cube.obj");

	rg::Texture texture("resources/textures/cube.jpg", rg::TextureType::ALBEDO);
	model.setTexture(texture);

	while (example.shouldDraw(BLUE))
	{
		if (IsKeyPressed(KEY_ESCAPE))
			example.close();

		// Renders using the current camera and begins/ends the target camera draw mode
		if (auto render = camera.render();
		    render.getDrawMode() == rg::CameraDrawMode::E3D)
		{
			model.draw(modelTransform);
			DrawGrid(10, 1.0F);
		}

		DrawText("Test", 150, 150, 20, BLACK);
	}

	return 0;
}