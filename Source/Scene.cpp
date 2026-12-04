#include "Ray.h"
#include "Scene.h"
#include "Camera.h"
#include "Renderer.h"
#include "Framebuffer.h"

namespace PathTracer {

	void Scene::Render(Framebuffer& framebuffer, Camera& camera) {
		short height = framebuffer.GetHeight();
		short width = framebuffer.GetWidth();

		for (short y = 0; y < height; y++) {
			for (short x = 0; x < width; x++) {
				float u = (x + 0.5f) / width;
				float v = 1 - ((y + 0.5f) / height);
				glm::vec2 uv{ u,v };

				Ray ray = camera.GetRay(uv);

				glm::vec3 color = GetSkyColor(ray);

				framebuffer.SetPixel(x, y, color);
			}
		}
	}

	glm::vec3 Scene::GetSkyColor(const Ray& ray) const {
		glm::vec3 normalRayDirection = glm::normalize(ray.direction);

		float interpolation = (normalRayDirection.y + 1) * 0.5f;

		glm::vec3 skyBottom{ 1.0f, 1.0f, 1.0f };
		glm::vec3 skyTop{ 0.5f, 0.7f, 1.0f };

		glm::vec3 skyColor = glm::mix(skyBottom, skyTop, interpolation);

		return skyColor;
	}
}