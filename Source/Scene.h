#pragma once

#include <vector>
#include <memory>

#include <glm/glm.hpp>

namespace PathTracer {
	struct Ray;

	class Framebuffer;
	class Object;
	class Camera;

	class Scene {
	private:
		glm::vec3 GetSkyColor(const Ray& ray) const;

		glm::vec3 Trace(const Ray& ray, int depth) const;

		std::vector<std::unique_ptr<Object>> m_objects;
		glm::vec3 m_skyTop{ 0.5f, 0.7f, 1.0f };
		glm::vec3 m_skyBottom{ 1.0f, 1.0f, 1.0f };

	public:
		Scene() = default;

		void Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples = 1, int depth = 3);

		void AddObject(std::unique_ptr<Object> object);
	};
}