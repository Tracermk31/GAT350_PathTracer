#pragma once

#include <vector>
#include <memory>

#include <glm/glm.hpp>

namespace PathTracer {
	class Framebuffer;
	class Camera;
	class Ray;

	class Scene
	{
	public:
		Scene() = default;

		void Render(Framebuffer& framebuffer, Camera& camera);

	private:
		glm::vec3 GetSkyColor(const Ray& ray) const;

		//std::vector<std::unique_ptr<Object>> m_objects;
		glm::vec3 m_skyTop{ 0.5f, 0.7f, 1.0f };
		glm::vec3 m_skyBottom{ 1.0f, 1.0f, 1.0f };
	};
}