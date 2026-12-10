#pragma once

#include <memory>

#include <glm/glm.hpp>

namespace PathTracer {
	struct HitRecord {
		glm::vec3 intersectionPoint{ 0.0f };
		glm::vec3 intersectionNormal{ 0.0f };
		
		std::shared_ptr<class Material> intersectionMaterial;

		float intersectionDistance{ 0.0f };
	};

	struct Ray {
		glm::vec3 origin{ 0 };
		glm::vec3 direction{ 0 };

		Ray() = default;
		Ray(glm::vec3 origin, glm::vec3 direction) : origin(origin), direction(direction) {}

		glm::vec3 At(float distance) const {
			return *this * distance;
		}

		glm::vec3 operator*(float distance) const {
			return origin + (distance * direction);
		}
	};
}