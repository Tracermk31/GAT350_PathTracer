#pragma once

#include <memory>

#include <glm/glm.hpp>

namespace PathTracer {
	class Material;

	class Object {
	protected:
		glm::vec3 m_position{0.0f};
		std::shared_ptr<Material> m_material;

	public:
		Object(const glm::vec3& position, std::shared_ptr<Material> material) :
			m_material(material),
			m_position(position) 
		{}

		virtual ~Object() = default;;

		virtual bool Hit(const struct Ray& ray, float min, float max, struct HitRecord& hitRecord) const = 0;
	};
}