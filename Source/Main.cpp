#include "Renderer.h"
#include "Framebuffer.h"

#include <cstdlib>

#include <SDL3/SDL.h>

using namespace PathTracer;

constexpr int WIDTH = 800;
constexpr int HEIGHT = 600;

int main() {

	Renderer renderer;

	if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT)) {
		SDL_Log("Renderer initialization failed: %s", SDL_GetError());
		return 1;
	}

	Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);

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

		// Clear the framebuffer to black.
		framebuffer.Clear();

		// Generate randomly positioned white pixels.
		for (int pixel = 0; pixel < 300; pixel++) {
			framebuffer.SetPixel(std::rand() % WIDTH, std::rand() % HEIGHT, glm::vec3(1.0f));
		}

		// Upload the pixel data to the SDL texture.
		framebuffer.Update();

		// Display the framebuffer texture.
		renderer.Present(framebuffer.GetTexture());
	}

	return 0;
}