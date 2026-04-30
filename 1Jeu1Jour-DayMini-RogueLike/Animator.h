#pragma once

#include <vector>
#include <string>
#include <unordered_map>
#include <SDL.h>
#include "Vector2D.h"


struct AnimationClip {

	std::vector<int> frames;
	float frameTime;
	bool loop;
};


struct AnimationSet {

	std::unordered_map<std::string, AnimationClip> clips;
	int frameWidth;
	int frameHeight;
};


class Animator
{
private:

	AnimationSet m_animationSet;

	std::string m_currentAnimation;

	int m_currentFrame = 0;
	float m_timer = 0.f;

	SDL_Rect m_srcRect = {};

	bool      m_hasDrawSize = false;
	SDL_FPoint m_drawSize   = {};
	Vector2D  m_offset      = {};

public:

	void addClip(const std::string& _name, std::vector<int> _frames, float _frameTime, bool _loop, int _frameWidth, int _frameHeight);
	void play(std::string _name);
	bool isFinished() const;
	void loadFromJson(const char* _path);
	void update(float _dt, SDL_Texture* _texture);
	void draw(SDL_Renderer* _renderer, SDL_Texture* _texture, SDL_FRect _destination, float _rotation, SDL_FPoint _center, SDL_RendererFlip _flip);

	void ApplyScale(SDL_FPoint _size) { m_drawSize = _size; m_hasDrawSize = true; }
	void ResetScale() { m_hasDrawSize = false; }
	void setOffset(const Vector2D& _offset) { m_offset = _offset; }

	const AnimationClip& getCurrentClip() const;
};
