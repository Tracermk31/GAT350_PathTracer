#pragma once

#include <glm/glm.hpp>

namespace PathTracer {
	struct Ray {
		glm::vec3 origin{ 0 };
		glm::vec3 direction{ 0 };

		Ray() = default;
		Ray(glm::vec3 origin, glm::vec3 direction) : origin(origin), direction(direction) {}

		glm::vec3 At(float distance) {
			return origin + (distance * direction);
		}

		glm::vec3 operator*(float distance) {
			return origin + (distance * direction);
		}
	};
}