#include "Metal.h"
#include "Lambertian.h"
#include "Dielectric.h"

#include "../Source/Ray.h"
#include "../Source/Random.h"

namespace PathTracer {
    bool Lambertian::Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const {
        glm::vec3 direction = hit.intersectionNormal + Random::OnUnitSphere();

        if (glm::dot(direction, direction) < 0.000001f) {
            direction = hit.intersectionNormal;
        }

        scattered.origin = hit.intersectionPoint;
        scattered.direction = glm::normalize(direction);

        attenuation = m_albedo;

        return true;
    }

    bool Metal::Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const {
        glm::vec3 reflected = glm::reflect(glm::normalize(incident.direction), hit.intersectionNormal);

        glm::vec3 direction = reflected + Random::OnUnitSphere() * m_fuzz;

        if (glm::dot(direction, direction) < 0.000001f) {
            direction = reflected;
        }

        scattered.origin = hit.intersectionPoint;
        scattered.direction = glm::normalize(direction);

        attenuation = m_albedo;

        return glm::dot(scattered.direction, hit.intersectionNormal) > 0;
    }

    bool Dielectric::Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const {
        glm::vec3 direction = glm::normalize(incident.direction);

        bool frontFace = glm::dot(direction, hit.intersectionNormal) < 0.0f;

        glm::vec3 normal = frontFace ? hit.intersectionNormal : -hit.intersectionNormal;
        float refractionRatio = frontFace ? 1.0f / m_refractiveIndex : m_refractiveIndex;

        float cosTheta = glm::clamp(glm::dot(-direction, normal), 0.0f, 1.0f);
        float sinTheta = glm::sqrt(1.0f - cosTheta * cosTheta);

        bool cannotRefract = refractionRatio * sinTheta > 1.0f;

        glm::vec3 scatterDirection;

        if (cannotRefract || Reflectance(cosTheta, refractionRatio) > Random::GetFloat()){
            scatterDirection = glm::reflect(direction, normal);
        } else {
            scatterDirection = glm::refract(direction, normal, refractionRatio);
        }

        scattered.origin = hit.intersectionPoint;
        scattered.direction = scatterDirection;

        attenuation = m_albedo;

        return true;
    }
}