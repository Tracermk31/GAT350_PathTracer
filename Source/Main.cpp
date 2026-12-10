#include "Ray.h"
#include "Plane.h"
#include "Scene.h"
#include "Camera.h"
#include "Sphere.h"
#include "Renderer.h"
#include "Framebuffer.h"

#include "../Materials/Lambertian.h"
#include "../Materials/Metal.h"

#include <cstdlib>

#include <SDL3/SDL.h>

using namespace PathTracer;

constexpr short WIDTH = 1920;
constexpr short HEIGHT = 1080;

const float aspectRatio = float(WIDTH) / HEIGHT;

int main() {
	Renderer renderer;

	if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT)) {
		SDL_Log("Renderer initialization failed: %s", SDL_GetError());
		return 1;
	}


	Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);

	Camera camera = Camera(aspectRatio);

	Scene scene;

	std::shared_ptr<Material> red_material = std::make_shared<Lambertian>(glm::vec3{ 1, 0, 0 });
	std::shared_ptr<Material> green_material = std::make_shared<Lambertian>(glm::vec3{ 0, 1, 0 });
	std::shared_ptr<Material> blue_material = std::make_shared<Lambertian>(glm::vec3{ 0, 0, 1 });
	std::shared_ptr<Material> white_material = std::make_shared<Lambertian>(glm::vec3{ 1, 1, 1 });

	std::shared_ptr<Material> metal_material = std::make_shared<Metal>(glm::vec3{ 1, 1, 1 }, 0.2f);
	std::shared_ptr<Material> metal_material2 = std::make_shared<Metal>(glm::vec3{ 1, 1, 1 }, 0.6f);

	scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0, 0, -5 }, 1.0f, metal_material));
	scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -4, 0, -5 }, 1.0f, metal_material2));
	scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -2, 0, -7 }, 2.0f, red_material));
	scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 2, 0, -3 }, 1.0f, blue_material));
	scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 5, 0, -3 }, 1.0f, green_material));

	scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0, -1, 0, }, glm::vec3{ 0, 1, 0 }, white_material));

	SDL_Event event;

	bool running = true;

	scene.Render(framebuffer, camera, 128);

	while (running) {
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) {
				running = false;
			}
			else if (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_ESCAPE) {
				running = false;
			}
		}

		if (!running) {
			break;
		}
		//framebuffer.Clear();

		framebuffer.Update();

		renderer.Present(framebuffer.GetTexture());
	}

	return 0;
}