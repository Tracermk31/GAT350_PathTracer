#pragma once

#include <glm/glm.hpp>

namespace PathTracer {
	class Object {
	protected:
		glm::vec3 m_position{0.0f};
		glm::vec3 m_color{0.0f};

	public:
		Object(const glm::vec3& position, const glm::vec3& color) : 
			m_color(color), 
			m_position(position) 
		{}

		virtual ~Object() = default;;

		virtual bool Hit(const struct Ray& ray, float min, float max, struct HitRecord& hitRecord) const = 0;
	};
}