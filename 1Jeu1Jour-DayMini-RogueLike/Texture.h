#pragma once
#include <SDL_image.h>
#include <stdexcept>


class Texture {

private:

	SDL_Surface* m_surface = nullptr;  // RAM, chargeable hors main thread
	SDL_Texture* m_texture = nullptr;  // GPU, créé sur le main thread
	bool m_imageReady = false;

	float m_width = 0;
	float m_height = 0;

	Texture(const char* _path, SDL_Renderer* _renderer);
	Texture() = default;

	Texture(const Texture&) = delete;
	Texture& operator=(const Texture&) = delete;

public:

	~Texture();

	SDL_Texture* getTexture() const { return m_texture; }

	float getHeight() const { return m_height; }
	float getWidth() const { return m_width; }

	void loadFromDisk(const char* _path);
	void uploadToGPU(SDL_Renderer* _renderer);

private:

	friend class AssetsManager;
};
