#pragma once

struct SDL_Renderer;
struct SDL_Window;
struct SDL_Texture;

namespace PathTracer {
    class Renderer {
    private:
        SDL_Window* m_window = nullptr;
        SDL_Renderer* m_renderer = nullptr;

    public:
        Renderer() = default;
        ~Renderer();

        bool Initialize(const char* title, int width, int height);
        void Present(SDL_Texture* texture);

        SDL_Renderer* GetRenderer() const { return m_renderer; }
    };
}