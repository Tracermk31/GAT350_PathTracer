#include "Metal.h"
#include "Lambertian.h"

#include "../Source/Ray.h"
#include "../Source/Random.h"


namespace PathTracer {
    bool Lambertian::Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const {
        // set direction from normal + random unit sphere
        glm::vec3 direction = hit.intersectionNormal + Random::OnUnitSphere();
        // prevent a zero-length scattering direction.
        if (glm::dot(direction, direction) < 0.000001f)
        {
            direction = hit.intersectionNormal;
        }

        // set scattered ray (bounce ray)
        scattered.origin = hit.intersectionPoint;
        scattered.direction = glm::normalize(direction);

        attenuation = m_albedo;

        return true;
    }

    bool Metal::Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const {
        // calculate the perfect reflection vector
        glm::vec3 reflected = glm::reflect(glm::normalize(incident.direction), hit.intersectionNormal);

        // set scattered ray from reflected ray + random point on sphere * fuzz (fuzz = 0 no randomness, fuzz = 1 random reflected)
        // a mirror has a fuzz value of 0 and a diffused metal surface a higher value
        glm::vec3 direction = reflected + Random::OnUnitSphere() * m_fuzz;

        // prevent a zero-length scattering direction
        if (glm::dot(direction, direction) < 0.000001f) {
            direction = reflected;
        }

        scattered.origin = hit.intersectionPoint;
        scattered.direction = glm::normalize(direction);

        attenuation = m_albedo;

        // check that reflected ray is going away from surface normal (dot product > 0)
        return glm::dot(scattered.direction, hit.intersectionNormal) > 0;
    }
}