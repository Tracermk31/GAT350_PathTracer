#pragma once

#include <glm/glm.hpp>

namespace PathTracer {
	struct Ray;

	class Camera {
	private:
		void CalculateViewport();

		float m_aspectRatio{ 1.0f };

		glm::vec3 m_eye{ 0, 0, 5 };

		glm::vec3 m_forward{0, 0, -1};
		glm::vec3 m_up{ 0, 1, 0 };
		glm::vec3 m_right{ 1, 0, 0 }; 

		glm::vec3 m_lowerLeft{ 0 };
		glm::vec3 m_horizontal{ 0 };
		glm::vec3 m_vertical{ 0 };

	public:
		Camera(float aspectRatio = 1.0f) : m_aspectRatio{ aspectRatio } {
			CalculateViewport();
		}

		Ray GetRay(const glm::vec2& uv) const;
	};
}