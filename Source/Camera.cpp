#include "Camera.h"
#include "Ray.h"

namespace PathTracer {
    Ray Camera::GetRay(const glm::vec2& uv) const {
        Ray ray;

        // TODO: Set the ray origin.
        ray.origin = m_eye;

        // TODO: Calculate the ray direction.
        ray.direction = m_lowerLeft + (m_horizontal * uv.x) + (m_vertical * uv.y) - ray.origin;

        return ray;
    }

    void Camera::CalculateViewport() {
        float viewPortHeight = 2.0f;
        // TODO: Calculate the viewport dimensions.
        float viewPortWidth = viewPortHeight * m_aspectRatio;

        // TODO: Calculate the horizontal viewport vector.
        m_horizontal = m_right * viewPortWidth;

        // TODO: Calculate the vertical viewport vector.
        m_vertical = m_up * viewPortHeight;

        // TODO: Calculate the lower-left viewport position.
        m_lowerLeft = m_eye + m_forward - (m_horizontal * 0.5f) - (m_vertical * 0.5f);
    }
}