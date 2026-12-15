#include <raygame/platform/App.h>

#include <raygame/ecs/Entity.h>
#include <raygame/utils/Scene.h>

#include <raygame/utils/Camera.h>
#include <raygame/utils/Model.h>
#include <raygame/utils/Texture.h>

#include <raygame/components/TransformComponent.h>
#include <raygame/components/MeshComponent.h>

#include <utility>

constexpr int DEFAULT_WIDTH  = 800;
constexpr int DEFAULT_HEIGHT = 600;

constexpr int TARGET_FPS = 120;

int main()
{
	// Setup application
	rg::App example("Example-01", DEFAULT_WIDTH, DEFAULT_HEIGHT);
	example.setTargetFps(TARGET_FPS);
	example.setMouseCaptured(true);

	// Setup render camera
	rg::Camera camera;
	camera.setPerspective(rg::Camera3DPerspective::PERSPECTIVE);

	camera.setPosition({.x = 10.0F, .y = 10.0F, .z = 10.0F});
	camera.setTarget({.x = 0.0F, .y = 4.0F, .z = 0.0F});

	// Load model
	rg::Model model("resources/models/cube.obj");
	if (!model.isValid())
		return 1;

	// Load texture
	rg::Texture texture("resources/textures/cube.jpg", rg::TextureType::ALBEDO);
	if (!model.setTexture(std::move(texture)))
		return 1;

	// Setup scene
	rg::Scene exampleScene;

	// Setup test cube entity
	rg::Entity testCube;
	testCube.addComponent<rg::TransformComponent>();
	testCube.addComponent<rg::MeshComponent>(model);

	// Add the entity then get it from the loaded entity list
	rg::EntityId testCubeId     = exampleScene.addEntity(testCube);
	rg::Entity*  testCubeEntity = exampleScene.getEntity(testCubeId);

	while (example.shouldDraw(BLUE))
	{
		if (IsKeyPressed(KEY_ESCAPE))
			example.close();

		camera.updateFirstPerson();
		exampleScene.update(GetFrameTime());

		// Renders using the current camera and begins/ends the target camera draw mode
		if (auto render = camera.render();
		    render.getDrawMode() == rg::CameraDrawMode::E3D)
		{
			exampleScene.render();
			DrawGrid(10, 1.0F);
		}

		DrawText("Test", 150, 150, 20, BLACK);
	}

	return 0;
}
