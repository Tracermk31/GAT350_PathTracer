#include "Ray.h"
#include "Plane.h"
#include "Scene.h"
#include "Camera.h"
#include "Sphere.h"
#include "Renderer.h"
#include "Framebuffer.h"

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

	scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0.0f, 0.0f, -5.0f }, glm::vec3{ 1.0f, 0.0f, 0.0f }, 1.0f));
	scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -2.5f, 0.0f, -6.0f }, glm::vec3{ 0.0f, 1.0f, 0.0f }, 2.0f));
	scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 3.0f, 0.0f, -5.0f }, glm::vec3{ 0.0f, 0.0f, 1.0f }, 1.5f));

	scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0, -1, 0, }, glm::vec3{ 0, 1, 0 }, glm::vec3{ 0, 1, 1 }));

	SDL_Event event;

	bool running = true;

	scene.Render(framebuffer, camera, 8);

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