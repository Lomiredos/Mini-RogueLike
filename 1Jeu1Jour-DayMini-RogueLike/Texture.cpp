#include "Texture.h"

Texture::Texture(const char* _path, SDL_Renderer* _renderer)
{
    loadFromDisk(_path);
    uploadToGPU(_renderer);
}

Texture::~Texture()
{
    if (m_surface) SDL_FreeSurface(m_surface);
    if (m_texture) SDL_DestroyTexture(m_texture);
}

void Texture::loadFromDisk(const char* _path)
{
    m_surface = IMG_Load(_path);
    if (!m_surface)
        std::abort();
    m_imageReady = true;
}

void Texture::uploadToGPU(SDL_Renderer* _renderer)
{
    m_texture = SDL_CreateTextureFromSurface(_renderer, m_surface);
    SDL_FreeSurface(m_surface);
    m_surface = nullptr;

    int w, h;
    SDL_QueryTexture(m_texture, nullptr, nullptr, &w, &h);
    m_width = static_cast<float>(w);
    m_height = static_cast<float>(h);

    m_imageReady = false;
}
