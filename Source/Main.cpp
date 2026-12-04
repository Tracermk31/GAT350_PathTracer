#include "Ray.h"
#include "Scene.h"
#include "Camera.h"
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

	SDL_Event event;

	bool running = true;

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
		framebuffer.Clear();
		
		scene.Render(framebuffer, camera);

		framebuffer.Update();

		renderer.Present(framebuffer.GetTexture());
	}

	return 0;
}