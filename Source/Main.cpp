#include "Ray.h"
#include "Plane.h"
#include "Scene.h"
#include "Camera.h"
#include "Random.h"
#include "Sphere.h"
#include "Renderer.h"
#include "Framebuffer.h"

#include "../Materials/Metal.h"
#include "../Materials/Emissive.h"
#include "../Materials/Dielectric.h"
#include "../Materials/Lambertian.h"

#include <cstdlib>

#include <SDL3/SDL.h>

#define GLM_ENABLE_EXPERIMENTAL

#include <glm/gtx/color_space.hpp>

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

	auto groundMaterial = std::make_shared<Lambertian>(glm::vec3{ 0.5f, 0.5f, 0.5f });
	scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0.0f, 0.0f, 0.0f }, glm::vec3{ 0.0f, 1.0f, 0.0f }, groundMaterial));

	for (int a = -11; a < 11; a++) {
		for (int b = -11; b < 11; b++) {
			glm::vec3 position{ a + 0.9f * Random::GetFloat(), 0.2f, b + 0.9f * Random::GetFloat() };

			glm::vec3 largeSpherePosition{ 4.0f, 0.2f, 0.0f };

			if (glm::length(position - largeSpherePosition) > 0.9f) {
				std::shared_ptr<Material> sphereMaterial;

				float chooseMaterial = Random::GetFloat();
				if (chooseMaterial < 0.7f) {
					glm::vec3 albedo = glm::rgbColor(glm::vec3{ Random::GetFloat(0.0f, 360.0f), 1.0f, 1.0f });

					sphereMaterial = std::make_shared<Lambertian>(albedo);
				} else if (chooseMaterial < 0.85f) {
					glm::vec3 albedo {
						Random::GetFloat(0.5f, 1.0f),
						Random::GetFloat(0.5f, 1.0f),
						Random::GetFloat(0.5f, 1.0f)
					};

					float fuzz = Random::GetFloat(0.0f, 0.5f);
					sphereMaterial = std::make_shared<Metal>(albedo, fuzz);
				} else if (chooseMaterial < 0.9f) {
					glm::vec3 albedo = glm::rgbColor(glm::vec3{ Random::GetFloat(0.0f, 360.0f), 1.0f, 1.0f });

					sphereMaterial = std::make_shared<Dielectric>(albedo, 1.0f);
				} else {
					glm::vec3 albedo = glm::rgbColor(glm::vec3{ Random::GetFloat(0.0f, 360.0f), 1.0f, 1.0f });

					sphereMaterial = std::make_shared<Emissive>(albedo, Random::GetFloat(2.0f, 5.0f));
				}

				scene.AddObject(std::make_unique<Sphere>(position, 0.2f, sphereMaterial));
			}
		}
	}

	auto material1 = std::make_shared<Dielectric>(glm::vec3{ 1.0f, 1.0f, 1.0f }, 1.5f);
	auto material2 = std::make_shared<Lambertian>(glm::vec3{ 0.4f, 0.2f, 0.1f });
	auto material3 = std::make_shared<Metal>(glm::vec3{ 0.7f, 0.6f, 0.5f }, 0.0f);

	scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -5.0f, 1.5f, 0.0f }, 1.5f, material1));
	scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0.0f, 1.0f, 0.0f }, 1.0f, material2));
	scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 5.0f, 1.5f, 0.0f }, 1.5f, material3));

	SDL_Event event;

	bool running = true;

	scene.Render(framebuffer, camera, 256, 5);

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