#include "Ray.h"
#include "Sphere.h"
#include "Intersection.h"

#include "../Materials/Material.h"

namespace PathTracer {
	bool Sphere::Hit(const Ray& ray, float min, float max, HitRecord& hitRecord) const {
		float intersectionDistance = 0.0f;

		if (!Intersection::RaySphere(ray, m_position, m_radius, min, max, intersectionDistance)) {
			return false;
		}

		hitRecord.intersectionDistance = intersectionDistance;
		hitRecord.intersectionPoint = ray.At(hitRecord.intersectionDistance);
		hitRecord.intersectionNormal = (hitRecord.intersectionPoint - m_position) / m_radius;
		hitRecord.intersectionMaterial = m_material;

		return true;
	}
}