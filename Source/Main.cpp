#include "Ray.h"
#include "Plane.h"
#include "Scene.h"
#include "Camera.h"
#include "Sphere.h"
#include "Renderer.h"
#include "Framebuffer.h"

#include "../Materials/Metal.h"
#include "../Materials/Emissive.h"
#include "../Materials/Dielectric.h"
#include "../Materials/Lambertian.h"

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

	std::shared_ptr<Material> glassMaterial = std::make_shared<Dielectric>(glm::vec3{ 1.0f, 1.0f, 2.0f }, 2.5f);
	std::shared_ptr<Material> coloredGlassMaterial = std::make_shared<Dielectric>(glm::vec3{ 0.5f, 0.8f, 1.0f }, 1.3f);

	std::shared_ptr<Material> whiteLightMaterial = std::make_shared<Emissive>(glm::vec3{ 1.0f, 1.0f, 1.0f }, 4.0f);
	std::shared_ptr<Material> redLightMaterial = std::make_shared<Emissive>(glm::vec3{ 2.0f, 0.0f, 0.0f }, 3.0f);

	std::shared_ptr<Material> red_material = std::make_shared<Lambertian>(glm::vec3{ 1.0f, 0.0f, 0.0f });
	std::shared_ptr<Material> green_material = std::make_shared<Lambertian>(glm::vec3{ 0.0f, 1.0f, 0.0f });
	std::shared_ptr<Material> blue_material = std::make_shared<Lambertian>(glm::vec3{ 0.0f, 0.0f, 1.0f });
	std::shared_ptr<Material> white_material = std::make_shared<Lambertian>(glm::vec3{ 1.0f, 1.0f, 1.0f });

	std::shared_ptr<Material> metal_material = std::make_shared<Metal>(glm::vec3{ 1.0f, 1.0f, 1.0f }, 0.2f);

	scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0.0f, 0.0f, -5.0f }, 1.0f, metal_material));
	scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -15.0f, 0.0f, -7.0f }, 2.0f, red_material));
	scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 20.0f, 0.0f, -3.0f }, 1.0f, blue_material));

	scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -3.0f, 0.0f, -3.0f }, 2.0f, glassMaterial));
	scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 2.0f, 0.0f, 2.0f }, 1.5f, coloredGlassMaterial));

	scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0.0f, 3.0f, -3.0f }, 1.5f, whiteLightMaterial));
	scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 1.5f, 1.0f, -1.0f }, 1.0f, redLightMaterial));

	std::shared_ptr<Material> groundMaterial = std::make_shared<Lambertian>(glm::vec3{ 0.5f, 0.5f, 0.5f });
	scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0.0f, -2.0f, 0.0f }, glm::vec3{ 0.0f, 1.0f, 0.0f }, groundMaterial));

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