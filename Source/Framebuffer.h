#pragma once

#include <glm/glm.hpp>

struct SDL_Renderer;
struct SDL_Color;
struct SDL_Texture;

namespace PathTracer {
    class Framebuffer {
    private:
        static SDL_Color ToPixel(glm::vec3 color);

        int m_width;
        int m_height;

        class std::vector<SDL_Color> m_pixels;
        SDL_Texture* m_texture = nullptr;

    public:
        Framebuffer(SDL_Renderer* renderer, int width, int height);
        ~Framebuffer();

        void Clear(const glm::vec3& color = glm::vec3(0.0f));
        void SetPixel(int x, int y, const glm::vec3& color);

        int GetWidth() const { return m_width; }
        int GetHeight() const { return m_height; }

        SDL_Texture* GetTexture() const { return m_texture; }

        void Update();
    };
}