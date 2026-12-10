#pragma once

#include "Object.h"

namespace PathTracer {
	class Sphere : public Object {
	private:
		float m_radius{ 1.0f };

	public:
		Sphere(const glm::vec3& position, const glm::vec3& color, float radius) :
			Object{ position, color },
			m_radius {radius} 
		{}

		bool Hit(const Ray& ray, float min, float max, struct HitRecord& hitRecord) const override;
	};
}