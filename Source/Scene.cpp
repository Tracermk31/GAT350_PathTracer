#include "Ray.h"
#include "Scene.h"
#include "Camera.h"
#include "Object.h"
#include "Random.h"
#include "Renderer.h"
#include "Framebuffer.h"

#include <iostream>

#include "../Materials/Material.h"

namespace PathTracer {
	glm::vec3 Scene::GetSkyColor(const Ray& ray) const {
		glm::vec3 normalRayDirection = glm::normalize(ray.direction);

		float interpolation = (normalRayDirection.y + 1) * 0.5f;

		glm::vec3 skyBottom{ 1.0f, 1.0f, 1.0f };
		glm::vec3 skyTop{ 0.5f, 0.7f, 1.0f };

		glm::vec3 skyColor = glm::mix(skyBottom, skyTop, interpolation);

		return skyColor;
	}

	glm::vec3 Scene::Trace(const Ray& ray, int depth) const {
		if (depth == 0) {
			return { 0.0f, 0.0f, 0.0f };
		}

		HitRecord hitRecord;
		bool hit = false;
		float closestIntersection = FLT_MAX;

		for (auto& object : m_objects) {
			if (object->Hit(ray, 0.0f, closestIntersection, hitRecord)) {
				closestIntersection = hitRecord.intersectionDistance;
				hit = true;
			}
		}

		if (hit) {
			glm::vec3 attenuation;
			Ray scatter;

			if (hitRecord.intersectionMaterial->Scatter(ray, hitRecord, attenuation, scatter)) {
				return attenuation * Trace(scatter, depth - 1);
			}

			return hitRecord.intersectionMaterial->GetEmission();
		}

		return GetSkyColor(ray);
	}

	void Scene::Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples, int depth) {
		short height = framebuffer.GetHeight();
		short width = framebuffer.GetWidth();

		for (short y = 0; y < height; y++) {
			for (short x = 0; x < width; x++) {
				glm::vec3 color{ 0.0f, 0.0f, 0.0f };

				for (size_t i = 0; i < numSamples; i++)
				{
					glm::vec2 offset{ Random::GetFloat() };

					float u = (x + offset.x) / framebuffer.GetWidth();
					float v = 1.0f - ((y + offset.y) / framebuffer.GetHeight());
					glm::vec2 uv{ u, v };

					Ray ray = camera.GetRay(uv);

					// Trace the ray and add its color to the pixel's accumulated color.
					color += Trace(ray, depth);
				}

				glm::vec3 pixelColor = color / glm::vec3{ (float)numSamples };

				framebuffer.SetPixel(x, y, pixelColor);
			}

			std::cout << "y: " << y << std::endl;
		}
	}

	void Scene::AddObject(std::unique_ptr<Object> object) {
		m_objects.push_back(std::move(object));
	}
}