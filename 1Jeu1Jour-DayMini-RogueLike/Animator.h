#pragma once

#include <vector>
#include <string>
#include <unordered_map>
#include <SDL.h>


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

public:

	void addClip(const std::string& _name, std::vector<int> _frames, float _frameTime, bool _loop, int _frameWidth, int _frameHeight);
	void play(std::string _name);
	bool isFinished() const;
	void loadFromJson(const char* _path);
	void update(float _dt, SDL_Texture* _texture);
	void draw(SDL_Renderer* _renderer, SDL_Texture* _texture, SDL_FRect _destination,float _rotation, SDL_FPoint _center, SDL_RendererFlip _flip);

	const AnimationClip& getCurrentClip() const;
};
