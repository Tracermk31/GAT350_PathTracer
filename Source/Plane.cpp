#include "Ray.h"
#include "Plane.h"
#include "Intersection.h"

namespace PathTracer {
	bool Plane::Hit(const Ray& ray, float min, float max, HitRecord& hitRecord) const {
		float intersectionDistance = 0.0f;

		if (!Intersection::RayPlane(ray, m_position, m_normal, min, max, intersectionDistance)) {
			return false;
		}

		hitRecord.intersectionDistance = intersectionDistance;
		hitRecord.intersectionPoint = ray.At(hitRecord.intersectionDistance);
		hitRecord.intersectionNormal = m_normal;
		hitRecord.intersectionMaterial = m_material;

		return true;
	}
}